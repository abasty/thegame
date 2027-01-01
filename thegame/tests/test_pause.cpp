//
// Tests des commandes du vaisseau pendant la pause : une touche relâchée (ou
// enfoncée) pendant la pause doit être prise en compte à la reprise, sans
// que le tir ni les clics du menu de pause soient affectés.
//

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "CEngine.h"
#include "CGame.h"
#include "CBarrelLevel.h"
#include "CSpacecraft.h"
#include "tests.h"

static int failures = 0;
#define CHECK(cond, ...)                \
    do                                  \
    {                                   \
        if (!(cond))                    \
        {                               \
            printf("ECHEC: ");          \
            printf(__VA_ARGS__);        \
            printf("\n");               \
            failures++;                 \
        }                               \
    } while (0)

static CBarrelLevel *level = 0;
static CSpacecraft *ship = 0;

static void steps(int n)
{
    for (int i = 0; i < n; i++)
    {
        ship->mousePosition = position2d<f32>(0.5f, 0.5f);
        Engine->stepSimulation();
    }
}

static void togglePause(bool paused)
{
    sendKey(KEY_KEY_P, true);
    sendKey(KEY_KEY_P, false);
    CHECK(Engine->timer->isStopped() == paused, "pause : la touche P n'a pas changé l'état de pause");
}

static f32 rollSpeed() { return fabsf(ship->getAngularVelocity().Z); }

static f32 speed()
{
    const dReal *v = dBodyGetLinearVel(ship->bodyID);
    return vector3df((f32)v[0], (f32)v[1], (f32)v[2]).getLength();
}

static int countLasers()
{
    int n = 0;
    const list<CEntity *> &ents = level->getEntities();
    for (list<CEntity *>::ConstIterator it = ents.begin(); it != ents.end(); ++it)
        if ((*it)->getType() == CGame::EET_LASER)
            n++;
    return n;
}

static bool sendLeftButton(bool pressed)
{
    SEvent e;
    memset(&e, 0, sizeof(e));
    e.EventType = EET_MOUSE_INPUT_EVENT;
    e.MouseInput.Event = pressed ? EMIE_LMOUSE_PRESSED_DOWN : EMIE_LMOUSE_LEFT_UP;
    return Engine->dispatchEvent(e);
}

// Touche de roulis relâchée pendant la pause : la rotation s'arrête.
static void testRollReleased(EKEY_CODE key, const char *name)
{
    sendKey(key, true);
    steps(30);
    CHECK(rollSpeed() > 1.0f, "pause : %s ne fait pas rouler le vaisseau", name);
    togglePause(true);
    sendKey(key, false);
    togglePause(false);
    steps(125); // 2 s
    CHECK(rollSpeed() < 0.01f, "pause : %s relâchée en pause, roulis %.3f degrés/s", name, rollSpeed());
}

// Touche de roulis enfoncée pendant la pause et gardée : elle agit ensuite.
static void testRollPressed()
{
    togglePause(true);
    sendKey(KEY_KEY_A, true);
    togglePause(false);
    steps(30);
    CHECK(rollSpeed() > 1.0f, "pause : A enfoncée en pause est sans effet à la reprise");
    sendKey(KEY_KEY_A, false);
    steps(125);
    CHECK(rollSpeed() < 0.01f, "pause : A relâchée après la reprise, roulis %.3f degrés/s", rollSpeed());
}

// Touche des gaz relâchée pendant la pause : la vitesse ne change plus.
static void testThrottleReleased(EKEY_CODE key, const char *name)
{
    const f32 before = speed();
    sendKey(key, true);
    steps(10);
    CHECK(fabsf(speed() - before) > 0.1f, "pause : %s ne change pas la vitesse", name);
    togglePause(true);
    sendKey(key, false);
    togglePause(false);
    const f32 resumed = speed();
    steps(30);
    CHECK(fabsf(speed() - resumed) < 0.01f, "pause : %s relâchée en pause, vitesse %.3f -> %.3f", name, resumed, speed());
}

// Clic en pause : laissé à l'interface (menu de pause), et aucun tir.
static void testClick()
{
    CHECK(countLasers() == 0, "pause : des lasers existent avant le test du clic");
    togglePause(true);
    CHECK(!sendLeftButton(true), "pause : le clic n'est pas transmis au menu");
    togglePause(false);
    steps(20);
    CHECK(countLasers() == 0, "pause : un clic en pause a déclenché un tir");
    sendLeftButton(false);

    sendLeftButton(true);
    steps(20);
    CHECK(countLasers() > 0, "pause : le tir ne fonctionne plus après la reprise");
    sendLeftButton(false);
}

int testPause()
{
    failures = 0;
    Engine->timer->setSpeed(1.0f);
    level = new CBarrelLevel();
    Engine->enterLevel(level);
    Engine->stepSimulation(); // ajoute les entités
    ship = findSpacecraft(level);
    if (!ship)
    {
        CHECK(false, "vaisseau introuvable");
        return failures;
    }

    testRollReleased(KEY_KEY_A, "A");
    testRollReleased(KEY_KEY_E, "E");
    testRollPressed();
    testThrottleReleased(KEY_KEY_Z, "Z");
    testThrottleReleased(KEY_KEY_S, "S");
    testClick();

    Engine->exitLevel();
    printf(failures ? "commandes en pause : %d échec(s)\n" : "commandes en pause : OK\n", failures);
    return failures;
}
