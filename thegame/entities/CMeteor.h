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

#include "CppInterface.h"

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

class CMeteor : public CEntity, implements IAutomata, implements IAutomataEngine
{
public:

	enum E_TRANSITION {
		ET_START,
		ET_COLLISION,
		ET_TIMEOUT,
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

	static SAutomataRecord* getAutomataRecords()
	{
		static SAutomataRecord automataRecords[] =
		{
			{ CMeteor::ES_START, CMeteor::ET_START, CMeteor::ES_START },
			{ CMeteor::ES_START, CMeteor::ET_COLLISION, CMeteor::ES_FIRED },
			{ CMeteor::ES_START, CMeteor::ET_BIG_THING_COLLISION, CMeteor::ES_EXPLODED_BEGIN },

			{ CMeteor::ES_FIRED, CMeteor::ET_TIMEOUT, CMeteor::ES_EXPLODED_BEGIN },

			{ CMeteor::ES_EXPLODED_BEGIN, CMeteor::ET_TIMEOUT, CMeteor::ES_EXPLODED_END },

			{ CMeteor::ES_EXPLODED_END, CMeteor::ET_TIMEOUT, CMeteor::ES_STOP },

			{ IAutomata::ES_NONE, IAutomata::ET_NONE, IAutomata::ES_NONE },
		};

		return automataRecords;
	}

	CMeteor(CMeteorFactory* theFactory, const vector3df& position);
	virtual ~CMeteor();

	virtual void collision(CEntity* e);

	// IAutomataEngine wrapper
	virtual void transition(s32 delta) { _automata->transition(delta); };
	virtual void transition(s32 delta, void* data) { _automata->transition(delta, data); };
	virtual s32 getState() { return _automata->getState(); };

	// IAutomata
	virtual void enterState(SAutomataRecord* s, void* data);
	virtual void exitState(SAutomataRecord* s, void* data) {};

private:
	
	u32 FinalDuration;
	vector3df V;
	video::ITexture* Texture;
	video::ITexture* FireTexture;
	IParticleSystemSceneNode* ExplodingPS;
	IParticleSystemSceneNode* FinalPS;
	u32 StateTime;
	CMeteorFactory* Factory;
	u32 ExplosionLevel;
	u32 DeathTime;
	IAutomataEngine* _automata;
		
	void addFireEffect();
	void addExplodeEffect();
	
	virtual void step(u32 t);
	virtual u32 getType() { return CGame::EET_METEOR; };
	
	video::ITexture* getFireTexture();
};

class CMeteorFactory
{
public:	
	u32 last_t;
	dSpaceID MeteorsSpaceID;
	IMesh* mesh;
	CRandomGenerator R;
	CAutomataGraph* G;
	static SAutomataRecord GData[];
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
