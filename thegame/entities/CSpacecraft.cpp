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
using namespace d3;

CSpacecraft::CSpacecraft() : _userReactorRequest(0), _cameraForShip(true), _cameraInCockpit(true), _sayBuffer(0), _sayTime(0), velocity(52), healthPoints(100)
{
    CLuaContext config("scripts/CSpacecraft");

    Engine->registerForEvents(this);
    _cursorControl = Engine->device->getCursorControl();
    _cursorControl->setPosition(0.5f, 0.5f);
    mousePosition = _cursorControl->getRelativePosition();

    _massInKg = 1e+3f;
    _reactorForceInN = _massInKg * 100.0f; // this will give a 100 m.s-2 acceleration each time applied

    // The entity node defines only the position of the spacecraft (empty node)
    node = Engine->scene->addEmptySceneNode(0, 0);

    // The aim node
    _aimNode = Engine->scene->addEmptySceneNode(node, 0);

    // The ship node that defines XY rotation (empty node), i.e the direction
    _shipNodeXY = Engine->scene->addEmptySceneNode(node, 0);
    _shipNodeXY->setVisible(_cameraForShip && !_cameraInCockpit);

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
    _targetNode->setVisible(false);

    // Locked node
    _lockedNode = Engine->scene->addBillboardSceneNode(0, core::dimension2d<f32>(50.0f, 50.0f));
    texture = Engine->driver->getTexture("media/images/cercle-red.png");
    _lockedNode->setMaterialTexture(0, texture);
    _lockedNode->setMaterialFlag(video::EMF_LIGHTING, false);
    _lockedNode->setMaterialType(video::EMT_TRANSPARENT_ALPHA_CHANNEL);
    _lockedNode->setVisible(false);

    _perturbationTTL = 0;
    _userWeaponRequest = false;
    _weaponLastTime = 0;

    _rotateSpeedInDegreesByFrame = 120.0f * Engine->dt_s;

    _laser1Texture = Engine->driver->getTexture(config.getAsString("spacecraft.laser1", "media/laser/laser-red-round.png"));
    _laser2Texture = Engine->driver->getTexture(config.getAsString("spacecraft.laser2", "media/laser/laser-green-round.png"));

    say("buzz");
}

CSpacecraft::~CSpacecraft()
{
    Engine->unRegisterForEvents(this);
    _targetNode->remove();
    _lockedNode->remove();
    _aimNode->remove();
    node->remove();
}

void CSpacecraft::say(const c8 *textID, u32 waitTime)
{
    if (textID == 0 && _sayBuffer != 0)
    {
        if (Engine->timer->getRealTime() >= _sayTime)
        {
            Engine->say2D(_autoPilot.voice, _sayBuffer);
            _sayBuffer = 0;
        }
    }
    else
    {
        _sayBuffer = textID;
        _sayTime = Engine->timer->getRealTime() + waitTime;
    }
}

bool CSpacecraft::handleEvent(const SEvent &event)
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
                CEntity *e = (CEntity *)_targetEntity.getLink();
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

void CSpacecraft::updateShipNodes()
{
    node->updateAbsolutePosition();
    _aimNode->updateAbsolutePosition();
    _shipNodeXY->updateAbsolutePosition();
    _shipNodeZ->updateAbsolutePosition();
}

void CSpacecraft::updateCameraAndCockpitNodes()
{
    // update camera position and rotation given the controlled node (aim or ship)
    vector3df r = (_cameraForShip ? _shipNodeZ : _aimNode)->getAbsoluteTransformation().getRotationDegrees();
    vector3df p = node->getPosition();

    matrix4 M;
    M.setRotationDegrees(r);
    vector3df target = vector3df(0, 0, 1);
    M.transformVect(target);
    target = target.normalize();
    vector3df up = vector3df(0, 1, 0);
    M.transformVect(up);
    up = up.normalize();

    if (_cameraForShip && !_cameraInCockpit)
        _cameraNode->setPosition(p - target * 50 + up * 20);
    else
        _cameraNode->setPosition(p);
    _cameraNode->setUpVector(up);
    _cameraNode->setTarget(p + target);
    _cameraNode->updateAbsolutePosition();

    // update cockpit node and aim node if needed
    _cockpitNode->setVisible(_cameraForShip && _cameraInCockpit);
    _shipNodeXY->setVisible(_cameraForShip && !_cameraInCockpit);

    if (_cameraForShip)
    {
        if (_cameraInCockpit)
        {
            _cockpitNode->setPosition(p + target * 2.0f);
            _cockpitNode->setRotation(r);
        }
        _aimNode->setRotation(r);
    }

    // update sound listener position TODO: Add the velocity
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
    N.setRotationDegrees(angle);			   // rotation to add
    M *= N;
    node->setRotation(M.getRotationDegrees());
}

void CSpacecraft::updateTargets(u32 t)
{
    matrix4 M;
    vector3df target;

    // get ship/aim target vector
    M.setRotationDegrees((_cameraForShip ? _shipNodeXY : _aimNode)->getRotation());
    target = vector3df(0, 0, 1);
    M.transformVect(target);
    target = target.normalize();

    // find target entity
    vector3df start(node->getAbsolutePosition());
    vector3df end(start + target * 2000.0);
    line3d<f32> ray(start, end);
    CEntity *e = Engine->level->getEntityFromRay(ray, CGame::ENID_TARGETABLE);
    if (e)
        _targetEntity.setLink(e);

    // update target node
    e = (CEntity *)_targetEntity.getLink();
    _targetNode->setVisible(e);
    if (e)
        _targetNode->setPosition(e->node->getAbsolutePosition());

    // update locked node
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
    // update ship position
    updateShipNodes();

    // absolute pos / rot of the ship
    matrix4 M = _aimNode->getAbsoluteTransformation();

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

    irrklang::ISound* snd = Engine->sound->play2D("media/sound/28910__junggle__btn100.wav", false, false, true);
    if (snd)
    {
        snd->setVolume(0.2);
        snd->drop();
    }
}

void CSpacecraft::manageTorquesAndAngularVelocity(u32 t, SSpacecraftInstructions &instructions)
{
    vector3df r;

    // rotation to apply to the ship node
    r = vector3df(instructions.xyShip.X * _rotateSpeedInDegreesByFrame, instructions.xyShip.Y * _rotateSpeedInDegreesByFrame, 0);

    // apply perturbation if needed
    // TODO: apply perturbation on position (like air hole)
    if (t >= _perturbationTTL)
        _perturbationTTL = 0;

    if (_perturbationTTL != 0)
    {
        r.Y += _random.randomf() * (f32)(_perturbationTTL - t) / 500 - 0.5;
        r.X += _random.randomf() * (f32)(_perturbationTTL - t) / 500 - 0.5;
    }

    // Finally apply the XY rotation that defines the direction of the ship / aim
    rotateNode(_shipNodeXY, r);

    // The next line just adjust Z rotation of the ship
    /*	if (cameraForShip)
        _shipNodeZ->setRotation(vector3df(0.0, 0.0, -relativeRotation.Y * 16.0)); */

    // rotation to apply to the aim node
    r = vector3df(instructions.xyAim.X * _rotateSpeedInDegreesByFrame, instructions.xyAim.Y * _rotateSpeedInDegreesByFrame, 0);

    // Finally apply the XY rotation that defines the direction of the ship / aim
    rotateNode(_aimNode, r);

    updateShipNodes(); // This is needed because manageTorquesAndAngularVelocity() has changed rotations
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
        const f32 angleMax = _rotateSpeedInDegreesByFrame * speedCoeffecient;
        instructions.xyShip.Y = fabsf(angleY) > angleMax ? copysignf(speedCoeffecient, v.X) : angleY / _rotateSpeedInDegreesByFrame;
        instructions.xyShip.X = fabsf(angleX) > angleMax ? -copysignf(speedCoeffecient, v.Y) : -angleX / _rotateSpeedInDegreesByFrame;
    }
}
#endif

void CSpacecraft::getInstructions(SSpacecraftInstructions &instructions)
{
    // get control from mouse / keyboard
    if (_cameraForShip)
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

        CEntity *e = (CEntity *)_autoPilot.goalEntity.getLink();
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
        const f32 angleMax = _rotateSpeedInDegreesByFrame * speedCoeffecient;
        instructions.xyShip.Y = fabsf(angleY) > angleMax ? copysignf(speedCoeffecient, v.X) : angleY / _rotateSpeedInDegreesByFrame;
        instructions.xyShip.X = fabsf(angleX) > angleMax ? -copysignf(speedCoeffecient, v.Y) : -angleX / _rotateSpeedInDegreesByFrame;
    }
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
    updateGeomFromNode();		   // needed because body and geom are not associated (physics and collisions are not managed the same way)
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
        u32 t = Engine->timer->getTime();

        _perturbationTTL = t + 2000; // 2seconds of perturbation !

        if (healthPoints >= 10)
            healthPoints -= 10;
        else
            healthPoints = 0;
    }
}
