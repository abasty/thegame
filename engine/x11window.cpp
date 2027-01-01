//
// Accès X11 à la fenêtre du jeu. Séparé de CEngine.cpp car Xlib.h définit des
// macros (None, Bool, KeyPress...) qui polluent le reste du code.
//

#include "x11window.h"

#ifdef __linux__

#include <string.h>
#include <X11/Xlib.h>

bool x11SetFullscreen(irr::video::IVideoDriver *driver, bool fullscreen)
{
    if (driver->getDriverType() != irr::video::EDT_OPENGL)
        return false;

    const irr::video::SExposedVideoData &data = driver->getExposedVideoData();
    Display *display = (Display *)data.OpenGLLinux.X11Display;
    const Window window = (Window)data.OpenGLLinux.X11Window;
    if (!display || !window)
        return false;

    // Message _NET_WM_STATE (EWMH) envoyé à la fenêtre racine.
    XEvent e;
    memset(&e, 0, sizeof(e));
    e.xclient.type = ClientMessage;
    e.xclient.window = window;
    e.xclient.message_type = XInternAtom(display, "_NET_WM_STATE", False);
    e.xclient.format = 32;
    e.xclient.data.l[0] = fullscreen ? 1 : 0; // _NET_WM_STATE_ADD / REMOVE
    e.xclient.data.l[1] = (long)XInternAtom(display, "_NET_WM_STATE_FULLSCREEN", False);
    e.xclient.data.l[3] = 1; // demande d'une application normale
    const Status sent = XSendEvent(display, DefaultRootWindow(display), False,
                                   SubstructureNotifyMask | SubstructureRedirectMask, &e);
    XFlush(display);
    return sent != 0;
}

#else

bool x11SetFullscreen(irr::video::IVideoDriver *, bool) { return false; }

#endif
