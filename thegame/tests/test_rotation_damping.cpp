//
// Tests de l'amortissement de rotation de CSpacecraft (toujours actif) :
// la vitesse angulaire tend vers la commande et revient à zéro sans commande.
//
// La commande est la position de la souris (ship->mousePosition), avec une
// zone morte circulaire autour du centre. Les positions et les valeurs
// attendues sont déduites des réglages de scripts/CSpacecraft.lua.
//

#include <math.h>
#include <stdio.h>

#include "CEngine.h"
#include "CGame.h"
#include "CBarrelLevel.h"
#include "CSpacecraft.h"
#include "CLuaContext.h"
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

// Réglages lus par loadConfig()
static f32 maxSpeed = 0;
static f32 deadZone = 0;

static const position2d<f32> CENTER(0.5f, 0.5f);
static const position2d<f32> YAW_FULL(1.0f, 0.5f); // commande de lacet 1
static position2d<f32> yawHalf;                    // commande de lacet 0,5
static position2d<f32> nearCenter;                 // dans la zone morte

// Mêmes défauts et même bornage que le constructeur de CSpacecraft.
static void loadConfig()
{
    CLuaContext config("scripts/CSpacecraft");
    maxSpeed = config.getAsFloat("spacecraft.rotationMaxSpeed", 120.0f);
    deadZone = core::clamp(config.getAsFloat("spacecraft.mouseDeadZone", 0.1f), 0.0f, 0.9f);

    // Un écart d au centre (0..1) correspond à un décalage de d / 2.
    yawHalf = position2d<f32>(0.5f + 0.25f * (1.0f + deadZone), 0.5f);
    // Écart de 0,7 * deadZone, en diagonale.
    nearCenter = position2d<f32>(0.5f + 0.25f * deadZone, 0.5f - 0.25f * deadZone);
}

static CBarrelLevel *level = 0;
static CSpacecraft *ship = 0;

// Direction du vaisseau : la vitesse linéaire suit _shipNodeXY.
static vector3d<f64> heading()
{
    const dReal *v = dBodyGetLinearVel(ship->bodyID);
    return vector3d<f64>(v[0], v[1], v[2]);
}

// Angle (degrés) entre deux directions. atan2 et non acos, qui est imprécis
// pour les très petits angles.
static f64 angleBetween(const vector3d<f64> &a, const vector3d<f64> &b)
{
    return atan2(a.crossProduct(b).getLength(), a.dotProduct(b)) * RADTODEG64;
}

static void steps(int n, const position2d<f32> &mouse)
{
    for (int i = 0; i < n; i++)
    {
        ship->mousePosition = mouse;
        Engine->stepSimulation();
    }
}

// Angle (degrés) dont le cap tourne en TURN_STEPS pas, souris à `mouse`.
static const int TURN_STEPS = 100;
static f64 turn(const position2d<f32> &mouse)
{
    const vector3d<f64> h0 = heading();
    steps(TURN_STEPS, mouse);
    return angleBetween(h0, heading());
}

static bool startLevel()
{
    loadConfig();
    Engine->timer->setSpeed(1.0f);
    level = new CBarrelLevel();
    Engine->enterLevel(level);
    Engine->stepSimulation(); // ajoute les entités
    ship = findSpacecraft(level);
    return ship != 0;
}

// La vitesse atteint la commande, puis revient à zéro sans commande.
static void testDamping()
{
    const f32 expected = 0.5f * maxSpeed;
    steps(60, yawHalf); // ~1 s
    const f32 w = ship->getAngularVelocity().Y;
    CHECK(fabsf(w - expected) < 0.01f * maxSpeed,
          "amorti : lacet %.3f degrés/s après 1 s de commande, attendu ~%.1f", w, expected);

    steps(125, CENTER); // 2 s sans commande
    const f32 rest = ship->getAngularVelocity().getLength();
    CHECK(rest < 0.01f, "amorti : vitesse angulaire %.5f degrés/s 2 s après la commande", rest);

    const f64 angle = turn(CENTER);
    CHECK(angle < 0.001, "amorti : le cap tourne encore de %.5f degrés en %d pas", angle, TURN_STEPS);
    printf("amorti : lacet commandé %.3f degrés/s, au repos %.6f degrés/s, cap %.6f degrés en %d pas\n", w, rest, angle, TURN_STEPS);
}

// Souris près du centre (dans la zone morte) pendant 10 s : la rotation
// reste à zéro.
static void testDeadZone()
{
    steps(625, nearCenter);
    const f32 rest = ship->getAngularVelocity().getLength();
    CHECK(rest < 0.01f, "zone morte : vitesse angulaire %.4f degrés/s après 10 s près du centre", rest);

    const f64 angle = turn(nearCenter);
    CHECK(angle < 0.001, "zone morte : le cap tourne de %.5f degrés en %d pas", angle, TURN_STEPS);
    printf("zone morte : vitesse angulaire %.6f degrés/s après 10 s près du centre\n", rest);
}

// Pleine commande maintenue : la vitesse tend vers la vitesse max sans la
// dépasser.
static void testFullCommand()
{
    f32 peak = 0;
    for (int i = 0; i < 125; i++) // 2 s
    {
        steps(1, YAW_FULL);
        peak = core::max_(peak, fabsf(ship->getAngularVelocity().Y));
    }
    const f32 w = ship->getAngularVelocity().Y;
    CHECK(fabsf(w - maxSpeed) < 1e-4f * maxSpeed, "pleine commande : lacet %.3f degrés/s, attendu %.1f", w, maxSpeed);
    CHECK(peak <= maxSpeed * (1.0f + 1e-5f), "pleine commande : pic %.3f > %.1f degrés/s", peak, maxSpeed);
    printf("pleine commande : lacet %.3f degrés/s\n", w);
}

int testRotationDamping()
{
    failures = 0;
    if (!startLevel())
    {
        CHECK(false, "vaisseau introuvable");
        return failures;
    }
    const u32 hp = ship->healthPoints;

    testDamping();
    testDeadZone();
    testFullCommand();

    // Un choc avec un météore ajoute une perturbation au cap : le test des
    // caps ne serait plus valable.
    CHECK(ship->healthPoints == hp, "le vaisseau a été percuté pendant le test (PV %u -> %u)", hp, ship->healthPoints);

    Engine->exitLevel();
    printf(failures ? "amortissement de rotation : %d échec(s)\n" : "amortissement de rotation : OK\n", failures);
    return failures;
}
