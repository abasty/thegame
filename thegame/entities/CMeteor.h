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

class CMeteorShared;

class CMeteor : public CEntity, implements IAutomata, implements IAutomataEngine
{
private:
	u32 FinalDuration;
	vector3df V;
	video::ITexture* Texture;
	video::ITexture* FireTexture;
	IParticleSystemSceneNode* ExplodingPS;
	IParticleSystemSceneNode* FinalPS;
	u32 StateTime;
	u32 ExplosionLevel;
	u32 DeathTime;
	IAutomataEngine* _automata;

	void addFireEffect();
	void addExplodeEffect();
	video::ITexture* getFireTexture();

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

	CMeteor(IMesh* mesh, const vector3df& position);
	virtual ~CMeteor();

	// Fields shared by all CMeteor instances
	static CMeteorShared* shared;

	// From CEntity
	virtual void collision(CEntity* e);

	// IAutomataEngine wrapper
	virtual void transition(s32 delta, void* data = 0) { _automata->transition(delta, data); };
	virtual s32 getState() { return _automata->getState(); };

	// IAutomata
	virtual void enterState(SAutomataRecord* s, void* data);
	virtual void exitState(SAutomataRecord* s, void* data) {};

	// From CEntity and IStepable
	virtual void step(u32 t);
	virtual u32 getType() { return CGame::EET_METEOR; };
	virtual u32 getNodeID() { return CGame::ENID_METEOR; };
};

class CMeteorShared
{
private:
	friend class CMeteor;
	CRandomGenerator explosionGenerator;
	CAutomataGraph* G;

public:
	CMeteorShared();
	virtual ~CMeteorShared();
};

#endif
