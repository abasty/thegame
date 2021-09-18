//
// C++ Implementation: CRandomGenerator
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include "CRandomGenerator.h"

namespace d3
{

CRandomGenerator::CRandomGenerator(u32 seed1, u32 seed2)
{
    m_z = seed1;
    m_w = seed2;
}

CRandomGenerator::~CRandomGenerator()
{
}

s32 CRandomGenerator::random()
{
    m_z = 36969 * (m_z & 65535) + (m_z >> 16);
    m_w = 18000 * (m_w & 65535) + (m_w >> 16);
    return ((m_z << 16) + m_w) & 0x7FFFFFFF;
}

s32 CRandomGenerator::random(s32 n)
{
    return random() % n;
}

f32 CRandomGenerator::randomf()
{
    return (f32) (random() & 0x00FFFFFF) / 16777216.0;
}



}
