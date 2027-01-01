//
// Point d'entrée du jeu. Séparé de CGame pour que les tests puissent lier
// tous les objets du jeu sauf celui-ci.
//

#include "CEngine.h"
#include "CGame.h"

int main(int argc, char **argv)
{
    Engine = Game = new CGame(argc, argv);
    Game->run(CGame::ES_INTRO);
    delete Game;

    return EXIT_SUCCESS;
}
