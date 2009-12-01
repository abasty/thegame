//
// C++ class: CMeteor
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef METEOR_H
#define METEOR_H

#include "irrlicht.h"
#include "ode/ode.h"

#include "CEngine.h"
#include "CEntity.h"
#include "CAutomata.h"
#include "CRandomGenerator.h"

#include "CGame.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

using namespace d3;

class CMeteorFactory;

class CMeteor : public CEntity, public CAutomata
{
public:

	enum E_TRANSITION {
		ET_START,
		ET_COLLISION,
		ET_STATE_TIME,
		ET_STOP,
		ET_BIG_THING_COLLISION,
	};
	
	enum E_STATE {
		ES_START,
		ES_FIRED,
		ES_EXPLODED_BEGIN,
		ES_EXPLODED_END,
		ES_STOP
	};
	
	u32 finalDuration;
	vector3df v;
	video::ITexture* texture;
	video::ITexture* fireTexture;
	IParticleSystemSceneNode* ps;
	IParticleSystemSceneNode* final;
	u32 stateTime;
	CMeteorFactory* factory;
	u32 explosionLevel;
	u32 deathTime;
	
	CMeteor(CMeteorFactory* theFactory, const vector3df& position);
	~CMeteor();
		
	void addFireEffect();
	void addExplodeEffect();
	
	virtual void enter(SAutomataDelta* s, void* data);
	virtual void exit(SAutomataDelta* s, void* data) {};
	virtual void step(u32 t);
	virtual void collision(CEntity* e);
	virtual u32 getType() { return CGame::EET_METEOR; };
	
private:
	video::ITexture* getFireTexture();
};

class CMeteorFactory
{
public:	
	u32 last_t;
	list<CMeteor*> objects;
	dSpaceID MeteorsSpaceID;
	IAnimatedMesh* mesh;
	CRandomGenerator R;
	CAutomataGraph* G;
	static SAutomataDelta GData[];
	CMeteor* selected;
	CMeteor* hilighted;
	CMeteor* launched;

	CMeteorFactory();
	~CMeteorFactory();

	CMeteor* addMeteor(const vector3df& position);
	void removeMeteor(CMeteor* meteor);
	void purge();
};

#endif
