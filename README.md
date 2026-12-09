# Jeu d'echecs en C

Projet de fin d'annee en langage C avance (ESGI 2eme annee).
C'est un jeu d'echecs a 2 joueurs sur le meme ordi, avec une fenetre SDL2.

## Ce qu'il faut installer

- gcc
- make (on utilise mingw32-make sur Windows)
- SDL2, SDL2_image et SDL2_gfx

Sur Ubuntu :

```
sudo apt install gcc make libsdl2-dev libsdl2-image-dev libsdl2-gfx-dev
```

## Compiler et lancer

Dans le dossier du projet :

```
make
./chess
```

Sur Windows c'est `mingw32-make` puis `./chess.exe`.

`make` compile le jeu et aussi les plugins.
Pour supprimer les fichiers compiles : `make clean`

## Comment jouer

On clique sur JOUER au debut. Ensuite on clique sur une piece, les coups possibles s'affichent avec des points noirs, et on clique sur la case ou on veut aller.
Les blancs commencent. Si le roi est en echec sa case devient rouge.

Ce qui marche :
- les deplacements de toutes les pieces
- l'echec (on peut pas jouer un coup qui laisse son roi en echec)
- le roque
- la prise en passant
- la promotion (le pion devient une dame)
- l'echec et mat et le pat, avec un message a la fin

## Plugins

On peut rajouter des plugins au jeu. Un plugin c'est un fichier .c dans le dossier `plugins/`. Le make le compile dans le dossier `extensions/` et le jeu le charge au lancement.

Pour l'instant il y a un plugin : `random.c`. Il melange les pieces de la derniere rangee au debut de la partie (comme aux echecs 960 : les fous sur des cases de couleur differente et le roi entre les deux tours). Les noirs ont la meme position en miroir.

Pour lancer le jeu avec un plugin, on met son chemin apres le nom du programme :

```
./chess extensions/random.so
```

Sur Windows c'est `./chess.exe extensions/random.dll`.
Dans `src/plugin.c` on utilise dlopen sur Linux et LoadLibrary sur Windows (avec des #ifdef _WIN32 comme dans le cours).

Un plugin peut soit changer la position de depart (fonction `pluginSetup`), soit ajouter une nouvelle piece (fonctions `pluginName`, `pluginSymbol`, `pluginMove` et `pluginStart`).

## Organisation du code

- `include/chesslib.h` : les structures (piece, position, partie, coup, plugin), les enum (type de piece, couleur, resultat) et toutes les fonctions du jeu
- `src/main.c` : le main, il cree la partie, lance la fenetre et libere la memoire a la fin
- `src/board.c` : creation de l'echiquier et placement des pieces au depart
- `src/game.c` : les regles (coups valides, echec, roque, prise en passant, mat, pat...)
- `src/plugin.c` : le chargement des plugins
- `plugins/` : les plugins (pour l'instant `random.c`)
- `src/display.c` : tout l'affichage SDL (ecran JOUER, echiquier, pieces, boite de fin)
- `src/pawn.c` : comment se deplace le pion
- `src/rook.c` : comment se deplace la tour
- `src/knight.c` : comment se deplace le cavalier
- `src/bishop.c` : comment se deplace le fou
- `src/queen.c` : comment se deplace la dame
- `src/king.c` : comment se deplace le roi
- `images/` : les images des pieces (w = blanc, b = noir)

## Auteurs

Noam Lellouche, Elie Serie et Milo Lequesne
