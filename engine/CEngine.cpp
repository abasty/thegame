//
// C++ Implementation: CEngine
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include <getopt.h>
#include <pthread.h>

#include "irrlicht.h"
#include "ode/ode.h"

#include "CEngine.h"
#include "CEntity.h"
#include "CAutomata.h"

using namespace irr;
using namespace irr::scene;
using namespace d3;

CEngine *Engine = NULL;

class CCoreEventReceiver : public IEventReceiver
{
public:
    CCoreEventReceiver() {}

    virtual bool OnEvent(const SEvent &event)
    {
        return Engine->dispatchEvent(event);
    };
};

// classes to access irrlicht file system from irrklang
class CIrrlichtFileReader : public IFileReader
{
    io::IReadFile* File;

public:
    CIrrlichtFileReader(io::IReadFile* aFile)
    {
        File = aFile;
    }

    virtual ~CIrrlichtFileReader()
    {
        File->drop();
    };

    virtual ik_s32 read(void* buffer, ik_u32 sizeToRead)
    {
        return File->read(buffer, sizeToRead);
    }

    virtual bool seek(ik_s32 finalPos, bool relativeMovement = false)
    {
        return File->seek(finalPos, relativeMovement);
    }

    virtual ik_s32 getSize()
    {
        return File->getSize();
    }

    virtual ik_s32 getPos()
    {
        return File->getPos();
    }

    virtual const ik_c8* getFileName()
    {
        return File->getFileName().c_str();
    }
};

class CIrrlichtFileFactory : public IFileFactory
{
    io::IFileSystem* FileSystem;
public:
    CIrrlichtFileFactory(io::IFileSystem* aFileSystem)
    {
        FileSystem = aFileSystem;
    }

    virtual IFileReader* createFileReader(const ik_c8* filename)
    {
        return new CIrrlichtFileReader(FileSystem->createAndOpenFile(filename));
    }
};

CEngine::CEngine(int argc, char *argv[])
{
    video::E_DRIVER_TYPE driverType = video::EDT_OPENGL;
    f32 Scale = 1.0;
    bool fullscreen = false;
    core::stringc baseDirectory;

    const struct option long_options[] =
        {
            {"geometry", 1, 0, 'g'},
            {"scale", 1, 0, 's'},
            {"soft-rendering", 0, 0, 'b'},
            {0, 0, 0, 0}};

    int c;
    int option_index;

    Engine = this;
    driver = 0;
    device = 0;
    scene = 0;
    gui = 0;
    LastLoadedModel = 0;
    ArgC = argc;
    ArgV = argv;
    AnimationEndCallBack = NULL; //new CLuaAnimationEndCallBack();
    u32 fps = 60;
    dt_ms = 1000 / fps;					 // Time between two frames in ms (i.e. 1000ms / 25fps = 400ms)
    dt_s = (dReal)dt_ms / (dReal)1000.0; // Time between two frames in seconds (i.e. dt_ms / 1000)
    Level = 0;

    Width = 1600;
    Height = 900;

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
            char *end;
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
        case 'b':
            driverType = video::EDT_BURNINGSVIDEO;
            break;
        case 'f':
            fullscreen = true;
        default:
            break;
        }
    }

    // TODO Enable Shadows
    /*	device = createDevice(driverType, core::dimension2d<u32>(Width, Height),
        16, fullscreen, false, false, new CCoreEventReceiver());*/

    SIrrlichtCreationParameters params;
    params.DriverType = driverType;
    params.WindowSize = core::dimension2d<u32>(Width, Height);
    params.Bits = 16;
    params.Fullscreen = fullscreen;
    params.EventReceiver = new CCoreEventReceiver();
    params.AntiAlias = 8;
    device = createDeviceEx(params);

    if (device == 0)
        return; // could not create selected driver.

    // Open Sound and link to irrlicht file system
    sound = createIrrKlangDevice();
    if (sound == 0)
        return;
    CIrrlichtFileFactory* fileFactory = new CIrrlichtFileFactory(device->getFileSystem());
    sound->addFileFactory(fileFactory);
    fileFactory->drop();

    // Open ODE physics engine
    dInitODE2(0);

    driver = device->getVideoDriver();
    scene = device->getSceneManager();
    Collisions = scene->getSceneCollisionManager();
    gui = device->getGUIEnvironment();
    FileSystem = device->getFileSystem();
    Timer = device->getTimer();
    scene->getParameters()->setAttribute(COLLADA_CREATE_SCENE_INSTANCES, true);
    driver->setTextureCreationFlag(video::ETCF_ALWAYS_32_BIT, true);
    Font = gui->getBuiltInFont();

    if (optind < ArgC)
    {
        while (optind < ArgC)
        {
            core::stringc filename(ArgV[optind++]);
            core::stringc extension;
            core::getFileNameExtension(extension, filename);
            extension.make_lower();

            printf("Loading %s\n", filename.c_str());
            loadMediaFile(filename.c_str());
            if (LastLoadedModel && Scale != 1.0)
            {
                LastLoadedModel->setScale(core::vector3df(Scale, Scale, Scale));
            }
            if (LastLoadedModel)
            {
                ICameraSceneNode *camera = scene->addCameraSceneNodeMaya();
                camera->setTarget(core::vector3df(0.0, 0.0, 0.0));
                camera->drop();
            }
        }
    }

    // Add local folders for dev phase
    FileSystem->addFileArchive(".", true, true, irr::io::EFAT_FOLDER);
    FileSystem->addFileArchive("media", true, true, irr::io::EFAT_FOLDER);

    // Add media zip files for prod phase
    baseDirectory = FileSystem->getAbsolutePath(FileSystem->getFileDir(ArgV[0]));
    bool mediaLoaded = FileSystem->addFileArchive("main.d3", true, true, irr::io::EFAT_ZIP);
    if (!mediaLoaded)
        mediaLoaded = FileSystem->addFileArchive((baseDirectory + "/main.d3").c_str(), true, true, irr::io::EFAT_ZIP);
    if (!mediaLoaded)
        device->getLogger()->log("No media file archive found.", ELL_WARNING);

    //	FileSystem->changeWorkingDirectoryTo(baseDirectory.c_str());

    // NOTE: we can change "time speed" for replay action
    //Timer->setSpeed(0.5);

    FrameNextTime = Timer->getRealTime();

    //	init(Timer->getTime());
}

CEngine::~CEngine()
{
    device->closeDevice();
    device->drop();
    sound->drop();
    fputs("\n", stdout);
    fflush(stdout);
}

// Called by the renderer after device->run() and before drawing. At this time all visible irrlicht objects
// have been updated. We then update irrlicht physic objects and related ODE objetcs.
void CEngine::updateBones(void)
{
    core::list<IAnimatedMeshSceneNode *>::Iterator iter;

    for (iter = Level->AnimatedModels.begin(); iter != Level->AnimatedModels.end(); iter++)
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

void *CEngine::loadMediaFile(const c8 *fn)
{
    // modify the name if it a .pk3 file

    core::stringc filename(fn);

    core::stringc extension;
    core::getFileNameExtension(extension, filename);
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
        extension == ".bmp")
    {
        video::ITexture *texture = device->getVideoDriver()->getTexture(filename.c_str());
        if (texture && LastLoadedModel)
        {
            // always reload texture TODO test si on ne peut pas le remettre
            //  			device->getVideoDriver()->removeTexture ( texture );
            //  			texture = device->getVideoDriver()->getTexture( filename.c_str() );

            LastLoadedModel->setMaterialTexture(0, texture);
        }
        return texture;
    }

    // if a archive is loaded add it to the FileSystems..
    if (extension == ".d3")
    {
        device->getFileSystem()->addFileArchive(filename.c_str(), true, true, irr::io::EFAT_ZIP);
        return 0;
    }

    // load a model into the engine
    LastLoadedModel = 0;

    scene::IAnimatedMesh *m = scene->getMesh(filename.c_str());
    if (!m)
        return 0;

    // set default material properties
    LastLoadedModel = scene->addAnimatedMeshSceneNode(m);
    LastLoadedModel->setMaterialFlag(video::EMF_LIGHTING, false);
    LastLoadedModel->setAnimationEndCallback(AnimationEndCallBack);
    // TODO Add shadows if needed
    /*	LastLoadedModel->addShadowVolumeSceneNode();
    scene->setShadowColor(video::SColor(150,0,0,0));*/
    // Add model to Animated models list
    Level->AnimatedModels.push_back(LastLoadedModel);
    return LastLoadedModel;
}

void CEngine::registerForEvents(IEventHandler *eventHandler)
{
    eventHandlerList.push_back(eventHandler);
}

void CEngine::unRegisterForEvents(IEventHandler *eventHandler)
{
    for (list<IEventHandler *>::Iterator i = eventHandlerList.begin(); i != eventHandlerList.end(); i++)
    {
        if (*i == eventHandler)
        {
            eventHandlerList.erase(i);
            break;
        }
    }
}

bool CEngine::dispatchEvent(const SEvent &event)
{
    bool handled = false;
    for (list<IEventHandler *>::Iterator i = Engine->eventHandlerList.begin(); i != Engine->eventHandlerList.end(); i++)
        if ((handled = (*i)->handleEvent(event)))
            break;
    return handled;
}

void d3::CEngine::runLevel(CLevel *level)
{
    // this->Level is set to level in CLevel constructor
}

void d3::CEngine::exitCurrentLevel()
{
    if (Level)
        delete Level;
    // this->Level is set to 0 in CLevel destructor
}

void CEngine::hitboxesCallback(void *data, dGeomID o1, dGeomID o2)
{
    if (dGeomIsSpace(o1) || dGeomIsSpace(o2))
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
            ISceneNode *node1 = (ISceneNode *)dGeomGetData(o1);
            ISceneNode *node2 = (ISceneNode *)dGeomGetData(o2);
            core::stringc code("H ");
            if (strcmp(node1->getName(), node2->getName()) <= 0)
                code = code + node1->getName() + " " + node2->getName();
            else
                code = code + node2->getName() + " " + node1->getName();

            // ### Call hitbox collision callback
        }
    }
}

CEntity *CEngine::getEntityFromRay(const line3d<f32> &ray, const s32 id)
{
    CEntity *e = 0;
    ISceneNode *collidedNode = Collisions->getSceneNodeFromRayBB(ray, id);
    if (collidedNode && collidedNode->getID() != -1 && (collidedNode->getID() & id) != 0)
        e = Level->getEntityFromNode(collidedNode);
    if (e)
    {
        // device->getLogger()->log("*** Collision");
    }
    return e;
}

void CEngine::say2D(const c8 *voice, const c8 *textID)
{
    c8 fileName[1024];
    snprintf(fileName, 1024, "media/voices/%s-%s.wav", voice, textID);
    if (Engine->FileSystem->existFile(fileName))
        Engine->sound->play2D(fileName);
    else
        Engine->device->getLogger()->log("Sound missing", fileName, ELL_ERROR);
}

void CEngine::exitLoop(s32 status)
{
    isRunning = false;
    exitStatus = status;
}

s32 CEngine::runLoop()
{
    isRunning = true;
    while (isRunning)
    {
        // Check device and driver
        if (!device->run() || !driver)
        {
            exitLoop(IAutomata::ET_ERROR);
            break;
        }

        // Adjust frame rate
        if (Timer->getRealTime() < FrameNextTime)
        {
            device->sleep(2, false);
            continue;
        }
        FrameNextTime = Timer->getRealTime() + dt_ms;

        // Step current level
        if (!Timer->isStopped())
            Level->step(Timer->getTime());

        // TODO: here we can jump over frames if needed
        if (!isRunning)
            break;

        // Draw current level
        driver->beginScene(true, true, Level->Background);
        Level->draw();
        driver->endScene();
    }
    return exitStatus;
}
