Liens
=====

* Excellent tuto IrrLicht: <http://sdz.tdct.org/sdz/3d-temps-reel-avec-irrlicht.html>

Build
=====

Les dépendances suivantes sont à installer :

```
$ sudo apt install libirrlicht-dev libode-dev libirrlicht-dev espeak liblua5.2-dev libxxf86vm-dev lua5.2
$ sudo apt install libgl1-mesa-dev
```

Puis dans le sous-répertoire `thegame` :

```
$ make
```

TODO (Now)
==========

Current bugs to work on
-----------------------

* On ne voit plus les effets spéciaux fire et explosion.
* Réactiver le son (passer de irrklang à sdl)

Current features to work on
---------------------------

- Créer une nouvelle classe CSpacecraft2 plutôt que de modifier CSPacecraft.
  Ajouter un objet dans le CBarrelLevel
- Déconnecter contrôle de CSpacecraft pour pouvoir créer d'autres spacecrafts
  "automatiques"
  1. Dans le code actuel: handleevent => faire que ce ne soit que des requêtes
     "tourner", "tirer", etc. _userXXXRequest et les déplacer dans
     "instructions", dans getInstructions, les appliquer
  2. Les "say" et autres bruits à destination du joueur locaux doivent être
     déplacer ou remplacer par des effets visuels. Le joueur ne doit recevoir
     que les feedback sur le spacecraft qu'il contrôle ou qu'il voit
  3. Supprimer la confusion autopilot / pilot non humain. Les NPC ont aussi
     droit à l'auto-pilot => il y a des Bots dans chacun des appareils pour
     suppléer le pilote qu'il soit humain ou pas. Le PJ ou PNJ peut activer ou
     non certains bots.

### Engine - Level

Done
====

- ~~Ajouter scripting lua : on peut charger un fichier qui contient des
  paramètres et le code C[]{.underline} peut lire ces paramètres avec des
  fonctions spécialisées : créer une classe CLuaConfig + des fonctions de
  lecture (int get("chemin.to.value"), f32 get(), etc.
  CLuaConfig("filename.luc"). Éventuellement fonctions set() + call() qui
  permettrait d'exécuter du code Lua. CLuaConfig() détruit le contexte Lua
  associé.~~
- ~~**P0** En release mode (Linux et Win32) il y a un écran blanc au bout d'un
  moment surtout après un autopilot. Les draw 2D fonctionne correctement.~~
- ~~Ajouter sélection avec une carré autour de la cible~~
- ~~Ajouter verrouillage~~ / auto-verrouillage
- ~~Revoir le type d'entités / type de node. Chaque entité doit avoir les deux.
  On doit pouvoir compiler en no rtti. Faut il une hash table entre les noeuds
  et les entités ? ID irrlicht : pour les collisions IrrLicht 32 valeurs. ID
  engine pour le type d'objet, 2\^32, classes engine/game tous descendants d'une
  classe commune avec getType, getIrrCollisionID => pas de conversion ?. #512~~
- ~~L'engine doit aussi gérer les collisions qui ne sont pas ODE : virtual
  collide() function appelée automatiquement, qui doit appeler collision() avec
  les mêmes paramètres que ce que fait la nearcallback ? Voir le code de
  CLaser::collide()~~
- ~~Code refactoring pour les champs private.~~
- ~~Ajouter Laser convergent vers une cible verrouillée~~
- ~~Décorréler les explosions et les bidons (nouvelle entité "explosion")~~
- ~~Ajouter des explosions quand on tire sur le shuttle~~
- ~~Ajouter une rotation sur Oz quand on tourne autour de Oy~~
- ~~Gérer la vitesse (molette + touches)~~
- ~~Ajouter une pause (touche)~~
- ~~Rayon laser: la détection de collision se fait en lançant un rayon antre la
  position initiale du laser et la position actuelle (+ sa longueur), ne devrait
  donc pas être géré par ODE mais en calculant une droite au départ du tir et en
  calculant la position sur cette droite à chaque step. Pour le rendering, on
  peut faire un nouvel objet ILaserSceneNode: il faut un rectangle qui s'oriente
  en fonction de la caméra~~
- ~~Static geom (comme le vaisseau): ne doit pas avoir de body. On peut peut
  être créé deux objects non liés: un geom pour les collisions, un body pour la
  physique).~~
- ~~Réécrire le code pour ajouter un body et un geom dans CEntity car ce n est
  pas clair. addBody, addGeom, linkBodyToGeom, addBBOXPhysics(space, mass,
  link?)~~

TODO (After)
============

Gameplay
--------

- Tir ennemi
- Vaisseaux ennemis / vaisseaux amis
- PJ, PNJ
- Définir caractéristiques des P (pilotage, tir, etc), % sur la réussite
  d'action, puissance des coups portés, des défenses, "plasma de sort"
  (équivalent magicien pour requinquer l'équipe), etc.
- Vision d'ensemble : différent view port
- Mettre de la physique ODE sur le vaisseau : accélération, etc.
  - ~~Séparer contrôle / tir~~
  - contrôle : ~~pouvoir indiquer une target + comportement~~ (orbiter autour =
    aller à, cercle autour / yoyo = ellipse autour en conservant la longueur du
    grand axe), régulateur vitesse
  - Autopilot: Quand on arrive près de la target, choisir la target laserable la
    plus éloignée, etc. :) Mettre une musique de fou dessus.
  - En mode cockpit : pouvoir sélectionner la target et tirer un vecteur (pour
    l'orbite ou simplement s'en éloigner)
  - contrôle : pouvoir programmer l'ordinateur de bord en lua pour ajouter des
    comportements
- Tir = une boule d'énergie au dessus ou en dessous de l'appareil, on voit
  l'appareil en position tir, on peut y tirer dessus ?
- Designer le vaisseau autrement : chaque arme etc, est un dispositif (donc une
  classe à part). Tous les dispositifs échangent des données dans un registry.
  Scripting ? Réfléchir au vaisseau en terme de RPG : HP, Energie, habilités (%
  de réussite etc)
- Ajouter collision du spaceship avec l'environnement =\> perte de HP,
  perturbations
- Ajouter sélection des armes
- Ajouter capacités (HP, fuel, field, etc)
- Ajouter possibilité de fin du jeu (HP \<= 0) avec affichage de cette capacité
  + nbr de vies ?
- Se mettre en orbite autour d'un corps (selon les lois de Kepler)

Graphics
--------

- Faire billboard tournant pour la selection de la cible

contrôle
--------

- objets = contrôlé par le device (clavier, souris, etc), par l'IA, par le
  réseau : Icontroler. Chaque type de contrôler propose une callback appelée par
  l'input (réseau, event receiver, engine pour l'ia) transforme l'input en verbe
  + param et appelle _controlled->control(verbe + param)
- 1 fichiers de config, touche ou autre action device vers verbe + param pour le
  CPlayercontrôler
- CEntity est IControlable (control() = 0)

Engine - Level
--------------

- EnitityFactory : static methods createLaser(), createSpacecraft(), etc.
  register() permet de publier des fonctions Lua sur les fonctions create. Un
  script Lua permet de créer un level en créant des entities.
- Ajouter tableaux aléatoires. Le objets genre météorites peuvent être de
  simples debug objects (spheres, cubes, etc). Faire un générateur de "quêtes"
  (but du tableau)

Engine
------

- Faire qu'on ne puisse pas appeler transition dans transition. Ou alors une
  fonction comme "addEmptyTransition()" ou même addTransition(). L'engine peut
  appeler l'automate tant qu'il reste des transitions à exécuter (transition =
  (automata, transition) dans une liste, le step du level parcours et déclenche
  les transitions de cette liste jusqu'à épuisement)
- Simulation step: prendre un step plus petit et appeler plusieurs fois la
  physique de façon à ne pas être influencé par une chute de FPS : A l'instant t
  on doit avoir fait n intégrations d'un pas commun à tous, et on render quand
  on peut. C'est possible si on considère que le temps de rendering est >> au
  temps de la physique.

Refactoring
-----------

- Essayer de mettre le plus de champs/méthodes private.
- Implémenter les TODO (refactoring pour reprendre pied avec le projet)
- Changer les entêtes des fichiers (voir doxygen?)

Réseau
------

- messages de synchro pour évaluer le délai entre chaque machine, + infos sur
  les éléments créés sur une autre machine
- il faut un CNetworkcontrôler
- quand une entité est crée sur une machine, elle envoie un message aux autres
  machines. ensuite elle update sa position/rotation et ça part dans le message
  de sync. lors de la destruction, un message est aussi envoyé. creation
  (constructeur) / suppression (destructeur) / modif (message) d'entités en Lua
  ?
- une entité contrôlé par le network s'update simplement par le réseau. Il peut
  y avoir de la prédiction grâce à une moyenne flottante sur le temps de
  réception d'un message entre d'une machine. la moyenne est constamment mise à
  jour sur chaque machine en réception des messages de synchro
- synchronization des machines et départ des machines en même temps au debut
  d'un niveau
- format de la communication entre machines : scripts lua ? (createXXX, nom et
  paramètres de l'entité contrôlée ? ou alors une sorte d'ioctl(`<nom de
  l'entité>`, `<structure récursive qui définit les nouveaux paramètres>`

Scénario
========

RPG spacial : on recrute une équipe (à la M&M) avec des spécificités et on doit
s'y attacher. Ce serait bien d'avoir une vision d'ensemble des batailles, genre
comme qd Dar Vador regarde. C'est important de gérer plusieurs personages.

Quand on détruit quelque chose, il y a des choses à récupérer : points d'XP, or,
objets ou substances

On se déplace dans des déchets spatiaux (des bidons). On sélectionne un bidon en
appuyant sur le bouton de la souris et en le relâchant on lui imprime une force
vers qui le projette vers l avant du vaisseau. Soit il rencontre une bidon de
même nature et les deux explosent et s'annulent, sot il y a de la physique qui
rentre ne jeu (collisions, etc).

Force à appliquer: pendant l'appuie on peut le déplacer en face de la caméra
mais on le rapproche aussi du vaisseau comme un ressort qu'on tend. Donc la
force est ensuite celle de la tension du ressort ! On peut même prévoir un effet
spécial qui représente le ressort.

On peu compliquer les règles selon la nature des bidons qui se rencontrent
(combinaisons heureuses, d'autres moins)...

On peut inventer des armes plus élaborées à base de magnétisme par exemple, ou
le jet de produit destructeur pour certaines matières...

On peut mettre en soute un certain nombre de bidons pour pouvoir les lancer
apres sur les autres bidons.

Des combinaisons plus complexes peuvent être imaginées: on jette un bidon sur un
autre qui s'y colle, un 3eme doit venir libérer le tout...

C'est une sorte de tetris de l espace en 3D....

Design diagrams
===============

Main game sequence diagram
--------------------------

```plantuml
title : Main game sequence diagram\n<i>Game automata and level system</i>

participant Game
participant Automata
participant Engine
participant Level

create Engine
Game -> Engine : new
note over Engine
Command line options
are parsed, graphics
device is initialized
with the core event
receiver, virtual file
system is populated,
sound system initialized
end note

Game->Automata : transition(ET_START)
Automata -> Automata : enterState
Automata -> Level : new (intro level)
activate Level
Automata -> Engine : runLevel
Automata -> Automata : exitState

note over Game
Game automata is
now in initial state
and isRunning is true
end note

loop while isRunning
Game -> Engine : runLoop
note over Engine
This is the engine loop
that handles events and
renders things to screen.
See "Engine Loop sequence
diagram".
end note

Engine ---> Game : transition ID
Game -> Automata : transition(ID)
Automata -> Automata : exitState
alt state is a level state
Automata -> Engine : exitCurrentLevel
Engine -> Level : delete
deactivate Level
end alt
note over Automata
Game automata
state has changed
end note
Automata -> Automata : enterState
alt state is ES_END
Automata -> Game :exitLoop
note over Game : isRunning becomes false
else state is a state level
Automata -> Level : new (depending on state)
activate Level
Automata -> Engine : runLevel
end alt
end loop
Game -> Engine : delete
destroy Engine
```

Engine Loop sequence diagram
----------------------------

```plantuml
title Engine Loop sequence diagram 1/2\n<i>Events, frame control, non-ODE physics</i>

participant Entity
participant Level
participant Engine
participant "Core EventnReceiver" as EventReceiver
participant "Irrlicht" as Device
participant ODE

note over Engine : isRunning is true
loop while isRunning
Engine->Device : run
note over Device
IrrLicht calls the
core event receiver
if needed and
different callbacks
such as animators.
end note
Device->EventReceiver : OnEvent
EventReceiver->Engine : dispatchEvent
note over Engine
Engine calls handleEvent
on each registered object
(game, entity, level, etc)
end note
Device--->Engine : run status

alt status is not ok
Engine->Engine : exitLoop
note over Engine
Engine breaks
the loop
end note
end alt

alt frame rate is high
Engine->Device : sleep
Device--->Engine : end of sleep
note over Engine
Engine continues
the loop
end note
end alt

Engine->Level : step

loop all entities
Level->Entity : step
note over Entity : Entity can applynnon-ODE physics to itself\nand mark for add or\nremove other entities
Level<---Entity : end of step
end of loop

newpage Engine Loop sequence diagram 2/2\n<i>Collisions, ODE Physics, Entities update, Rendering</i>

Level->ODE : collide ODE space
loop for each collision
ODE->Level : near callback
note over Level : contact group\nis updated
loop for the 2 entities
Level->Entity : collision
end loop
end of loop

loop for each entity
Level->Entity : collide
note over Entity : non ODE\ncollision test
Entity--->Level : collide result
alt collide result is true
loop for the 2 entities
Level->Entity : collision
end loop
end alt
end of loop

Level->ODE : quick step
note over ODE : ODE Physics occurs. Collision\ncontacts are resolved.
Level<---ODE : end of quick step
note over Level : Collision contacts\ngroup is cleared.
loop for each entity having an ODE body
Level->Device : update Irrlicht node from ODE physics
end loop

loop remove/add entities
Level->Level : delete entity ifnmarked for remove
Level->Level : add entity ifnmarked for add
end of loop

Level--->Engine : end of step

Engine->Level : draw
Level->Device : draw all in the scene
note over Device : Irrlicht calls the draw\nmethod on all scene\nnodes in the scene manager.
note over Level
The level can draw
custom information here
(i.e. something not in the
scene manager like FPS or GUI)
end note

end loop
```

Automata class diagram
----------------------

```plantuml
title Automata class diagram\n<i>IAutomata, IAutomataEngine, CAutomata</i>

class CMyClass {
}

interface IAutomata {
exitState()
enterState()
}

interface IAutomataEngine {
transition()
getState()
}


CMyClass---|>IAutomata
CMyClass..|>IAutomataEngine
CAutomata---|>IAutomataEngine
CMyClass "1" *--- "1" CAutomata
note right of CMyClass
If needed CMyClass can
implement IAutomataEngine
delegating to its
CAutomata aggregated object.
end note


note bottom of CAutomata
A CAutomata object maintains
a reference to its parent
object (the CMyClass object).
When state changes, a CAutomata
object calls its parent
exitState() and enterState().
In a way, a CAutomata object
delegates these function to its
parent.
end note
```

CMeteor state automata
----------------------

```plantuml
title CMeteor state automata
[*] --> Alive
Alive : Compute end time =
Alive : t + life duration
Alive --> Died : end time\nreached
Alive --> Fired : small\ncollision
Fired : Compute end time =
Fired : t + fire time
Fired : Create fire
Fired --> Exploded : end time\nreached
Exploded : Create explosion
Exploded --> Died
Died --> [*]
Died : Remove meteor
Alive --> Exploded :  big\ncollision
```
