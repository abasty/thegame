//
// C++ Interface: CRandomGenerator
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#ifndef CRANDOMGENERATOR_H_
#define CRANDOMGENERATOR_H_

#include "irrlicht.h"

using namespace irr;
using namespace irr::core;

namespace d3
{

class CRandomGenerator
{
public:
    CRandomGenerator(u32 seed1 = 36969, u32 seed2 = 18000);
    virtual ~CRandomGenerator();

    s32 random();
    s32 random(s32 n);
    f32 randomf();

private:
    u32 m_w;
    u32 m_z;
};

}

#endif /*CRANDOMGENERATOR_H_*/
