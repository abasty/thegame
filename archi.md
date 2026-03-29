# Architecture

## Vue d'ensemble

Le projet est structuré en deux couches principales.

- `engine/` contient le moteur générique : boucle principale, niveaux, entités,
  physique, distribution des événements, infrastructure Lua et abstractions
  utilitaires.
- `thegame/` contient le jeu lui-même : logique de haut niveau, niveaux
  concrets, entités de gameplay, médias et scripts Lua.

Le programme s'appuie sur plusieurs bibliothèques externes.

- Irrlicht pour le rendu 3D, la scène, les caméras, le GUI et une partie des
  collisions par rayon.
- ODE pour la physique rigide et les collisions physiques.
- irrKlang pour le son.
- Lua pour charger de la configuration et, à terme, des comportements scriptés.

Architecture générale :

1. `main()` crée un objet `CGame`.
2. `CGame` hérite de `CEngine` et pilote l'automate de haut niveau.
3. `CGame` choisit un `CLevel` concret à exécuter.
4. Chaque `CLevel` contient une liste d'entités `CEntity`.
5. À chaque frame, le niveau fait tourner la simulation, les collisions, puis le
   rendu.

## Exécution du programme

Le point d'entrée se trouve dans `thegame/main/CGame.cpp`.

- `main()` construit `CGame`.
- `CGame::run()` joue le rôle d'automate principal.
- Cet automate passe d'un état à l'autre : intro, niveau principal, niveau
  simple, arrêt.

Le programme ne s'appuie pas sur un système de scènes implicite : il change
explicitement de niveau via cet automate.

## Boucle moteur

La boucle temps réel est principalement gérée par `engine/CEngine.cpp`.

Responsabilités de `CEngine` :

- création de la fenêtre et du device Irrlicht,
- initialisation du son irrKlang,
- initialisation d'ODE,
- stockage des objets globaux de rendu et de temps,
- gestion de la boucle principale,
- distribution des événements clavier / souris,
- entrée et sortie des niveaux.

La méthode centrale est `CEngine::enterLoop()`.

Elle fait, dans l'ordre :

1. traitement de la vie du device,
2. régulation simple du framerate via `dt_ms`,
3. appel à `level->step(...)`,
4. rendu avec `beginScene()`, `level->draw()`, `endScene()`.

Le moteur garde aussi une liste d'objets `IEventHandler` enregistrés. Tous les
événements clavier et souris passent d'abord par ce registre, ce qui permet au
jeu, au niveau courant et à certaines entités de réagir directement aux entrées.

## Gestion sémantique des entrées (clavier + souris)

Le moteur ne lit plus les contrôles gameplay directement via des keycodes dans
chaque classe. Une couche sémantique a été ajoutée entre Irrlicht et les
handlers du jeu.

Chemin de traitement :

1. Irrlicht envoie un événement brut à `CCoreEventReceiver::OnEvent()`
   (`engine/CEngine.cpp`).
2. `OnEvent()` appelle `CEngine::dispatchEvent(event)`.
3. `dispatchEvent()` transforme l'événement clavier/souris en `EET_USER_EVENT`
   si une règle correspond dans `scripts/controls.lua`.
4. `EET_USER_EVENT` transporte l'index de règle (`UserData1`).
5. Les handlers appellent `Engine->getActionName(event)` pour récupérer
   l'action sémantique (type `stringc`).
6. Le premier `handleEvent()` qui retourne `true` consomme l'événement.

Détails d'implémentation importants :

- `CEngine::_loadKeyBindings()` charge les règles Lua au démarrage.
- Les recherches sont en O(1) via `_keyBindingIndex[KEY_KEY_CODES_COUNT][2]`
  (code touche + état appuyé/relâché).
- Les répétitions automatiques clavier sont filtrées via `_keyPressedState[]`.
- Les boutons souris gauche/droit/milieu sont normalisés comme touches
  (`KEY_LBUTTON`, `KEY_RBUTTON`, `KEY_MBUTTON`) pour partager la même pipeline.
- `getActionName()` retourne une `stringc` vide si l'événement n'est pas un
  `EET_USER_EVENT` valide ou si l'index est hors table.

Répartition actuelle des actions :

- `CGame::handleEvent()` : `game-quit`.
- `CIntroLevel::handleEvent()` :
  `game-pause` (démarrer Barrel) et `speed-down` (démarrer Simple).
- `CBarrelLevel::handleEvent()` : `game-pause`.
- `CSimpleLevel::handleEvent()` : `game-pause`.
- `CSpacecraft::handleEvent()` :
  `speed-up`, `speed-down`, `speed-stop`,
  `weapon-fire`, `weapon-stop`,
  `target-lock`, `cockpit-toggle`.

`engine/CLevel.cpp` ne contient toujours pas de mapping direct : le niveau
abstrait gère la simulation, tandis que les niveaux concrets et entités
interprètent les actions sémantiques selon leur contexte.

## Rôle de CGame

`CGame` est une spécialisation du moteur pour ce projet.

Ses responsabilités sont volontaires limitées :

- définir des types d'entités et identifiants de nœuds,
- maintenir le score et le record,
- capter `Échap` pour quitter,
- choisir quel niveau exécuter.

Autrement dit, `CGame` n'est pas le gameplay détaillé : c'est surtout
l'orchestrateur global du jeu.

## Rôle de CLevel

`engine/CLevel.*` fournit l'abstraction de base pour un niveau.

Un niveau sait :

- contenir une liste d'entités,
- faire avancer la simulation,
- gérer les collisions ODE,
- détecter certaines collisions hors ODE,
- dessiner la scène et le HUD de base,
- ajouter ou supprimer des entités dynamiquement.

La méthode `CLevel::step()` est le cœur de la simulation. Elle suit une séquence
importante :

1. `beforeStep()` sur toutes les entités,
2. collisions ODE,
3. collisions supplémentaires hors ODE,
4. pas de physique ODE,
5. mise à jour des nœuds graphiques depuis la physique,
6. `step()` sur toutes les entités,
7. suppression / ajout différé des entités marquées.

## Rôle de CEntity

`engine/CEntity.*` est la classe de base de presque tous les objets de gameplay.

Une entité dispose :

- d'un nœud Irrlicht `node`,
- éventuellement d'un corps ODE `bodyID`,
- éventuellement d'une géométrie ODE `geomID`,
- d'un cycle de vie en plusieurs callbacks.

Le contrat principal repose sur quatre méthodes :

- `beforeStep(t)` : préparer le comportement avant la physique,
- `collide(t)` : effectuer des tests de collision spécifiques hors ODE,
- `collision(e)` : réagir à une collision,
- `step(t)` : mettre à jour l'état après la physique.

## Niveaux du jeu

### CIntroLevel

`thegame/levels/CIntroLevel.*` est un niveau très simple.

- Il affiche un fond et un menu en 2D.
- Il écoute les touches pour changer d'état dans l'automate du jeu.

### CBarrelLevel

`thegame/levels/CBarrelLevel.*` est le vrai niveau de jeu actuel.

Il initialise :

- le monde ODE,
- le ciel et l'éclairage,
- un vaisseau joueur `CSpacecraft`,
- un shuttle `CShuttle`,
- plusieurs `CSpaceship` supplémentaires,
- une musique de fond,
- un HUD avec viseur, score, record, vitesse, HP et pause.

### CSimpleLevel

`thegame/levels/CSimpleLevel.*` est un niveau de test.

- Il crée un seul `CSpaceship`.
- Il ajoute une caméra FPS.
- Il affiche la position du vaisseau.

## Entités principales du gameplay

### CSpacecraft

`thegame/entities/CSpacecraft.*` est l'entité la plus importante du jeu actuel.
C'est le vaisseau du joueur.

Responsabilités principales :

- lecture des commandes joueur,
- basculage de caméra entre vue cockpit et troisième personne,
- visée et acquisition de cible,
- verrouillage de cible,
- tir au laser,
- mise à jour de la caméra et du cockpit,
- dégâts et perturbations après collision.

Cycle de fonctionnement :

1. `handleEvent()` transforme clavier/souris en intentions.
  (via actions sémantiques issues de `controls.lua`)
2. `getInstructions()` convertit ces intentions en commandes de pilotage.
3. `beforeStep()` applique rotation et poussée avant la physique.
4. `step()` met à jour caméra, visée, cibles et tir après la physique.

### CLaser

`thegame/entities/CLaser.*` représente un projectile laser.

- Visuellement, c'est un billboard orienté.
- Il n'utilise pas ODE pour sa collision principale.
- Il avance le long d'un segment calculé.
- Il teste à chaque frame si son segment coupe un objet laserable.
- Il s'autodétruit après impact ou expiration.

### CMeteor

`thegame/entities/CMeteor.*` correspond aux barils/lancers du niveau principal.

L'entité combine :

- un mesh 3D texturable,
- un corps ODE actif,
- une machine d'état `alive -> fired -> exploded -> died`,
- des effets de feu et d'explosion,
- des gains de score.

### CShuttle

`thegame/entities/CShuttle.*` est le générateur de contenu du niveau principal.

- Il crée un gros vaisseau décoratif animé par la physique.
- Il avance dans la scène.
- Toutes les quelques centaines de millisecondes, il engendre un nouveau
  `CMeteor`.

### CExplosion

`thegame/entities/CExplosion.*` est une entité d'effet visuel et sonore.

- Elle crée un système de particules.
- Elle joue un son 3D.
- Elle coupe l'émission de particules à mi-vie.
- Elle se supprime ensuite automatiquement.

### CSpaceship

`thegame/entities/CSpaceship.*` est une entité plus simple, utilisée surtout
comme cible ou vaisseau de test.

- Elle se déplace progressivement vers une cible.
- Elle tourne légèrement.
- Elle n'embarque pas la richesse de contrôle de `CSpacecraft`.

## Lua dans le projet

`engine/CLuaContext.*` encapsule un contexte Lua minimal.

Ce composant est utilisé pour charger des paramètres de configuration depuis des
scripts (par exemple pour le ciel dans `CBarrelLevel` et des ressources dans
`CSpacecraft`).

## Walkthrough conseillé

Pour comprendre rapidement le projet, lire dans cet ordre :

| # | Fichiers | Objectif |
| --- | --- | --- |
| 1 | `CGame.cpp`, `CGame.h` | Point d'entrée et automate principal du jeu |
| 2 | `CEngine.cpp`, `CEngine.h` | Boucle temps réel, device, distribution des événements |
| 3 | `CLevel.cpp`, `CLevel.h` | Gestion d'une scène jouable et de ses entités |
| 4 | `CEntity.h`, `CEntity.cpp` | Contrat de base : physique, collision, cycle de vie |
| 5 | `CBarrelLevel.cpp` | Composition du niveau principal et HUD |
| 6 | `CSpacecraft.cpp` | Vaisseau du joueur et logique de pilotage |
| 7 | `CLaser.cpp`, `CMeteor.cpp`, `CShuttle.cpp`, `CExplosion.cpp` | Boucle tir → impact → explosion → score |
| 8 | `CIntroLevel.cpp`, `CSimpleLevel.cpp` | Niveaux auxiliaires |
| 9 | `scripts/*.lua` | Paramétrage et configuration |

## Lecture globale

Le code raconte un projet de jeu en cours de construction, avec un moteur
volontairement simple et explicite :

- `CEngine` fait tourner le monde,
- `CGame` choisit où l'on est,
- `CLevel` gère une scène jouable,
- `CEntity` décrit les objets vivants de la scène,
- les classes de `thegame/` implémentent le gameplay concret.

Le résultat est une architecture artisanale, directe et lisible, qui permet de
suivre facilement le chemin complet entre une entrée clavier, une mise à jour
physique, un tir laser, une collision et un changement de score.
