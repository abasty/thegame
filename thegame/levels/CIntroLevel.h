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

using namespace irr;
using namespace irr::video;

class CIntroLevel : public CLevel, public IEventHandler
{
private:
    enum EButtonID
    {
        EBI_PLAY_BARREL = 101,
        EBI_PLAY_SIMPLE = 102,
        EBI_QUIT        = 103,
    };

    ITexture          *_back;
    gui::IGUIFont     *_menuFont;

public:
    CIntroLevel();
    virtual ~CIntroLevel();

    virtual bool handleEvent(const SEvent &event);
    virtual void draw();
};

#endif /* CINTROLEVEL_H_ */
