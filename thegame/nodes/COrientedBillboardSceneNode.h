/*
 * COrientedBillboardSceneNode.h
 *
 *  Created on: Jan 7, 2010
 *      Author: alain
 */

#ifndef CROTATIVEFACESCENENODE_H_
#define CROTATIVEFACESCENENODE_H_

#include "irrlicht.h"

using namespace irr;
using namespace irr::scene;

class COrientedBillboardSceneNode : public ISceneNode
{
private:
    core::dimension2d<f32> Size;
    core::aabbox3d<f32> BBox;
    video::SMaterial Material;

    video::S3DVertex vertices[4];
    u16 indices[6];

public:
    //! constructor
    COrientedBillboardSceneNode(
        ISceneNode *parent, ISceneManager *mgr, s32 id,
        const core::vector3df &position, const core::dimension2d<f32> &size,
        video::SColor colorTop = video::SColor(0xFFFFFFFF),
        video::SColor colorBottom = video::SColor(0xFFFFFFFF));

    virtual ~COrientedBillboardSceneNode();

    //! pre render event
    virtual void OnRegisterSceneNode();

    //! render
    virtual void render();

    //! returns the axis aligned bounding box of this node
    virtual const core::aabbox3d<f32> &getBoundingBox() const;

    //! sets the size of the billboard
    virtual void setSize(const core::dimension2d<f32> &size);

    //! gets the size of the billboard
    virtual const core::dimension2d<f32> &getSize() const;

    virtual video::SMaterial &getMaterial(u32 i);

    //! returns amount of materials used by this scene node.
    virtual u32 getMaterialCount() const;

    //! Set the color of all vertices of the billboard
    //! \param overallColor: the color to set
    virtual void setColor(const video::SColor &overallColor);

    //! Set the color of the top and bottom vertices of the billboard
    //! \param topColor: the color to set the top vertices
    //! \param bottomColor: the color to set the bottom vertices
    virtual void setColor(const video::SColor &topColor, const video::SColor &bottomColor);

    //! Gets the color of the top and bottom vertices of the billboard
    //! \param[out] topColor: stores the color of the top vertices
    //! \param[out] bottomColor: stores the color of the bottom vertices
    virtual void getColor(video::SColor &topColor, video::SColor &bottomColor) const;

    //! Creates a clone of this scene node and its children.
    virtual ISceneNode *clone(ISceneNode *newParent = 0, ISceneManager *newManager = 0);
};

#endif /* CROTATIVEFACESCENENODE_H_ */
