//
// C++ class: CSpacecraft
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef SPACECRAFT_H
#define SPACECRAFT_H

#include "irrlicht.h"

#include "IEventHandler.h"
#include "CEngine.h"
#include "CEntity.h"
#include "CRandomGenerator.h"
#include "CLink.h"

#include "CGame.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;
using namespace irr::video;

struct SSpacecraftInstructions
{
    vector2df xyShip;
    f32 reactor;
    f32 roll;

    SSpacecraftInstructions() : xyShip(0), reactor(0), roll(0){};
};

class CSpacecraft : public CEntity, public IEventHandler
{
private:
    // Physics data
    f32 _massInKg;
    f32 _reactorForceInN;
    // Vitesse angulaire à pleine commande sur un axe (degrés/s). Ce n'est pas
    // un plafond : souris dans un coin, la commande dépasse un peu 1 par axe.
    f32 _rotationMaxSpeed;

    // Vitesse angulaire (degrés/s) : X tangage, Y lacet, Z roulis. Toujours
    // amortie : elle tend vers la commande et revient à 0 sans commande.
    vector3df _angularVelocity;
    f32 _dampingFactor; // exp(-dt / ROTATION_DAMPING_TIME), par pas
    f32 _mouseDeadZone; // rayon de la zone morte de la souris (commande 0..1)

    // targets data
    CLink _targetEntity;
    CLink _lockedEntity;

    // engine access to mouse
    gui::ICursorControl *_cursorControl;

    // user input
    bool _userWeaponRequest;
    f32 _userReactorRequest;
    bool _userRollLeftRequest;
    bool _userRollRightRequest;

    // Some local variables to handle time
    u32 _perturbationTTL;
    u32 _weaponLastTime;

    // Camera mode (cockpit or third person)
    bool _cameraInCockpit;

    // a pseudo-random generator
    CRandomGenerator _random;

    // irrlicht nodes. The entity node defines only the position of the spacecraft (empty node)
    ISceneNode *_shipNodeXY; // The ship node that defines XY rotation (empty node), i.e the direction
    ISceneNode *_shipNodeZ;  // The ship node that defines defines the BBOX and visual of the ship, also defines the Z rotation
    ICameraSceneNode *_cameraNode;
    ILightSceneNode *_lightNode;
    ISceneNode *_targetNode;
    ISceneNode *_lockedNode;
    ISceneNode *_cockpitNode;

    ITexture *_laser1Texture;
    ITexture *_laser2Texture;

    // speak
    const c8 *_sayBuffer;
    u32 _sayTime;

    void addLaser(const vector3df &aPosition, const vector3df &aRotation, ITexture *texture);
    void useWeapon();

    void updateShipNodes();
    void updateCameraAndCockpitNodes();
    void updateTargets(u32 t);

    void getInstructions(SSpacecraftInstructions &intructions);
    void manageTorquesAndAngularVelocity(u32 t, SSpacecraftInstructions &instructions);
    void manageForcesAndVelocity(u32 t, SSpacecraftInstructions &instructions);

    void say(const c8 *textID = 0, u32 waitTime = 0);

public:
    position2d<f32> mousePosition;

    f32 velocity;
    u32 healthPoints;

    CSpacecraft();
    virtual ~CSpacecraft();

    virtual bool handleEvent(const SEvent &event);

    virtual void beforeStep(u32 t);
    virtual CEntity *collide(u32 t) { return 0; };
    virtual void collision(CEntity *e);
    virtual void step(u32 t);

    const vector3df &getAngularVelocity() const { return _angularVelocity; }

    virtual u32 getType() { return CGame::EET_SPACECRAFT; };
    virtual u32 getNodeID() { return CGame::ENID_SPACECRAFT; };

    void updateCamera();
};

#endif // SPACECRAFT_H
