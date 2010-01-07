/*
 * CRotativeFaceSceneNode.cpp
 *
 *  Created on: Jan 7, 2010
 *      Author: alain
 *
 *  Code derived from CBillboardScenNode.cpp
 */

#include "CRotativeFaceSceneNode.h"


//! constructor
CRotativeFaceSceneNode::CRotativeFaceSceneNode(ISceneNode* parent, ISceneManager* mgr, s32 id,
			const core::vector3df& position, const core::dimension2d<f32>& size,
			video::SColor colorTop, video::SColor colorBottom)
	: ISceneNode(parent, mgr, id, position)
{
	setSize(size);

	indices[0] = 0;
	indices[1] = 2;
	indices[2] = 1;
	indices[3] = 0;
	indices[4] = 3;
	indices[5] = 2;

	vertices[0].TCoords.set(1.0f, 1.0f);
	vertices[0].Color = colorBottom;

	vertices[1].TCoords.set(1.0f, 0.0f);
	vertices[1].Color = colorTop;

	vertices[2].TCoords.set(0.0f, 0.0f);
	vertices[2].Color = colorTop;

	vertices[3].TCoords.set(0.0f, 1.0f);
	vertices[3].Color = colorBottom;

	Material.Lighting = false;
//	Material.BackfaceCulling = false;
}

CRotativeFaceSceneNode::~CRotativeFaceSceneNode()
{
	// TODO Auto-generated destructor stub
}


//! pre render event
void CRotativeFaceSceneNode::OnRegisterSceneNode()
{
	if (IsVisible)
		SceneManager->registerNodeForRendering(this);

	ISceneNode::OnRegisterSceneNode();
}


//! render
void CRotativeFaceSceneNode::render()
{
	video::IVideoDriver* driver = SceneManager->getVideoDriver();
	ICameraSceneNode* camera = SceneManager->getActiveCamera();

	if (!camera || !driver)
		return;

	core::vector3df O = getAbsolutePosition();

	// make face rotate to the camera around its Z axis
	core::vector3df OC = camera->getAbsolutePosition() - O;	// camera pos in node base
	OC.Z = 0;  // project the vector on the XY plan

	core::vector3df OW = -OC.crossProduct(core::vector3df(0, 0, 1)).normalize() * 0.5 * Size.Width;
	//	OW = core::vector3df(0, 0.5 * Size.Width, 0);
	// TODO: if OM and OZ are //, OM is null and we cannot view the laser (we are on the same axe)

	core::vector3df OH = core::vector3df(0, 0, 0.5 * Size.Height);
/*

	core::vector3df campos = camera->getAbsolutePosition();

 	core::vector3df target = camera->getTarget();
	core::vector3df up = camera->getUpVector();

	core::vector3df view = target - campos;
	view.normalize();

	core::vector3df horizontal = up.crossProduct(view);
	if ( horizontal.getLength() == 0 )
	{
		horizontal.set(up.Y,up.X,up.Z);
	}
	horizontal.normalize();
	horizontal *= 0.5f * Size.Width;

	core::vector3df vertical = horizontal.crossProduct(view);
	vertical.normalize();
	vertical *= 0.5f * Size.Height;

	view *= -1.0f;

	for (s32 i=0; i<4; ++i)
		vertices[i].Normal = view;*/

	vertices[0].Pos = O + OW + OH;
	vertices[1].Pos = O + OW - OH;
	vertices[2].Pos = O - OW - OH;
	vertices[3].Pos = O - OW + OH;

	// draw

	if ( DebugDataVisible & scene::EDS_BBOX )
	{
		driver->setTransform(video::ETS_WORLD, AbsoluteTransformation);
		video::SMaterial m;
		m.Lighting = false;
		driver->setMaterial(m);
		driver->draw3DBox(BBox, video::SColor(0,208,195,152));
	}

	driver->setTransform(video::ETS_WORLD, core::IdentityMatrix);

	driver->setMaterial(Material);

	driver->drawIndexedTriangleList(vertices, 4, indices, 2);
}


//! returns the axis aligned bounding box of this node
const core::aabbox3d<f32>& CRotativeFaceSceneNode::getBoundingBox() const
{
	return BBox;
}


//! sets the size of the billboard
void CRotativeFaceSceneNode::setSize(const core::dimension2d<f32>& size)
{
	Size = size;

	if (Size.Width == 0.0f)
		Size.Width = 1.0f;

	if (Size.Height == 0.0f )
		Size.Height = 1.0f;

	f32 avg = (size.Width + size.Height)/6;
	BBox.MinEdge.set(-avg,-avg,-avg);
	BBox.MaxEdge.set(avg,avg,avg);
}


video::SMaterial& CRotativeFaceSceneNode::getMaterial(u32 i)
{
	return Material;
}


//! returns amount of materials used by this scene node.
u32 CRotativeFaceSceneNode::getMaterialCount() const
{
	return 1;
}


//! gets the size of the billboard
const core::dimension2d<f32>& CRotativeFaceSceneNode::getSize() const
{
	return Size;
}

//! Set the color of all vertices of the billboard
//! \param overallColor: the color to set
void CRotativeFaceSceneNode::setColor(const video::SColor & overallColor)
{
	for(u32 vertex = 0; vertex < 4; ++vertex)
		vertices[vertex].Color = overallColor;
}


//! Set the color of the top and bottom vertices of the billboard
//! \param topColor: the color to set the top vertices
//! \param bottomColor: the color to set the bottom vertices
void CRotativeFaceSceneNode::setColor(const video::SColor & topColor, const video::SColor & bottomColor)
{
	vertices[0].Color = bottomColor;
	vertices[1].Color = topColor;
	vertices[2].Color = topColor;
	vertices[3].Color = bottomColor;
}


//! Gets the color of the top and bottom vertices of the billboard
//! \param[out] topColor: stores the color of the top vertices
//! \param[out] bottomColor: stores the color of the bottom vertices
void CRotativeFaceSceneNode::getColor(video::SColor & topColor, video::SColor & bottomColor) const
{
	bottomColor = vertices[0].Color;
	topColor = vertices[1].Color;
}


//! Creates a clone of this scene node and its children.
ISceneNode* CRotativeFaceSceneNode::clone(ISceneNode* newParent, ISceneManager* newManager)
{
	if (!newParent)
		newParent = Parent;
	if (!newManager)
		newManager = SceneManager;

	CRotativeFaceSceneNode* nb = new CRotativeFaceSceneNode(newParent,
		newManager, ID, RelativeTranslation, Size);

	nb->cloneMembers(this, newManager);
	nb->Material = Material;

	nb->drop();
	return nb;
}

