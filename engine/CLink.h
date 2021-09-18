/*
 * CLink.h
 *
 *  Created on: 7 janv. 2011
 *      Author: alain
 */

#ifndef CLINK_H_
#define CLINK_H_

#include <irrList.h>
using namespace irr;
using namespace irr::core;

// ** This version is not thread safe **

// These two classes manage dynamic references to other classes.
// A class that can be referenced must be a specialization of CAnchor
// A class can reference one or more CAnchor by embedding one or more CLink members
// The anchor member of a CLink object is a pointer to the referenced CAnchor object.
// When a CAnchor object is destroyed, the anchor member of the CLink objects
// that reference the CAnchor object are set to 0. So a non-0 anchor member
// of a CLink object, always reference an existing CAnchor object.
// This is achieved by maintaining a backlinks list in each CAnchor object.
// The lists in all CAnchor objects are automatically updated when a CLink
// object is set to a new anchor or destroyed. So each element in a backlinks
// list always refer to an existing CLink object.

class CAnchor;

class CLink
{
private:
    friend class CAnchor;
    CAnchor* anchor;
    void breakLink();

public:
    CLink();
    virtual ~CLink();

    void setLink(CAnchor* newAnchor);
    CAnchor* getLink();
};

class CAnchor
{
private:
    friend class CLink;
    list<CLink*> _backlinks;
    list<CLink*>::Iterator find(CLink* backlink);
    void addBacklink(CLink* backlink);
    void removeBacklink(CLink* backlink);

public:
    CAnchor();
    virtual ~CAnchor();
};

#endif /* CLINK_H_ */
