//
// C++ Implementation: CSpacecraft
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include "CSpacecraft.h"
#include "CMeteor.h"
#include "CLaser.h"
#include "CLuaContext.h"

using namespace irr;
using namespace irr::core;

// Constante de temps de l'amortissement de rotation (s)
static const f32 ROTATION_DAMPING_TIME = 0.15f;

CSpacecraft::CSpacecraft() : _angularVelocity(0), _userReactorRequest(0), _userRollLeftRequest(false), _userRollRightRequest(false), _cameraInCockpit(false), _sayBuffer(0), _sayTime(0), velocity(52), healthPoints(100)
{
    CLuaContext config("scripts/CSpacecraft");

    Engine->registerForEvents(this);
    Engine->loadControlsSection("spacecraft");
    _cursorControl = Engine->device->getCursorControl();
    _cursorControl->setPosition(0.5f, 0.5f);
    mousePosition = _cursorControl->getRelativePosition();

    _massInKg = 1e+3f;
    _reactorForceInN = _massInKg * 100.0f; // this will give a 100 m.s-2 acceleration each time applied

    // The entity node defines only the position of the spacecraft (empty node)
    node = Engine->scene->addEmptySceneNode(0, 0);

    // The ship node that defines XY rotation (empty node), i.e the direction
    _shipNodeXY = Engine->scene->addEmptySceneNode(node, 0);

    // The ship node that defines defines the BBOX and visual of the ship, also defines the Z rotation
    IMesh *mesh = Engine->scene->getMesh("media/sbird/sbird.obj");
    matrix4 R, S;
    R.setRotationDegrees(vector3df(0, -90.0, 0.0));
    S.setScale(4.0);
    Engine->scene->getMeshManipulator()->transform(mesh, R);
    Engine->scene->getMeshManipulator()->transform(mesh, S);

    _shipNodeZ = Engine->scene->addMeshSceneNode(mesh, _shipNodeXY, getNodeID());
    _shipNodeZ->setMaterialTexture(1, Engine->driver->getTexture("media/sbird/elian.jpg"));
    _shipNodeZ->setMaterialTexture(0, Engine->driver->getTexture("media/images/tycho2-polar2.jpeg"));
    _shipNodeZ->setMaterialType(video::EMT_REFLECTION_2_LAYER);

    // go the reverse way
    _shipNodeXY->setRotation(vector3df(0, 180, 0));

    // The light on the ship
    _lightNode = Engine->scene->addLightSceneNode(_shipNodeXY, vector3df(0.0, 0.0, -30.0));
    _lightNode->setID(0);
    _lightNode->setLightType(video::ELT_SPOT);
    video::SLight &ligthData = _lightNode->getLightData();
    ligthData.AmbientColor = video::SColor(0);
    ligthData.DiffuseColor = video::SColor(0xFF8080FF);
    ligthData.SpecularColor = video::SColor(0xFF8080FF);
    ligthData.SpecularColor = video::SColor(0);
    ligthData.InnerCone = 0;
    ligthData.OuterCone = 10;
    ligthData.Attenuation = vector3df(0, 0, 0.00001);

    // add a body to manage physics and a geometry to detect collision (but do not interact w/ physics)
    addBodyAndGeom(_massInKg, ECF_INACTIVE, _shipNodeZ);
    dBodySetLinearVel(bodyID, 0, 0, velocity);

    // camera node
    _cameraNode = Engine->scene->addCameraSceneNode(0);
    _cameraNode->setFarValue(5000);
    _cameraNode->setID(0);

    // cockpit node
    mesh = Engine->scene->getMesh("media/cockpits/cockpit2.obj");
    _cockpitNode = Engine->scene->addMeshSceneNode(mesh, 0, 0);

    // Target node
    _targetNode = Engine->scene->addBillboardSceneNode(0, core::dimension2d<f32>(50.0f, 50.0f));
    video::ITexture *texture = Engine->driver->getTexture("media/images/cercle-magenta.png");
    _targetNode->setMaterialTexture(0, texture);
    _targetNode->setMaterialFlag(video::EMF_LIGHTING, false);
    _targetNode->setMaterialType(video::EMT_TRANSPARENT_ALPHA_CHANNEL);
    _targetNode->getMaterial(0).TextureLayer[0].TextureWrapU = video::ETC_CLAMP;
    _targetNode->getMaterial(0).TextureLayer[0].TextureWrapV = video::ETC_CLAMP;
    _targetNode->setVisible(false);

    // Locked node
    _lockedNode = Engine->scene->addBillboardSceneNode(0, core::dimension2d<f32>(50.0f, 50.0f));
    texture = Engine->driver->getTexture("media/images/cercle-red.png");
    _lockedNode->setMaterialTexture(0, texture);
    _lockedNode->setMaterialFlag(video::EMF_LIGHTING, false);
    _lockedNode->setMaterialType(video::EMT_TRANSPARENT_ALPHA_CHANNEL);
    _lockedNode->getMaterial(0).TextureLayer[0].TextureWrapU = video::ETC_CLAMP;
    _lockedNode->getMaterial(0).TextureLayer[0].TextureWrapV = video::ETC_CLAMP;
    _lockedNode->setVisible(false);

    _perturbationTTL = 0;
    _userWeaponRequest = false;
    _weaponLastTime = 0;

    _rotationMaxSpeed = config.getAsFloat("spacecraft.rotationMaxSpeed", 120.0f);
    _dampingFactor = expf(-(f32)Engine->dt_s / ROTATION_DAMPING_TIME);
    _mouseDeadZone = core::clamp(config.getAsFloat("spacecraft.mouseDeadZone", 0.1f), 0.0f, 0.9f);

    _laser1Texture = Engine->driver->getTexture(config.getAsString("spacecraft.laser1", "media/laser/laser-red-round.png"));
    _laser2Texture = Engine->driver->getTexture(config.getAsString("spacecraft.laser2", "media/laser/laser-green-round.png"));

    say("buzz");
}

CSpacecraft::~CSpacecraft()
{
    Engine->unRegisterForEvents(this);
    _targetNode->remove();
    _lockedNode->remove();
    node->remove();
}

void CSpacecraft::say(const c8 *textID, u32 waitTime)
{
    if (textID == 0 && _sayBuffer != 0)
    {
        if (Engine->level->getTime() >= _sayTime)
        {
            // Voice feedback temporarily disabled
            _sayBuffer = 0;
        }
    }
    else
    {
        _sayBuffer = textID;
        _sayTime = Engine->level->getTime() + waitTime;
    }
}

bool CSpacecraft::handleEvent(const SEvent &event)
{
    // En pause, seules les touches maintenues (gaz, roulis) sont suivies :
    // sinon un relâchement serait perdu et la commande resterait active à la
    // reprise. Le reste est ignoré et laissé à l'interface (menu de pause).
    const bool paused = Engine->timer->isStopped();
    if (paused)
        _userWeaponRequest = false;

    switch (event.EventType)
    {
    case EET_USER_EVENT:
    {
        stringc action = Engine->getActionName(event);
        if (action == "") return false;

        if (action == "speed-up")
        {
            _userReactorRequest = 1.0f;
            return true;
        }
        else if (action == "speed-down")
        {
            _userReactorRequest = -1.0f;
            return true;
        }
        else if (action == "speed-stop")
        {
            _userReactorRequest = 0.0f;
            return true;
        }
        else if (action == "roll-left-start")
        {
            _userRollLeftRequest = true;
            return true;
        }
        else if (action == "roll-left-stop")
        {
            _userRollLeftRequest = false;
            return true;
        }
        else if (action == "roll-right-start")
        {
            _userRollRightRequest = true;
            return true;
        }
        else if (action == "roll-right-stop")
        {
            _userRollRightRequest = false;
            return true;
        }

        if (paused) return false;

        if (action == "cockpit-toggle")
        {
            _cameraInCockpit = !_cameraInCockpit;
            return true;
        }
        else if (action == "weapon-fire")
        {
            _userWeaponRequest = true;
            return true;
        }
        else if (action == "weapon-stop")
        {
            _userWeaponRequest = false;
            return true;
        }
        else if (action == "target-lock")
        {
            if (_targetEntity.getLink() != 0)
            {
                _lockedEntity.setLink(_targetEntity.getLink());
                if (_lockedEntity.getLink())
                    say("targetlocked");
            }
            return true;
        }
        return false;
    }

    case EET_MOUSE_INPUT_EVENT:
    {
        if (!paused && event.MouseInput.Event == EMIE_MOUSE_MOVED)
        {
            mousePosition = _cursorControl->getRelativePosition();
            return true;
        }
        return false;
    }

    default:
        return false;
        break;
    }

    return false;
}

void CSpacecraft::updateShipNodes()
{
    node->updateAbsolutePosition();
    _shipNodeXY->updateAbsolutePosition();
    _shipNodeZ->updateAbsolutePosition();
}

void CSpacecraft::updateCameraAndCockpitNodes()
{
    // Get ship rotation and position
    vector3df r = _shipNodeZ->getAbsoluteTransformation().getRotationDegrees();
    vector3df p = node->getPosition();

    // Calculate forward and up vectors based on rotation
    matrix4 M;
    M.setRotationDegrees(r);
    vector3df target = vector3df(0, 0, 1);
    M.transformVect(target);
    target = target.normalize();
    vector3df up = vector3df(0, 1, 0);
    M.transformVect(up);
    up = up.normalize();

    // Position camera based on view mode
    if (_cameraInCockpit)
    {
        // First-person cockpit view: camera at ship center
        _cameraNode->setPosition(p);
    }
    else
    {
        // Third-person view: camera behind and above ship
        _cameraNode->setPosition(p - target * 50 + up * 20);
    }

    _cameraNode->setUpVector(up);
    _cameraNode->setTarget(p + target);
    _cameraNode->updateAbsolutePosition();

    // Update visibility based on camera mode
    _cockpitNode->setVisible(_cameraInCockpit);
    _shipNodeXY->setVisible(!_cameraInCockpit);

    if (_cameraInCockpit)
    {
        _cockpitNode->setPosition(p + target * 2.0f);
        _cockpitNode->setRotation(r);
    }

    // Update sound listener position
    p = _cameraNode->getAbsolutePosition();
    Engine->sound->setListenerPosition(p, _cameraNode->getTarget() - p, vector3df(0), _cameraNode->getUpVector() - p);
}

// TODO: provide this function in the framework (CEngine)
void rotateNode(scene::ISceneNode *node, const vector3df &angle)
{
    // NOTE: this is a true combination of rotations and it is slightly different than the next line
    // node->setRotation(node->getRotation() + angle);

    if (angle == vector3df(0.0f, 0.0f, 0.0f))
        return;

    matrix4 M, N;
    M.setRotationDegrees(node->getRotation()); // current rotation
    N.setRotationDegrees(angle);               // rotation to add
    M *= N;
    node->setRotation(M.getRotationDegrees());
}

void CSpacecraft::updateTargets(u32 t)
{
    matrix4 M;
    vector3df target;

    // Rotate only the magenta target marker (faster), keep locked red marker static.
    const f32 spinDeg = (f32)t * 0.90f;
    core::matrix4 targetTexRot;
    targetTexRot.setTextureRotationCenter(spinDeg * DEGTORAD);
    _targetNode->getMaterial(0).getTextureMatrix(0) = targetTexRot;
    _lockedNode->getMaterial(0).getTextureMatrix(0).makeIdentity();

    // Get ship target vector for aiming
    M.setRotationDegrees(_shipNodeXY->getRotation());
    target = vector3df(0, 0, 1);
    M.transformVect(target);
    target = target.normalize();

    // Find target entity along ray
    vector3df start(node->getAbsolutePosition());
    vector3df end(start + target * 2000.0);
    line3d<f32> ray(start, end);
    CEntity *e = Engine->level->getEntityFromRay(ray, CGame::ENID_TARGETABLE);
    if (e)
        _targetEntity.setLink(e);

    // Update target node visibility and position
    e = (CEntity *)_targetEntity.getLink();
    _targetNode->setVisible(e);
    if (e)
        _targetNode->setPosition(e->node->getAbsolutePosition());

    // Update locked target node visibility and position
    e = (CEntity *)_lockedEntity.getLink();
    _lockedNode->setVisible(e);
    if (e)
        _lockedNode->setPosition(e->node->getAbsolutePosition());
}

void CSpacecraft::addLaser(const vector3df &aPosition, const vector3df &aRotation, ITexture *texture)
{
    Engine->level->markForAddEntity(new CLaser(aPosition, aRotation, texture));
}

void CSpacecraft::useWeapon()
{
    // Update ship position
    updateShipNodes();

    // Absolute position and rotation of the ship
    matrix4 M = _shipNodeZ->getAbsoluteTransformation();

    // relative laser gun positions
    vector3df p1(20, 0, 0);
    vector3df p2(10, 5, 0);
    vector3df p3(-20, 0, 0);
    vector3df p4(-10, 5, 0);

    // default laser direction (i.e. where the ship look at)
    vector3df rotation = M.getRotationDegrees();

    // absolute position of the laser guns
    M.transformVect(p1);
    M.transformVect(p2);
    M.transformVect(p3);
    M.transformVect(p4);

    CEntity *entity = (CEntity *)_lockedEntity.getLink();
    if (entity)
    {
        // laser direction to the targeted
        vector3df t = entity->node->getAbsolutePosition();

        addLaser(p1, rotation, _laser1Texture);
        addLaser(p2, (t - p2).getHorizontalAngle(), _laser2Texture);
        addLaser(p3, rotation, _laser1Texture);
        addLaser(p4, (t - p4).getHorizontalAngle(), _laser2Texture);
    }
    else
    {
        addLaser(p1, rotation, _laser1Texture);
        addLaser(p2, rotation, _laser2Texture);
        addLaser(p3, rotation, _laser1Texture);
        addLaser(p4, rotation, _laser2Texture);
    }

    // Game->playSound(Game->laserSound, 0);

    irrklang::ISound *snd = Engine->sound->play2D("media/sound/28910__junggle__btn100.wav", false, false, true);
    if (snd)
    {
        snd->setVolume(0.2);
        snd->drop();
    }
}

void CSpacecraft::manageTorquesAndAngularVelocity(u32 t, SSpacecraftInstructions &instructions)
{
    const vector3df command(instructions.xyShip.X, instructions.xyShip.Y, instructions.roll);

    // Amortissement (toujours actif) : décroissance exponentielle. Avec une
    // commande constante, la vitesse tend vers command * _rotationMaxSpeed ;
    // sans commande, elle revient à 0.
    _angularVelocity *= _dampingFactor;
    _angularVelocity += command * (_rotationMaxSpeed * (1.0f - _dampingFactor));

    // Rotation du pas (degrés). La perturbation s'ajoute ici, pas à la vitesse.
    const f32 dt = (f32)Engine->dt_s;
    vector3df r(_angularVelocity.X * dt, _angularVelocity.Y * dt, 0);

    // Apply perturbation if needed (e.g., from collision)
    if (t >= _perturbationTTL)
        _perturbationTTL = 0;

    if (_perturbationTTL != 0)
    {
        r.Y += _random.randomf() * (f32)(_perturbationTTL - t) / 500 - 0.5;
        r.X += _random.randomf() * (f32)(_perturbationTTL - t) / 500 - 0.5;
    }

    // Apply XY rotation to ship node
    rotateNode(_shipNodeXY, r);
    // Apply roll around forward direction (local Z axis)
    rotateNode(_shipNodeZ, vector3df(0, 0, _angularVelocity.Z * dt));

    updateShipNodes(); // Needed because manageTorquesAndAngularVelocity() has changed rotations
}

void CSpacecraft::manageForcesAndVelocity(u32 t, SSpacecraftInstructions &instructions)
{
    // compute new speed vector given XY rotation of the ship
    matrix4 M;
    M.setRotationDegrees(_shipNodeXY->getAbsoluteTransformation().getRotationDegrees());
    vector3df target = vector3df(0, 0, 1);
    M.transformVect(target);
    target = target.normalize();

    // update body speed vector given the _shipNodeXY direction and min/max speeds
    const dReal *vODE = dBodyGetLinearVel(bodyID);
    vector3df v(vODE[0], vODE[1], vODE[2]);
    velocity = v.getLength();
    if (velocity < 0)
        velocity = 0;
    if (velocity > 300)
        velocity = 300;
    dBodySetLinearVel(bodyID, target.X * velocity, target.Y * velocity, target.Z * velocity);

    // apply force
    if (velocity == 0 && instructions.reactor == -1)
        target = vector3df(0);
    else
        target = target * _reactorForceInN * instructions.reactor;
    dBodyAddForce(bodyID, target.X, target.Y, target.Z);
}

#if 0
bool CSpacecraftPilotHuman::handleEvent(const SEvent& event)
{
    static u32 lastSpaceTime = -10000;

    if (Engine->timer->isStopped())
    {
        _userWeaponRequest = false;
        return false;
    }

    switch (event.EventType)
    {
        case EET_KEY_INPUT_EVENT:
        {
            if (event.KeyInput.Key == ' ' && event.KeyInput.PressedDown)
            {
                const u32 doubleKeyTapTime = 250;
                // À la réactivation : utiliser Engine->level->getTime(), pas
                // l'horloge réelle (cet état modifie la simulation).
                u32 t = Engine->timer->getRealTime();

                if ((t - lastSpaceTime) < doubleKeyTapTime)
                {
                    if (_autoPilot.activated)
                        say("autopilot-deactivated");
                    _autoPilot.activated = false;
                }
                else
                {
                    bool lastActivated = _autoPilot.activated;
                    _autoPilot.activated = true;
                    _cameraForShip = false;
                    CEntity* e = (CEntity*) _targetEntity.getLink();
                    if (e && e != _autoPilot.goalEntity.getLink())
                    {
                        _autoPilot.goalEntity.setLink(_targetEntity.getLink());
                        say("new-goal", doubleKeyTapTime);
                    }
                    if (!lastActivated)
                        say("autopilot-activated", doubleKeyTapTime);
                }
                lastSpaceTime = t;
                return true;
            }
            else if (event.KeyInput.Key == KEY_LSHIFT && event.KeyInput.PressedDown)
            {
                _cameraForShip = !_cameraForShip;
                if (_cameraForShip)
                {
                    if (_autoPilot.activated)
                        say("autopilot-deactivated");
                    _cursorControl->setPosition(0.5f, 0.5f);
                    _autoPilot.activated = false;
                }
                return true;
            }
            else if (event.KeyInput.Key == KEY_LCONTROL)
            {
                _userWeaponRequest = event.KeyInput.PressedDown;
                return true;
            }
            else if (event.KeyInput.Key == KEY_UP)
            {
                event.KeyInput.PressedDown ? _userReactorRequest = 1.0f : _userReactorRequest = 0.0f;
                return true;
            }
            else if (event.KeyInput.Key == KEY_DOWN)
            {
                event.KeyInput.PressedDown ? _userReactorRequest = -1.0f : _userReactorRequest = 0.0f;
                return true;
            }
            else if (event.KeyInput.Key == KEY_KEY_B && event.KeyInput.PressedDown)
            {
                say("buzz");
            }
            else if (event.KeyInput.Key == KEY_KEY_C && event.KeyInput.PressedDown && _cameraForShip)
            {
                _cameraInCockpit = !_cameraInCockpit;
            }
            return false;
        }

        case EET_MOUSE_INPUT_EVENT:
        {
            if (event.MouseInput.Event == EMIE_MOUSE_MOVED)
            {
                mousePosition = _cursorControl->getRelativePosition();
                return true;
            }
            else if (event.MouseInput.Event == EMIE_RMOUSE_PRESSED_DOWN && _targetEntity.getLink() != 0)
            {
                _lockedEntity.setLink(_targetEntity.getLink());
                if (_lockedEntity.getLink())
                    say("targetlocked");
                return true;
            }
            else if (event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN || event.MouseInput.Event == EMIE_LMOUSE_LEFT_UP)
            {
                _userWeaponRequest = event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN;
                return true;
            }
            return false;
        }

        default:
            return false;
            break;
    }

    return false;
}

void CSpacecraftPilotHuman::getInstructions(CSpacecraft* spacecraft, SSpacecraftInstructions& intructions)
{
    // get control from mouse / keyboard
    if (spacecraft->_cameraForShip)
    {
        instructions.xyShip = vector2df((mousePosition.Y - 0.5f) * 2, (mousePosition.X - 0.5f) * 2);
        instructions.xyAim = vector2df(0.0f, 0.0f);
    }
    else
    {
        instructions.xyShip = vector2df(0.0f, 0.0f);
        instructions.xyAim = vector2df((mousePosition.Y - 0.5f) * 2, (mousePosition.X - 0.5f) * 2);
    }
    instructions.reactor = _userReactorRequest;

    if (_autoPilot.activated)
    {
        // TODO: orbital parameters see http://math.15873.pagesperso-orange.fr/IntCercl.html

        CEntity* e = (CEntity*) _autoPilot.goalEntity.getLink();
        if (e)
            _autoPilot.target = e->node->getAbsolutePosition();

        vector3df v(_autoPilot.target - node->getAbsolutePosition());
        matrix4 M;
        M.setRotationDegrees(_shipNodeXY->getAbsoluteTransformation().getRotationDegrees());
        M.inverseRotateVect(v);
        f32 angleY = copysignf(acosf(v.Z / sqrtf(v.X * v.X + v.Z * v.Z)) * RADTODEG, v.X);
        f32 angleX = copysignf(acosf(v.Z / sqrtf(v.Y * v.Y + v.Z * v.Z)) * RADTODEG, v.Y);
        if (isnan(angleY))
            angleY = 0.0f;
        if (isnan(angleX))
            angleX = 0.0f;
        const f32 speedCoeffecient = 1.0f / 2.0f;
        const f32 degreesByStep = _rotationMaxSpeed * (f32)Engine->dt_s;
        const f32 angleMax = degreesByStep * speedCoeffecient;
        instructions.xyShip.Y = fabsf(angleY) > angleMax ? copysignf(speedCoeffecient, v.X) : angleY / degreesByStep;
        instructions.xyShip.X = fabsf(angleX) > angleMax ? -copysignf(speedCoeffecient, v.Y) : -angleX / degreesByStep;
    }
}
#endif

void CSpacecraft::getInstructions(SSpacecraftInstructions &instructions)
{
    // Get control from mouse / keyboard
    // Always pilot the ship directly (no separate aim/pivot mode)
    f32 mousePitch = (mousePosition.Y - 0.5f) * 2.0f;
    f32 mouseYaw   = (mousePosition.X - 0.5f) * 2.0f;

    // Zone morte circulaire : la souris n'est jamais exactement au centre.
    // Au-delà, la commande est remise à l'échelle pour rester continue.
    const f32 offset = sqrtf(mousePitch * mousePitch + mouseYaw * mouseYaw);
    const f32 scale = offset > _mouseDeadZone ? (offset - _mouseDeadZone) / ((1.0f - _mouseDeadZone) * offset) : 0.0f;
    mousePitch *= scale;
    mouseYaw *= scale;

    // Cancel visual roll in controls: keep mouse directions stable on screen.
    const f32 rollRad = _shipNodeZ->getRotation().Z * DEGTORAD;
    const f32 c = cosf(rollRad);
    const f32 s = sinf(rollRad);

    instructions.xyShip = vector2df(mousePitch * c - mouseYaw * s,
                                    mousePitch * s + mouseYaw * c);
    instructions.reactor = _userReactorRequest;
    // A = anti-horaire, E = horaire
    instructions.roll = (_userRollLeftRequest ? 1.0f : 0.0f) - (_userRollRightRequest ? 1.0f : 0.0f);
}

void CSpacecraft::beforeStep(u32 t)
{
    SSpacecraftInstructions instructions;

    // get spacecraft controls
    getInstructions(instructions);

    // manage control on ship
    manageTorquesAndAngularVelocity(t, instructions);
    manageForcesAndVelocity(t, instructions);

    // NOTE: after beforeStep, physics will be updated by ODE
}

void CSpacecraft::step(u32 t)
{
    // update ship nodes and associated ODE geometry after ODE applied physics
    updateShipNodes();
    updateGeomFromNode();          // needed because body and geom are not associated (physics and collisions are not managed the same way)
    updateCameraAndCockpitNodes(); // update entity related nodes

    // update targets (current and locked) once physics applied
    updateTargets(t);

    // manage fire
    if (_userWeaponRequest && t - _weaponLastTime > 120)
    {
        _weaponLastTime = t;
        useWeapon();
    }

    say();
}

void CSpacecraft::collision(CEntity *e)
{
    if (e->getType() == CGame::EET_METEOR)
    {
        u32 t = Engine->level->getTime();

        _perturbationTTL = t + 2000; // 2seconds of perturbation !

        if (healthPoints >= 10)
            healthPoints -= 10;
        else
            healthPoints = 0;
    }
}
