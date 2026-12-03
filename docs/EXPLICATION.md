# Jeu d'échecs en SDL2 : explication du code

Cette doc explique le code de la branche `interface-sdl`, fichier par fichier, avec des captures du jeu.

Le jeu fait trois choses :
- une partie d'échecs à deux joueurs sur le même écran (**Échecs 1v1**) ;
- un **cours** pour apprendre le gambit dame refusé (10 coups) ;
- un **cours** pour apprendre la Caro-Kann (10 coups).

Les captures ont été prises par le programme lui-même, en dessinant l'écran en mémoire. La seule chose qu'elles ne montrent pas, ce sont les pop-ups, qui sont de vraies petites fenêtres Windows (voir la partie 7).

---

## 1. Compiler et lancer

Il faut SDL2 et SDL2_gfx, comme dans le `main_SDL2.c` du cours.

| Système | Installation |
|---|---|
| Windows (MSYS2) | `pacman -S mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_gfx` |
| Linux (Debian, Ubuntu) | `sudo apt install libsdl2-dev libsdl2-gfx-dev` |

Ensuite, dans le dossier du projet :

```bash
make
```

```bash
./chess
```

Sous Windows, `make` s'appelle `mingw32-make`.

---

## 2. Organisation des fichiers

C'est la même organisation que les projets du cours (`145_14_modular_invanders`, `116_11_pokemon_version_2`) : les `.h` dans `include/`, les `.c` dans `src/`, les `.o` dans `obj/`.

```
chess/
├── Makefile
├── include/
│   ├── game.h       constantes, structures, partie
│   ├── pawn.h       pion
│   ├── rook.h       tour
│   ├── knight.h     cavalier
│   ├── bishop.h     fou
│   ├── queen.h      dame
│   ├── king.h       roi
│   ├── moves.h      tous les mouvements
│   ├── display.h    affichage du jeu
│   └── course.h     les deux ouvertures du mode cours
├── src/
│   ├── main.c       fenetre SDL, lancement, liberation
│   └── (un .c pour chaque .h)
└── docs/
    ├── EXPLICATION.md
    └── images/
```

**Qui utilise quoi :**

```
main.c ──> game.c ──> moves.c ──> pawn.c, rook.c, knight.c, bishop.c, queen.c, king.c
              │                                  (queen.c utilise rook.c et bishop.c)
              ├──> course.c
              └──> display.c ──> moves.c, course.c
```

- `main.c` ouvre la fenêtre et lance la boucle du jeu.
- `game.c` gère la partie : qui joue, ce qui se passe quand on clique.
- `moves.c` dit si un coup est permis, et déplace les pièces.
- chaque fichier de pièce contient **une seule fonction** : la règle de déplacement de cette pièce.
- `display.c` dessine tout : menu, plateau, pièces, petits carrés, pop-up.
- `course.c` contient les coups des deux ouvertures.

---

## 3. Le Makefile

C'est le Makefile du cours (`116_11_pokemon_version_2`), avec SDL2 à la place de SDL 1.2 :

```make
CC= gcc
CFLAGS= -O2 -g -Wall -Werror -ansi -Wno-unused-result -I./include $(shell sdl2-config --cflags)
CLIBS= $(shell sdl2-config --libs) -lSDL2_gfx -lm
EXE= chess
```

- `-ansi` : le code est en C89, comme dans le cours. Il faut donc des commentaires `/* */` uniquement, et les variables déclarées **en haut** des blocs (pas de `for (int i = 0; ...)`).
- `-Werror` : le moindre avertissement bloque la compilation.
- `sdl2-config --cflags` et `sdl2-config --libs` donnent les bons chemins de SDL2, sous Windows comme sous Linux.
- `-lSDL2_gfx` : la bibliothèque de dessin (`boxRGBA`, `stringRGBA`…).

La suite du Makefile compile chaque `src/xxx.c` en `obj/xxx.o`, puis les assemble dans `chess`. `make clean` supprime `obj/` et l'exécutable.

---

## 4. `game.h` : les structures

```c
typedef struct {
    char type;     /* P, T, C, F, D, R ou EMPTY */
    char color;    /* B (blanc) ou N (noir) */
    int moved;     /* 1 si la piece a deja bouge (pour le roque) */
} Piece;

typedef struct {
    char column;   /* 'A' a 'H' */
    int row;       /* 1 a 8 */
} Position;
```

`Position` reste comme dans la version console : une lettre et un chiffre, exactement ce qu'on lit sur l'échiquier. Pour lire une case du tableau, on convertit au dernier moment :

```c
board[position.row - 1][position.column - 'A']
```

La structure `Game` contient tout l'état de la partie :

```c
typedef struct {
    Piece **board;         /* le plateau 8 x 8 */
    char player;           /* a qui de jouer : WHITE ou BLACK */
    int mode;              /* MODE_MENU, MODE_1V1, MODE_QUEENS_GAMBIT, MODE_CARO_KANN */
    int hasSelection;      /* 1 si une piece est selectionnee */
    Position selection;    /* la case de la piece selectionnee */
    int courseStep;        /* mode cours : numero du coup a jouer */
    const char *message;   /* texte du prochain pop-up, ou NULL */
    int over;              /* 1 si la partie est finie */
} Game;
```

---

## 5. Le menu

![Menu](images/01_menu.png)

Pas de HUD : juste un titre et trois boutons. Ils sont dessinés par `drawMenu` dans `display.c` :

```c
drawButton(renderer, 0, "Echecs 1v1");
drawButton(renderer, 1, "Cours : gambit dame refuse");
drawButton(renderer, 2, "Cours : Caro-Kann");
```

Quand on clique, `menuChoice(x, y)` regarde dans quel bouton est la souris et renvoie le mode. Ensuite, `startMode` (dans `game.c`) remet les pièces au départ et lance ce mode.

À tout moment, **Échap** ramène au menu.

---

## 6. Le plateau et les pièces

![Plateau de départ](images/02_depart_1v1.png)

Tout est dessiné dans `drawGame` (`display.c`), avec deux fonctions de SDL2_gfx :
- `boxRGBA` : un rectangle plein ;
- `stringRGBA` : du texte, avec la petite police intégrée de SDL2_gfx (8 pixels par lettre).

**Les cases :** une case sur deux est violette `(128, 0, 128)`, l'autre orange `(255, 140, 0)`. On choisit la couleur avec `(ligne + colonne) % 2`, la même astuce que pour le code du fou dans la version console. A1 est violette, c'est-à-dire « noire », comme sur un vrai échiquier.

**Les pièces :** chaque pièce est un carré avec son nom écrit dessus (`drawPiece`) :
- blanc avec le texte en noir pour les Blancs ;
- noir avec le texte en blanc pour les Noirs.

Il n'y a aucun dégradé, seulement des couleurs de base.

**Passer d'un pixel à une case** (`squareAt`) : chaque case fait 90 pixels, et la rangée 8 est en haut.

```c
square.column = 'A' + x / SQUARE_SIZE;
square.row = BOARD_SIZE - y / SQUARE_SIZE;
```

---

## 7. Jouer un coup : les clics

Tout se passe dans `clickBoard` (`game.c`).

**Premier clic, sur une de ses pièces :** elle est sélectionnée. Elle reçoit un **cadre jaune**, et des **petits carrés verts** apparaissent sur toutes les cases où elle peut aller.

![Cavalier sélectionné](images/03_selection_cavalier.png)

Les petits carrés sont calculés dans `drawGame` : on essaie les 64 cases, et on dessine un carré là où `isValidMove` répond oui.

```c
if (!isValidMove(game->board, game->selection, square))
    continue;
...
boxRGBA(renderer, x + 37, y + 58, x + 53, y + 74, 0, 200, 0, 255);
```

**Deuxième clic :**
- sur une autre de ses pièces : la sélection change ;
- sur une case où la pièce ne peut pas aller : **pop-up « Coup impossible »** ;
- sur une bonne case : la pièce bouge, et c'est à l'autre joueur.

**Le pop-up** est la fonction toute faite de SDL, `SDL_ShowSimpleMessageBox`, dans `showPopup` :

```c
SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Echecs", text, window);
```

`clickBoard` ne l'ouvre pas directement : il range le texte dans `game->message`. La boucle `runGame` redessine d'abord le plateau, **puis** ouvre le pop-up. Comme ça, on voit le coup joué avant le message.

**Fin de partie :** on ne vérifie ni l'échec ni le mat. La partie se termine quand un roi est mangé : un pop-up affiche « Les Blancs gagnent ! » ou « Les Noirs gagnent ! », puis on revient au menu.

---

## 8. Les règles de chaque pièce

Chaque fichier de pièce contient une seule fonction, qui répond **1** (coup permis) ou **0** (coup interdit).

| Fichier | Règle |
|---|---|
| `pawn.c` | avance d'une case, de deux depuis sa ligne de départ, mange en diagonale |
| `knight.c` | en L : 2 + 1 cases, peut sauter par-dessus les pièces |
| `bishop.c` | en diagonale, sans sauter de pièce |
| `rook.c` | en ligne droite, sans sauter de pièce |
| `queen.c` | comme une tour **ou** comme un fou |
| `king.c` | une case dans toutes les directions, plus le roque |

La dame n'a pas de règle à elle : elle réutilise celles de la tour et du fou.

```c
int queenMove(Piece **board, Position from, Position to)
{
    return rookMove(board, from, to) || bishopMove(board, from, to);
}
```

**La tour** avance case par case avec un pas (`rowStep`, `columnStep`) qui vaut -1, 0 ou +1. Si une case du chemin n'est pas vide, le coup est refusé.

**Le roque** (dans `king.c`) est permis si :
1. le roi n'a jamais bougé (`king.moved`) ;
2. il avance de 2 cases sur sa ligne ;
3. la tour de ce côté n'a jamais bougé ;
4. toutes les cases entre le roi et la tour sont vides.

![Roque possible](images/04_roque_possible.png)

Ici, le roi blanc est sélectionné : il peut aller en E2, en F1, ou roquer en G1.

---

## 9. `moves.c` : tous les mouvements

**`isValidMove`** fait les vérifications communes à toutes les pièces, puis appelle la bonne règle :

```c
if (target.type != EMPTY && target.color == piece.color)
    return 0;                     /* on ne mange pas ses propres pieces */

switch (piece.type) {
    case PAWN:   return pawnMove(board, from, to);
    case ROOK:   return rookMove(board, from, to);
    ...
}
```

**`movePiece`** déplace la pièce et gère deux cas spéciaux :
- **roque** : si le roi bouge de 2 cases, la tour passe de l'autre côté du roi (H1 → F1 ou A1 → D1) ;
- **promotion** : un pion qui arrive au bout devient automatiquement une dame.

---

## 10. Le mode cours

Les deux ouvertures sont écrites dans `course.c`, sous forme de texte : `"D2D4"` veut dire « de D2 vers D4 ». Chaque ouverture compte 10 coups pour chaque camp, soit 20 coups au total. Le joueur joue **les deux couleurs**, pour apprendre toute la ligne.

```c
const char *queensGambit[COURSE_LENGTH] = {
    "D2D4", "D7D5",
    "C2C4", "E7E6",
    ...
};
```

| Coup | Gambit dame refusé (défense orthodoxe) | Caro-Kann (variante classique) |
|---|---|---|
| 1 | d4 d5 | e4 c6 |
| 2 | c4 e6 | d4 d5 |
| 3 | Cc3 Cf6 | Cc3 dxe4 |
| 4 | Fg5 Fe7 | Cxe4 Ff5 |
| 5 | e3 O-O | Cg3 Fg6 |
| 6 | Cf3 Cbd7 | h4 h6 |
| 7 | Tc1 c6 | Cf3 Cd7 |
| 8 | Fd3 dxc4 | h5 Fh7 |
| 9 | Fxc4 Cd5 | Fd3 Fxd3 |
| 10 | Fxe7 Dxe7 | Dxd3 e6 |

**Comment le joueur sait quoi jouer :** un **petit carré bleu**, en haut à gauche, marque la pièce à jouer.

![Début du gambit dame refusé](images/05_cours_gambit_debut.png)

Quand on clique dessus, **un seul** petit carré vert s'affiche : celui du coup de l'ouverture.

![Pièce sélectionnée en mode cours](images/06_cours_gambit_selection.png)

Le texte est lu par `courseMove` : `move[0]` est la colonne de départ, `move[1] - '0'` la ligne de départ, et ainsi de suite.

```c
from->column = move[0];
from->row = move[1] - '0';
to->column = move[2];
to->row = move[3] - '0';
```

Ensuite, `isCourseMove` compare le coup joué au coup attendu. Si le coup est permis mais que ce n'est pas celui de l'ouverture, un pop-up affiche « Ce n'est pas le coup de l'ouverture ».

Au 5e coup du gambit, les Noirs roquent. Le carré bleu est sur le roi noir :

![Roque dans le gambit](images/07_cours_gambit_roque.png)

Après le 20e coup, un pop-up affiche « Ouverture terminee, bravo ! » et on revient au menu. Voici la position finale du gambit dame refusé :

![Fin du gambit](images/08_cours_gambit_fin.png)

Et la Caro-Kann, au 4e coup noir (Ff5), avec le fou sélectionné :

![Caro-Kann, fou sélectionné](images/09_cours_caro_selection.png)

Sa position finale :

![Fin de la Caro-Kann](images/10_cours_caro_fin.png)

---

## 11. `main.c` et la mémoire

`main` reste court : il ouvre la fenêtre SDL, crée la partie, lance la boucle, puis libère tout.

Les allocations sont faites dans `createGame` (`game.c`), comme en cours :

```c
assert((game = (Game *)malloc(sizeof(Game))) != NULL);
assert((game->board = (Piece **)malloc(BOARD_SIZE * sizeof(Piece *))) != NULL);
for (row = 0; row < BOARD_SIZE; row++)
    assert((game->board[row] = (Piece *)calloc(BOARD_SIZE, sizeof(Piece))) != NULL);
```

Les `free` sont à la fin du `main`, dans l'ordre inverse, chacun suivi de `= NULL` :

```c
for (row = 0; row < BOARD_SIZE; row++) {
    free(game->board[row]);
    game->board[row] = NULL;
}
free(game->board);
game->board = NULL;
free(game);
game = NULL;
```

Le plateau n'est alloué **qu'une seule fois**, au lancement. Quand on change de mode, `initBoard` remet simplement les pièces à leur place dans le même tableau.

**La boucle du jeu** (`runGame` dans `game.c`) :
1. dessiner le menu ou le plateau ;
2. si un message attend, ouvrir le pop-up ;
3. attendre un événement avec `SDL_WaitEvent` : un clic, la touche Échap ou la fermeture de la fenêtre.

`SDL_WaitEvent` endort le programme tant qu'il ne se passe rien, donc le jeu n'utilise pas le processeur pour rien.

---

## 12. Ce qui n'est pas fait (volontairement)

Pour garder un code simple :
- pas de détection d'échec ni de mat : on gagne en mangeant le roi ;
- pas de prise en passant ;
- la promotion donne toujours une dame ;
- pas de plugins, ni de mode à 4 joueurs.
