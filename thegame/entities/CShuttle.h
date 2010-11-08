#ifndef CSHUTTLE_H_
#define CSHUTTLE_H_

#include "CEntity.h"
#include "CAutomata.h"

#include "CGame.h"

using namespace d3;

class CShuttle : public CEntity, public CAutomata
{
public:
	enum E_TRANSITION {
		ET_START
	};
	
	enum E_STATE {
		ES_START
	};
	
	CAutomataGraph* G;
	
	CShuttle();
	virtual ~CShuttle();

	virtual void enterState(SAutomataRecord* s, void* data) {};
	virtual void exitState(SAutomataRecord* s, void* data) {};
	virtual void step(u32 t);
	virtual void collision(CEntity* e);	
	virtual u32 getType() { return CGame::EET_SHUTTLE; };
};

#endif /*CSHUTTLE_H_*/
