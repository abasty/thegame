//
// Test de déterminisme : CBarrelLevel + CSpacecraft sont simulés sans fenêtre
// (mode --headless) pendant nbSteps pas avec un script d'entrées fixe.
// Trois exécutions :
//   A : référence, horloge régulière ;
//   B : entrées différentes, l'état final doit différer de A (sinon le test
//       ne prouverait rien) ;
//   C : mêmes entrées que A, horloge irrégulière, l'état final doit être
//       exactement celui de A (déterminisme et indépendance de l'horloge).
// Les pas passent par Engine->stepSimulation(), comme dans la boucle du jeu.
// L'horloge virtuelle d'Irrlicht est pilotée par setTime()/setSpeed() (rien
// ne la fait avancer en headless).
//
// Lancement (depuis thegame/) : `make test` (complet) ou `make test-short`.
// Le binaire accepte en argument le nombre de pas par exécution.
//

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "CEngine.h"
#include "CGame.h"
#include "CBarrelLevel.h"
#include "CSpacecraft.h"
#include "tests.h"

// Durée de la version complète ; les scripts d'entrées et d'horloge sont écrits
// pour cette durée, puis comprimés en proportion si elle est réduite.
static const int NB_STEPS = 10000;
static const int MIN_STEPS = 1000;
static int nbSteps = NB_STEPS;

// Pas réel correspondant au pas `step` de la version complète.
static int at(int step) { return (int)((s64)step * nbSteps / NB_STEPS); }

// Hash FNV-1a 64 bits sur les octets bruts.
struct SHash
{
    u64 h;
    SHash() : h(1469598103934665603ULL) {}
    void add(const void *data, size_t n)
    {
        const unsigned char *p = (const unsigned char *)data;
        for (size_t i = 0; i < n; i++)
            h = (h ^ p[i]) * 1099511628211ULL;
    }
    template <class T> void add(const T &v) { add(&v, sizeof(v)); }
};

struct SResult
{
    u64 hash;
    u32 entityCount;
    u32 score;
    f32 distance; // distance parcourue par le vaisseau
};

void sendKey(EKEY_CODE key, bool pressed)
{
    SEvent e;
    memset(&e, 0, sizeof(e));
    e.EventType = EET_KEY_INPUT_EVENT;
    e.KeyInput.Key = key;
    e.KeyInput.PressedDown = pressed;
    Engine->dispatchEvent(e);
}

CSpacecraft *findSpacecraft(CLevel *level)
{
    const list<CEntity *> &ents = level->getEntities();
    for (list<CEntity *>::ConstIterator it = ents.begin(); it != ents.end(); ++it)
        if ((*it)->getType() == CGame::EET_SPACECRAFT)
            return static_cast<CSpacecraft *>(*it);
    return 0;
}

// Script d'entrées : dépend uniquement du numéro de pas (et de variant).
static void applyInputs(int step, int variant, CSpacecraft *ship)
{
    // Pas 1 et non 0 : le vaisseau n'est ajouté au niveau qu'à la fin du pas 0.
    if (step == 1) sendKey(KEY_KEY_Z, true);                  // gaz
    if (step == at(1500)) sendKey(KEY_SPACE, true);           // tir
    if (step == at(3000)) sendKey(KEY_SPACE, false);
    if (step == at(2000)) sendKey(KEY_KEY_A, true);           // roulis
    if (step == at(2600)) sendKey(KEY_KEY_A, false);
    if (step == at(4000)) sendKey(KEY_RBUTTON, true);         // verrouillage cible
    if (step == at(5000)) sendKey(KEY_SPACE, true);
    if (step == at(7000)) sendKey(KEY_SPACE, false);
    if (step == at(8000)) sendKey(KEY_KEY_Z, false);
    if (step == at(8500)) sendKey(KEY_KEY_S, true);
    if (step == at(9500)) sendKey(KEY_KEY_S, false);

    // Souris simulée (valeurs relatives 0..1)
    const f32 k = variant == 0 ? 0.013f : 0.017f;
    ship->mousePosition = position2d<f32>(0.5f + 0.3f * sinf(step * k),
                                          0.5f + 0.2f * cosf(step * 0.007f));
}

// Avance l'horloge virtuelle avant le pas `step`.
// CLOCK_REGULAR : dt_ms par pas, vitesse 1.
// CLOCK_IRREGULAR : 0 ou 2*dt_ms en alternance, un saut de 500 ms (image très
// en retard) et une vitesse de 2 pendant un dixième du test.
enum EClock
{
    CLOCK_REGULAR,
    CLOCK_IRREGULAR
};

static void advanceClock(int step, EClock clock, u32 &now)
{
    const u32 dt = Engine->dt_ms;
    if (clock == CLOCK_REGULAR)
        now += dt;
    else
    {
        now += (step % 2) ? 2 * dt : 0;
        if (step == at(3000))
            now += 500;
    }
    Engine->timer->setTime(now);
    if (clock == CLOCK_IRREGULAR && step == at(6000))
        Engine->timer->setSpeed(2.0f);
    if (step == at(7000))
        Engine->timer->setSpeed(1.0f);
}

static SResult runOnce(int variant, EClock clock)
{
    dRandSetSeed(0);
    Game->Score = 0;
    u32 now = 0;
    Engine->timer->setSpeed(1.0f);
    Engine->timer->setTime(now);

    CBarrelLevel *level = new CBarrelLevel();
    Engine->enterLevel(level);

    // Les entités ne sont ajoutées qu'au 1er pas (markForAddEntity) :
    // le vaisseau est donc recherché dans la boucle.
    CSpacecraft *ship = 0;
    vector3df start;
    for (int i = 0; i < nbSteps; i++)
    {
        if (!ship)
        {
            ship = findSpacecraft(level);
            if (ship)
                start = ship->node->getPosition();
        }
        if (ship)
            applyInputs(i, variant, ship);
        advanceClock(i, clock, now);
        Engine->stepSimulation();
    }

    SResult r;
    SHash h;
    r.entityCount = level->getEntities().size();
    r.score = Game->Score;
    r.distance = ship ? (ship->node->getPosition() - start).getLength() : 0;
    h.add(r.entityCount);
    h.add(r.score);
    if (ship)
    {
        h.add(ship->healthPoints);
        h.add(ship->getAngularVelocity());
    }
    const list<CEntity *> &ents = level->getEntities();
    for (list<CEntity *>::ConstIterator it = ents.begin(); it != ents.end(); ++it)
    {
        CEntity *e = *it;
        h.add(e->getType());
        if (!e->bodyID)
            continue;
        h.add(dBodyGetPosition(e->bodyID), 3 * sizeof(dReal));
        h.add(dBodyGetQuaternion(e->bodyID), 4 * sizeof(dReal));
        h.add(dBodyGetLinearVel(e->bodyID), 3 * sizeof(dReal));
        h.add(dBodyGetAngularVel(e->bodyID), 3 * sizeof(dReal));
    }
    r.hash = h.h;

    Engine->exitLevel();
    Engine->timer->setSpeed(1.0f);
    return r;
}

static int failures = 0;
#define CHECK(cond, msg)                                       \
    do                                                         \
    {                                                          \
        if (!(cond))                                           \
        {                                                      \
            printf("ECHEC: %s\n", msg);                        \
            failures++;                                        \
        }                                                      \
    } while (0)

int main(int argc, char **argv)
{
    if (argc > 1)
    {
        nbSteps = atoi(argv[1]);
        if (nbSteps < MIN_STEPS || nbSteps > NB_STEPS)
        {
            printf("ECHEC: nombre de pas invalide (%d à %d)\n", MIN_STEPS, NB_STEPS);
            return 1;
        }
    }

    // Moteur sans fenêtre ni son, quels que soient les arguments.
    char arg0[] = "test_determinism";
    char arg1[] = "--headless";
    char *args[] = {arg0, arg1, 0};
    Engine = Game = new CGame(2, args);
    if (!Engine->device)
    {
        printf("ECHEC: impossible de créer le device headless\n");
        return 1;
    }

    SResult a = runOnce(0, CLOCK_REGULAR);
    printf("run A : hash=%016llx entites=%u score=%u distance=%.1f\n", (unsigned long long)a.hash, a.entityCount, a.score, a.distance);
    SResult b = runOnce(1, CLOCK_REGULAR);
    printf("run B : hash=%016llx entites=%u score=%u distance=%.1f (entrées différentes)\n", (unsigned long long)b.hash, b.entityCount, b.score, b.distance);

    SResult c = runOnce(0, CLOCK_IRREGULAR);
    printf("run C : hash=%016llx entites=%u score=%u distance=%.1f (horloge irrégulière)\n", (unsigned long long)c.hash, c.entityCount, c.score, c.distance);

    CHECK(a.distance > 100.0f, "la simulation n'a pas fait avancer le vaisseau");
    CHECK(a.entityCount > 5, "aucune entité générée par la navette");
    CHECK(a.hash == c.hash, "mêmes entrées, états différents : simulation non déterministe ou dépendante de l'horloge");
    CHECK(a.hash != b.hash, "des entrées différentes ont donné le même état (test non discriminant)");

    failures += testRotationDamping();
    failures += testPause();

    delete Game;
    printf(failures ? "KO (%d echec(s))\n" : "OK\n", failures);
    return failures ? 1 : 0;
}
