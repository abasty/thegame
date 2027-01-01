//
// Accès X11 à la fenêtre du jeu, pour ce qu'Irrlicht ne sait pas faire.
//

#ifndef X11WINDOW_H_
#define X11WINDOW_H_

#include "irrlicht.h"

// Demande au gestionnaire de fenêtres de passer la fenêtre en plein écran ou
// de la rétablir. Renvoie false si la demande est impossible (le rendu
// logiciel et le mode headless n'exposent pas de fenêtre X11).
bool x11SetFullscreen(irr::video::IVideoDriver *driver, bool fullscreen);

#endif /* X11WINDOW_H_ */
