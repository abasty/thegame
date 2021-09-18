/*
 * CLink.cpp
 *
 *  Created on: 7 janv. 2011
 *      Author: alain
 */

#include "CLink.h"


CLink::CLink() : anchor(0)
{
}

CLink::~CLink()
{
    if (anchor)
        anchor->removeBacklink(this);
}

void CLink::setLink(CAnchor* newAnchor)
{
    if (anchor == newAnchor)
        return;

    if (anchor)
        anchor->removeBacklink(this);

    anchor = newAnchor;

    if (anchor)
        anchor->addBacklink(this);
}

void CLink::breakLink()
{
    anchor = 0;
}

CAnchor::CAnchor()
{
}

CAnchor::~CAnchor()
{
    list<CLink*>::Iterator i;

    for (i = _backlinks.begin(); i != _backlinks.end(); i++)
        (*i)->breakLink();

    _backlinks.clear();
}

list<CLink*>::Iterator CAnchor::find(CLink* backlink)
{
    list<CLink*>::Iterator i;

    for (i = _backlinks.begin(); i != _backlinks.end(); i++)
        if (*i == backlink)
            break;

    return i;
}

void CAnchor::removeBacklink(CLink* backlink)
{
    list<CLink*>::Iterator i = find(backlink);

    if (i != _backlinks.end())
    {
        _backlinks.erase(i);
    }
}

void CAnchor::addBacklink(CLink* backlink)
{
    list<CLink*>::Iterator i = find(backlink);

    if (i == _backlinks.end())
    {
        _backlinks.push_back(backlink);
    }
}

CAnchor *CLink::getLink()
{
    return anchor;
}
