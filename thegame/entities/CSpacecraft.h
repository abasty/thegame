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
using namespace d3;

struct SSpacecraftInstructions
{
    vector2df xyShip;
    vector2df xyAim;
    f32 reactor;

    SSpacecraftInstructions() : xyShip(0), xyAim(0), reactor(0){};
};

struct SAutoPilot
{
private:
public:
    bool activated;
    const char *voice;
    CLink goalEntity;
    vector3df target;
    f32 radius;

    //	SAutoPilot() : activated(false), voice("dolores-en"), target(0), radius(0) {}
    SAutoPilot() : activated(false), voice((Engine->Timer->getRealTime() & 1) == 0 ? "lucas-fr" : "dolores-en"), target(0), radius(0) {}
};

class CSpacecraft : public CEntity, implements IEventHandler
{
private:
    // Physics data
    f32 _massInKg;
    f32 _reactorForceInN;
    f32 _rotateSpeedInDegreesByFrame;

    // targets data
    CLink _targetEntity;
    CLink _lockedEntity;

    // auto pilot data
    SAutoPilot _autoPilot;

    // engine access to mouse
    gui::ICursorControl *_cursorControl;

    // user input
    bool _userWeaponRequest;
    f32 _userReactorRequest;

    // Some local variables to handle time
    u32 _perturbationTTL;
    u32 _weaponLastTime;

    // Camera modes
    bool _cameraForShip;
    bool _cameraInCockpit;

    // a pseudo-random generator
    CRandomGenerator _random;

    // irrlicht nodes. The entity node defines only the position of the spacecraft (empty node)
    ISceneNode *_aimNode;	 // The aim node that defines the rotation of the aim (empty node)
    ISceneNode *_shipNodeXY; // The ship node that defines XY rotation (empty node), i.e the direction
    ISceneNode *_shipNodeZ;	 // The ship node that defines defines the BBOX and visual of the ship, also defines the Z rotation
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

    virtual u32 getType() { return CGame::EET_SPACECRAFT; };
    virtual u32 getNodeID() { return CGame::ENID_SPACECRAFT; };

    void updateCamera();
};

#endif // SPACECRAFT_H
