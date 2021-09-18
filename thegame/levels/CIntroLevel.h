/*
 * CIntroLevel.h
 *
 *  Created on: 7 nov. 2010
 *      Author: alain
 */

#ifndef CINTROLEVEL_H_
#define CINTROLEVEL_H_

#include "irrlicht.h"

#include "CLevel.h"
#include "IEventHandler.h"

using namespace d3;
using namespace irr;
using namespace irr::video;

class CIntroLevel : public CLevel, implements IEventHandler
{
private:
    ITexture *_menu;
    ITexture *_back;

public:
    CIntroLevel();
    virtual ~CIntroLevel();

    virtual bool handleEvent(const SEvent &event);
    virtual void draw();
};

#endif /* CINTROLEVEL_H_ */
