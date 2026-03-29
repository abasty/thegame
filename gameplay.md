# Gameplay

## Vue d'ensemble

Ce programme est un prototype de jeu d'action spatiale en 3D. Le joueur pilote
un petit vaisseau dans un champ d'objets flottants, vise des cibles, verrouille
des ennemis ou des objets, puis tire des lasers pour les faire exploser et
marquer des points.

L'état actuel du projet correspond davantage à une boucle de jeu jouable qu'à un
jeu terminé. Le cœur du gameplay existe déjà, mais il n'y a pas encore de vraie
campagne, de victoire finale ni de progression scénario complète.

## Ce que fait le joueur

Le jeu démarre sur un écran d'introduction avec une image de fond et un menu.

- La touche `P` lance le niveau principal.
- La touche `S` lance un niveau de test plus simple.
- La touche `Échap` quitte le programme.

Le niveau principal est celui qui porte vraiment le gameplay actuel.

Le joueur y contrôle un vaisseau spatial avec :

- une vue externe ou une vue cockpit,
- un viseur fixe au centre de l'écran,
- un système de cible courante,
- un système de verrouillage de cible,
- des lasers tirés par plusieurs canons,
- un score, un record, une vitesse et des points de vie affichés à l'écran.

## Boucle de jeu actuelle

Le niveau principal met en scène un gros shuttle placé devant le joueur. Ce
shuttle avance et largue régulièrement des objets de type « baril » ou caisse
spatiale. Ces objets flottent, entrent en collision et peuvent être détruits.

Le rôle du joueur est essentiellement :

1. piloter son vaisseau,
2. viser les objets ou cibles visibles,
3. verrouiller une cible si besoin,
4. tirer au laser,
5. provoquer des explosions,
6. accumuler du score,
7. survivre aux collisions.

Quand un baril est touché par un laser, il explose et rapporte des points. Quand
des barils se percutent, ils peuvent d'abord prendre feu puis exploser, ce qui
peut aussi augmenter le score. Les collisions avec le vaisseau perturbent le
pilotage et retirent des points de vie.

## Contrôles joueur

Les contrôles visibles dans le code sont les suivants.

### Depuis l'intro

| Action | Touche |
| --- | --- |
| Lancer le niveau principal « barrel » | `P` |
| Lancer le niveau simple de test | `S` |
| Quitter | `Échap` |

### Dans le niveau principal

| Action | Touche / bouton |
| --- | --- |
| Orienter le vaisseau ou la visée (selon le mode caméra) | Mouvement de la souris |
| Accélérer vers l'avant | `Flèche haut` |
| Freiner / réacteur inverse | `Flèche bas` |
| Tir continu | `Ctrl gauche` ou clic gauche maintenu |
| Verrouiller la cible visée | Clic droit |
| Basculer entre pilotage direct et mode visée/caméra | `Maj gauche` |
| Basculer vue cockpit / vue externe (sur caméra du vaisseau) | `C` |
| Passer en vue troisième personne | `Maj gauche` (si nécessaire), puis `C` |
| Activer l'autopilote | `Espace` |
| Désactiver l'autopilote | Double appui rapide sur `Espace` |
| Pause | `P` |
| Message vocal de test | `B` |

## Visée, cible et verrouillage

Le viseur central sert à désigner une cible potentielle. Le jeu lance un rayon
devant le vaisseau ou devant la visée pour trouver un objet « targetable ».

- La cible courante apparaît visuellement.
- Un clic droit transforme cette cible en cible verrouillée.
- Si une cible est verrouillée, une partie des tirs peut corriger sa direction
  pour converger vers elle.

Cela donne un gameplay très arcade : on vise grossièrement, on verrouille, puis
on tire des rafales.

## Caméra et pilotage

Le vaisseau gère deux logiques proches mais distinctes :

- une orientation du vaisseau lui-même,
- une orientation de la visée.

Selon le mode actif, la souris pilote soit le nez du vaisseau, soit la direction
de visée. La caméra peut être en vue externe, avec le vaisseau visible, ou en
cockpit, ce qui renforce l'impression de simulation légère.

## Autopilote

L'autopilote est une fonction notable du prototype.

- Quand il est activé, le vaisseau choisit comme objectif la cible courante ou
  une cible déjà définie.
- Il calcule l'angle nécessaire pour se tourner vers cette cible.
- Il applique ensuite des instructions de rotation automatiquement.

Ce n'est pas encore une IA complète de navigation, mais c'est déjà assez pour
orienter automatiquement l'appareil vers une cible ou un point dans l'espace.

## Score, dégâts et feedback

Le HUD affiche en permanence :

- le score,
- le record,
- la vitesse,
- les points de vie.

Le jeu fournit aussi plusieurs feedbacks :

- sons de tir,
- sons d'explosion,
- sons de collision,
- messages vocaux liés au vaisseau et à l'autopilote,
- effets visuels de particules pour le feu et les explosions,
- overlay de pause.

## Ce que le niveau simple apporte

Le niveau simple est surtout un bac à sable technique. Il place un vaisseau dans
la scène avec une caméra FPS et affiche sa position à l'écran. Il sert surtout à
tester le rendu, les déplacements et certains comportements de base, pas à
proposer un gameplay complet.

## Ce que le jeu semble vouloir devenir

Le README montre une ambition plus large que le prototype actuel. La direction
visée ressemble à un jeu de combat spatial avec éléments de physique, sélection
de cibles, autopilotage, scripts Lua, gestion de plusieurs appareils et
possiblement une composante RPG tactique.

On peut donc résumer l'intention ainsi :

- aujourd'hui : un prototype jouable de tir spatial en 3D,
- demain : un jeu spatial plus riche mêlant combat, physique, IA, scripts et
  gestion de plusieurs entités.
