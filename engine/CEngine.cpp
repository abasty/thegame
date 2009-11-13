//
// C++ Implementation: CD3Core
//
// Description:
//
//
// Author: Alain Basty,,, <alain.basty@free.fr>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include <getopt.h>
#include <pthread.h>

#include "irrlicht.h"
#include "ode/ode.h"

#include "CEngine.h"

using namespace irr;
using namespace irr::scene;
using namespace d3;

CEngine* Engine = NULL;

class CCoreEventReceiver : public IEventReceiver
{
	public:
		CCoreEventReceiver() {}

 		virtual bool OnEvent(const SEvent& event)
 		{
 			return Engine->event(event);
 		};
};

s32 CEngine::random()
{
    m_z = 36969 * (m_z & 65535) + (m_z >> 16);
    m_w = 18000 * (m_w & 65535) + (m_w >> 16);
    return ((m_z << 16) + m_w) & 0x7FFFFFFF; 
}

s32 CEngine::random(s32 n)
{
    return random() % n; 
}

CEngine::CEngine(int argc, char* argv[])
{
	video::E_DRIVER_TYPE driverType = video::EDT_OPENGL;
	f32 Scale = 1.0;
	bool fullscreen = false;
	
	const struct option long_options[] =
	{
		{"geometry", 1, 0, 'g'},
		{"scale", 1, 0, 's'},
		{0, 0, 0, 0}
	};
	
	int c;
	int option_index;
	
	Engine = this;
	Driver = 0;
	Device = 0;
	Smgr = 0;
	SkyBox = 0;
	Env = 0;
	LastLoadedModel = 0;
	ArgC = argc;
	ArgV = argv;
	Background = video::SColor(255, 180, 180, 180);
	AnimationEndCallBack = NULL; //new CLuaAnimationEndCallBack();
	PhysicsWorldID = 0;
	PhysicsHitboxesSpaceID = 0;
	FrameDeltaTimeMs = 30;		// update physics each 30ms
	FrameDeltaTimeS = (dReal) FrameDeltaTimeMs / (dReal) 1000.0; //  (i.e. 0.1s)
	m_z = 36969;
	m_w = 18000;	

	Width = 800;
	Height = 450;

	while ((c = getopt_long(ArgC, ArgV, "g:s:f", long_options, &option_index)) != -1)
	{
		switch (c)
		{
			case 's':
				Scale = atof(optarg);
				break;
			case 'g':
			{
				int W, H;
				char* end;
				W = strtoul(optarg, &end, 0);
				if (W <= 0)
					break;
				H = strtoul(++end, NULL, 0);
				if (H <= 0)
					break;
				Width = W;
				Height = H;
				break;
			}
			case 'f':
				fullscreen = true;
			default:
				break;
		}
	}
	
	// TODO Enable Shadows
	Device = createDevice(driverType, core::dimension2d<s32>(Width, Height),
		16, fullscreen, false, false, new CCoreEventReceiver());

	if (Device == 0)
		return; // could not create selected Driver.

	// Open ODE physics engine
	dInitODE2(0);

	Device->setWindowCaption(L"D3");
	
	Driver = Device->getVideoDriver();
	Smgr = Device->getSceneManager();
	Env = Device->getGUIEnvironment();
	FileSystem = Device->getFileSystem();
	Timer = Device->getTimer();
	Smgr->getParameters()->setAttribute(COLLADA_CREATE_SCENE_INSTANCES, true);
	Driver->setTextureCreationFlag(video::ETCF_ALWAYS_32_BIT, true);
	Font = Env->getBuiltInFont();

	if (optind < ArgC)
	{
		while (optind < ArgC)
		{
			core::stringc filename (ArgV[optind++]);
			core::stringc extension;
			core::getFileNameExtension ( extension, filename );
			extension.make_lower();
			
			printf("Loading %s\n", filename.c_str());
			mediaLoad(filename.c_str());
			if (LastLoadedModel && Scale != 1.0) 
			{
				LastLoadedModel->setScale(core::vector3df(Scale, Scale, Scale));
			}
			if (LastLoadedModel)
			{
				ICameraSceneNode* camera = Smgr->addCameraSceneNodeMaya();
				camera->setTarget(core::vector3df(0.0, 0.0, 0.0));
				camera->drop();
			}
		}
	}

	// Add local folders for dev phase
	FileSystem->addFolderFileArchive(".");
	FileSystem->addFolderFileArchive("media");

	// Add media zip files for prod phase
	bool mediaLoaded = FileSystem->addZipFileArchive("main.d3");
	if (!mediaLoaded)	
		mediaLoaded = FileSystem->addZipFileArchive(FileSystem->getAbsolutePath(FileSystem->getFileDir(ArgV[0]) + "/main.d3").c_str());
	if (!mediaLoaded)
		Device->getLogger()->log("No media found.", ELL_WARNING);
	
	// NOTE: we can change "time speed" for replay action
	//Timer->setSpeed(0.5);

	FrameNextTime = Timer->getRealTime();
	
//	init(Timer->getTime());
}

CEngine::~CEngine()
{
	fputs("\n", stdout);
	fflush(stdout);
}

bool CEngine::event(const SEvent& event)
{
	return false;
}

void CEngine::step(u32 t)
{
	// Here is game logic...
	
	// Run ODE integrator (i.e. move ODE bodies) and update irrlicht nodes (+ associated ODE geometries or done in updateGeoms?)
	if (PhysicsWorldID)
		dWorldQuickStep(PhysicsWorldID, FrameDeltaTimeS * Timer->getSpeed());
	// Update irrlicht nodes from bodies. Also update geometries associated with bodies
	updateNodes();
	
	// Update bones in irrlicht nodes
	updateBones();
	
	// Update geometries associated with irrlicth nodes and bones
	updateGeoms();

	// TODO: Collision detection. This will update again irrlicht nodes (avoiding collision, create FX, call collision callbacks, etc)
	if (PhysicsHitboxesSpaceID)
		dSpaceCollide(PhysicsHitboxesSpaceID, 0, &CEngine::hitboxesCallback);
}

void CEngine::draw()
{
	Smgr->drawAll();
	// Env->drawAll();
	
	if (Font)
	{
		core::stringw str(L"FPS: ");
		str.append(core::stringw(Driver->getFPS()));
		str += L" Tris: ";
		str.append(core::stringw(Driver->getPrimitiveCountDrawn()));
		if (LastLoadedModel)
		{
			str += L" Buffers = ";
			str.append(core::stringw(LastLoadedModel->getMaterialCount()));
		}
		Font->draw(str.c_str(), core::rect<s32>(0, 0, 300, 50), video::SColor(255,0,0,255));
	}
}   

// apply bodies position / rotation to irrlicht associated nodes
void CEngine::updateNodes(void)
{
	// Update nodes from ODE objects
	core::list<dBodyID>::Iterator iter;
	dBodyID bodyID;
	ISceneNode* node;
	const dReal* odeVector;
	core::vector3df rotation;

	for(iter = Bodies.begin(); iter != Bodies.end(); iter++)
	{
		bodyID = *iter;
		node = (ISceneNode*) dBodyGetData(bodyID);

		// apply position
		odeVector = dBodyGetPosition(bodyID);
		node->setPosition(core::vector3df((f32) odeVector[0], (f32) odeVector[1], (f32) odeVector[2]));

		// apply rotation
		odeVector = dBodyGetQuaternion(bodyID);
		core::quaternion(odeVector[1], odeVector[2], odeVector[3], odeVector[0]).toEuler(rotation);
		rotation *= core::RADTODEG;
		node->setRotation(rotation);

		node->updateAbsolutePosition();
	}

	// Update nodes from lua script
	// TODO: Call Lua d3_node_move_callback()
}

// Called by the renderer after device->run() and before drawing. At this time all visible irrlicht objects
// have been updated. We then update irrlicht physic objects and related ODE objetcs.
void CEngine::updateBones(void)
{
	core::list<IAnimatedMeshSceneNode*>::Iterator iter;

	for(iter = AnimatedModels.begin(); iter != AnimatedModels.end(); iter++)
	{
		(*iter)->animateJoints();
	}
}

void CEngine::updateGeoms(void)
{
	// Geoms linked with ODE bodies have been updated by ODE

	// Now update geoms computed from 1 or 2 irrlicht nodes.
/*	core::list<CPhysicsSceneNode*>::Iterator iter;

	for(iter = Geoms.begin(); iter != Geoms.end(); iter++)
	{
		(*iter)->update();
		
	}*/
}

void* CEngine::mediaLoad(const c8* fn)
{
	// modify the name if it a .pk3 file

	core::stringc filename (fn);

	core::stringc extension;
	core::getFileNameExtension (extension, filename);
	extension.make_lower();

	// if a texture is loaded apply it to the current model..
	if (extension == ".jpg" ||
		extension == ".pcx" ||
		extension == ".png" ||
		extension == ".ppm" ||
		extension == ".pgm" ||
		extension == ".pbm" ||
		extension == ".psd" ||
		extension == ".tga" ||
		extension == ".bmp"
		)
	{
		video::ITexture * texture = Device->getVideoDriver()->getTexture( filename.c_str() );
		if ( texture && LastLoadedModel )
		{
			// always reload texture TODO test si on ne peut pas le remettre
//  			Device->getVideoDriver()->removeTexture ( texture );
//  			texture = Device->getVideoDriver()->getTexture( filename.c_str() );

			LastLoadedModel->setMaterialTexture (0, texture);
		}
		return texture;
	}

	// if a archive is loaded add it to the FileSystems..
	if (extension == ".d3")
	{
		Device->getFileSystem()->addZipFileArchive(filename.c_str ());
		return 0;
	}

	// load a model into the engine
	LastLoadedModel = 0;

	scene::IAnimatedMesh* m = Smgr->getMesh(filename.c_str());
	if (!m)
		return 0;

	// set default material properties
	LastLoadedModel = Smgr->addAnimatedMeshSceneNode(m);
 	LastLoadedModel->setMaterialFlag(video::EMF_LIGHTING, false);
	LastLoadedModel->setAnimationEndCallback(AnimationEndCallBack);
	// TODO Add shadows if needed
/*	LastLoadedModel->addShadowVolumeSceneNode();
	Smgr->setShadowColor(video::SColor(150,0,0,0));*/
	// Add model to Animated models list
	AnimatedModels.push_back(LastLoadedModel);
	return LastLoadedModel;
}

void CEngine::hitboxesCallback(void *data, dGeomID o1, dGeomID o2)
{
	if (dGeomIsSpace (o1) || dGeomIsSpace (o2))
	{
		// colliding a space with something
		dSpaceCollide2(o1, o2, data, &hitboxesCallback);
	}
	else
	{
		// colliding two non-space geoms, so generate contact
		// points between o1 and o2
		dContactGeom contact;

		int n = dCollide(o1, o2, 1, &contact, sizeof(dContactGeom));
		// add these contact points to the simulation ...
		
		if (n > 0)
		{
			ISceneNode* node1 = (ISceneNode*) dGeomGetData(o1);
			ISceneNode* node2 = (ISceneNode*) dGeomGetData(o2);
			core::stringc code("H ");
			if (strcmp(node1->getName(), node2->getName()) <= 0)
				code = code + node1->getName() + " " + node2->getName();
			else
				code = code + node2->getName() + " " + node1->getName();
				
			// ### Call hitbox collision callback
		}
	}
}

void CEngine::run()
{
	while(1)
	{
		// Game Events Begin-----------------------------------------------------------------------------------
		// Run animators, event receivers and other things. Go out of the loop if needed.
		if (!Device->run() || !Driver)
			break;

		// Manage loop time, related to FPS and integrator step.
		if (Timer->getRealTime() < FrameNextTime)
		{
			// CPU relax
			Device->sleep(2, false);
			continue;
		}
		FrameNextTime += FrameDeltaTimeMs;

		// Game Events End ------------------------------------------------------------------------------------

		// Game logic Begin -----------------------------------------------------------------------------------
		// NPC IA, other player actions, timers
		step(Timer->getTime());
		// Game logic End -------------------------------------------------------------------------------------

		// Drawing Scene Begin --------------------------------------------------------------------------------
		Driver->beginScene(true, true, Background);
		draw();
		Driver->endScene();
		// Drawing Scene End ----------------------------------------------------------------------------------
	}
	
	Device->drop();
	Device = 0;
}
