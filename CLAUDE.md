# The Game

Jeu spatial 3D en C++ (Irrlicht + ODE + irrKlang + Lua 5.2). Linux (Debian).
Documentation de fond : `archi.md`, `gameplay.md`, `README.md` (en français).

## Build et lancement

- Dépendances : `libode-dev libirrlicht-dev liblua5.2-dev lua5.2 libxxf86vm-dev
  libgl1-mesa-dev g++ luac` (+ `espeak` pour les voix).
- Build : `cd thegame && make` (cible `debug` par défaut ; aussi `release`,
  `clean`, `clean-all`). Sortie : `thegame/build/<cible>/thegame`.
- Lancer depuis `thegame/` (chemins `media/` et `scripts/` relatifs) avec
  `build/debug/thegame.sh` (`-b` rendu logiciel, `--fullscreen`). Ne pas lancer
  le binaire `thegame` directement : le script fixe `LD_LIBRARY_PATH` pour
  `libIrrKlang.so` (pas de rpath dans le Makefile).
- Après modification d'un `.lua`, `make` régénère les `.luc` (ignorés par git).
- Tests : `cd thegame && make test-short` (~5 s, 2 000 pas par simulation) par
  défaut ; `make test` (~1 min 20, 10 000 pas) sur demande. Build dans
  `build/test/`, sources dans `thegame/tests/`. Les deux lancent les mêmes tests
  en `--headless` : déterminisme de `CBarrelLevel` (états finaux comparés entre
  exécutions) et amortissement de rotation. Pas de CI.
  `thegame/build/` n'est pas versionné.
- `engine/common.mk` compile tous les `*.cpp` de `engine/` et de
  `thegame/{entities,levels,nodes,main}` : un nouveau dossier source doit être
  ajouté à `SOURCE_DIRS` dans `thegame/Makefile`. `engine/Makefile` est un stub.

## Architecture

- `engine/` : moteur générique (`CEngine` boucle/fenêtre/événements, `CLevel`
  simulation, `CEntity` nœud Irrlicht + corps/géom ODE, `CLink`/`CAnchor`
  références faibles, `CLuaContext`).
- `thegame/` : `main/CGame` (hérite de `CEngine`, contient `main()`, automate
  INTRO → BARREL → STOP), `levels/`, `entities/`, `nodes/`, `scripts/*.lua`.
- `CLevel::step` : beforeStep → collisions ODE → collide() hors ODE → pas ODE →
  nœuds depuis corps → step → suppression/ajout différés des entités.
- Créer/supprimer une entité en cours de pas : `markForAddEntity` /
  `markForRemoval` (jamais de delete direct).
- Entrées : touches → `scripts/controls.lua` (sections global/intro/level/
  spacecraft) → `EET_USER_EVENT` → `Engine->getActionName(event)` dans
  `handleEvent()`. Ne pas tester les keycodes directement.
- `thegame/main/CGame.h` définit `E_ENTITY_TYPE` et les `ENID_*` (puissances de
  2, masques de collision de rayon Irrlicht).

## Pièges

- Globale `Engine` (alias `Game`) utilisée partout : pas d'instanciation isolée
  d'un `CLevel` ou d'une `CEntity`. Le constructeur d'un niveau détruit le
  précédent (`Engine->level`).
- Le mode normal exige une fenêtre X11 + OpenGL (même avec `-b`). `--headless`
  utilise les drivers nuls d'Irrlicht et d'irrKlang : aucun X11 ni audio requis.
  `main()` est dans `main/main.cpp` pour que les tests lient tout le reste.
- Plein écran : ne pas utiliser `params.Fullscreen` d'Irrlicht (fenêtre
  `override_redirect`, sans clavier sous GNOME/Wayland). Passer par
  `CEngine::toggleFullscreen` (`engine/x11window.cpp`, OpenGL seulement).
- Le temps de simulation est `CLevel::getTime()` : il avance de `dt_ms` à
  chaque `CLevel::step()`, et l'horloge réelle n'est lue que dans
  `CEngine::enterLoop` (cadence) et `stepSimulation` (pause) :
  ne pas lire `Engine->timer` dans les entités, sinon la simulation dépend du
  temps réel.
- Le son (irrKlang) doit être remplacé par SDL : ne pas étendre son usage.
  Les `.wav` sont ignorés par git.
- `irrklang/` est un SDK tiers vendoré : ne pas le modifier.
- Base ancienne (2009-2011) : style Irrlicht (`u32`, `f32`, `core::list`),
  indentation 4 espaces.

## Conventions

- Commentaires et docs en français ; identifiants en anglais.
- Toute nouvelle action de contrôle = règle dans `controls.lua` + branche dans
  le `handleEvent()` concerné.
