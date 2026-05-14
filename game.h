/**
 * @file game.h
 * @brief Structures de données pour les jeux.
 */

#ifndef GAME_H_
#define GAME_H_

#include <limits.h>

/** @struct move
 *  Représente un mouvement (possible ou non).
 *
 *  @var move::from
 *    La pile de départ du mouvement.
 *
 *  @var move::to
 *    La pile d'arrivée du mouvement.
 */

struct move {
  unsigned char from;
  unsigned char to;
};

typedef struct move move;

/** @struct backmove
 * Représente un mouvement **arrière** (possible ou non).
 * Un mouvement arrière est utilisé pour annuler des mouvements précédemment
 * effectués.
 *
 * @remark Il est nécessaire de conserver l'information sur la **quantité** de
 * liquide déplacée pour pouvoir effectuer un mouvement arrière (contrairement à
 * un mouvement direct, pour lequel les piles de départ et d'arrivée suffisent à
 * décrire le mouvement). En effet, les mouvements dans le jeu *Water sort* ne
 * sont pas toujours réversibles. Le champ ::how_many contient cette
 * information.
 *
 *  @var backmove::from
 *    La pile de départ du mouvement arrière.
 *
 *  @var backmove::to
 *    La pile d'arrivée du mouvement arrière.
 *
 *  @var backmove::how_many
 *    La quantité de liquide à déplacer lors du mouvement, de la pile de départ
 *    à la pile d'arrivée.
 *
 *  @sa history, move
 */

struct backmove {
  unsigned char from;
  unsigned char to;
  unsigned char how_many;
};

typedef struct backmove backmove;

/** @struct history
 *
 * Une variable de type ::history représente l'historique d'un jeu, sous forme
 * d'un tableau dynamique de mouvements en arrière (chacun de type ::backmove).
 * L'objectif de cette structure est de pouvoir rejouer les mouvements, soit en
 * arrière (undo, avec la fonction ::undo_last_move), soit en avant (redo, avec
 * la fonction ::redo_next_move). La quantité de liquide présente dans chaque
 * mouvement ::backmove n'est utile que pour rejouer en arrière. Le dernier
 * mouvement joué (et donc le premier mouvement à défaire) est à la fin du
 * tableau ::array de cette structure de données, c'est-à-dire à la dernière
 * case **utilisée** (qui n'est pas la dernière case du tableau, sauf si
 * celui-ci est plein).
 *
 *
 *  @var history::array
 *
 *     Le tableau (dynamique) des mouvements arrières. Le coup arrière
 *     correspondant au premier coup joué dans l'historique est en case 0, celui
 *     correspondant au second coup joué en case 1, etc. Le nombre de cases
 *     allouées dans ce tableau est donné par le champ ::capacity. Seules les
 *     ::length premières cases sont utilisées. Le dernier coup joué se trouve
 *     donc en case d'indice `::length - 1` dans le tableau ::array.
 *
 *     @note On choisit de stocker les coups sous la forme où ils devraient être
 *     défaits, et non d'enregistrer comment ils ont été faits (ce n'est qu'une
 *     convention). Par exemple, si le dernier coup joué a déplacé 2 unités de
 *     couleur de la pile 1 à la pile 5, la case d'indice `::length - 1` du
 *     tableau ::array contiendra `(::backmove){.from = 5, .to = 1, .how_many =
 *     2}`.
 *
 *  @var history::capacity
 *
 *    La taille du tableau ::array en nombre de cases allouées, chacune
 *    permettant de stocker un unique mouvement arrière de type ::backmove,
 *    soit pour défaire un coup qui a été joué (par la fonction
 *    ::undo_last_move), soit pour refaire un coup qui a été défait (par la
 *    fonction ::redo_next_move).
 *
 *  @var history::length
 *
 *    La longueur de l'historique, c'est-à-dire le nombre de cases du tableau
 *    ::array qui sont effectivement utilisées. Doit être inférieur ou égal à
 *    ::capacity.
 *
 *  @var history::num_moves
 *
 *    Le nombre de coups joués, entre 0 et ::length.
 *
 *     - Les éléments de type ::backmove du tableau ::array dont l'indice est
 *       strictement plus petit que ::num_moves sont les coups en arrière que
 *       l'on peut défaire, par ::undo_last_move.
 *
 *     - Les éléments de type ::backmove du tableau ::array dont l'indice est
 *       supérieur ou égal à ::num_moves (mais strictement inférieur à
 *      ::length) sont les coups que l'on a défaits mais que l'on peut refaire,
 *      par redo_next_move.
 *
 *  @note Il est important de comprendre la différence entre les champs ::length
 *  et ::num_moves. Par exemple, en partant d'un jeu dans lequel aucun coup n'a
 *  encore été joué, si le joueur effectue 10 coups, les valeurs de ::length et
 *  ::num_moves seront 10 (et il y aura au moins 10 éléments dans le tableau
 *  ::array, c'est-à-dire que ::capacity vaudra au moins 10, mais seules les 10
 *  premières cases, de l'indice 0 à l'indice 9, seront utilisées). Ainsi, si le
 *  dernier de ces 10 coups joués a déplacé 3 unités de liquide de la pile 1 à
 *  la pile 7, la case 9 du tableau ::array contient `(::backmove){.from = 7,
 *  .to = 1, .how_many = 3}`. Cette information permet de pouvoir défaire ce
 *  dernier coup.\n\n Si le joueur défait ensuite 3 coups, le tableau
 *  ::array ne change pas, ::length ne change pas non plus, mais ::num_moves (le
 *  nombre de coups joués) passe à 7 (soit 10 - 3).\n\n Les coups en
 *  arrière stockés dans les cases 6, 5, ..., 0 peuvent encore être défaits
 *  (dans cet ordre). Les coups stockés dans les cases 7, 8, 9 qui ont été
 *  défaits peuvent être rejoués (dans cet ordre).\n\n Si on rejoue un
 *  coup, ce sera donc celui stocké en case 7, et ::num_moves passera à 8. On
 *  est alors dans une situation où on peut défaire les coups en cases 7, 6,
 *  ..., 0 (dans cet ordre), ou refaire les coups en cases 8 et 9 (dans cet
 *  ordre).\n\n Enfin, si on joue un **nouveau** coup à ce stade,
 *
 *  - on conserve l'historique précédent des coups à défaire (stocké dans les
 *  cases 7, 6, ..., 0),
 *
 *  - on l'enrichit avec, en case 8, un coup arrière supplémentaire
 *  correspondant à celui qui vient d'être joué, et on met à jour ::length et
 *  ::num_moves, qui vaudront 9. Les coups qui étaient anciennement en cases 8
 *  et 9 ne sont perdus dans l'historique (donc, ne sont plus jouables par la
 *  fonction ::redo_next_move()).
 *
 *  @sa backmove.
 */

struct history {
  backmove *array;      // Game history.
  short capacity;       // Capacity of the history array.
  short length;         // Number of moves in the history.
  short num_moves;      // Number of moves played.
};

typedef struct history history;

/**
 * @struct game
 * Représente un jeu.
 *
 * @var game::colors
 *
 *   Le nombre de couleurs du jeu. Chaque couleur est un
 *   entier entre 0 et `colors - 1`.
 *
 * @remark Cette valeur est constante pour un jeu donné, et ne peut pas être
 * modifiée. Cette valeur doit être au moins égale à ::MIN_COLORS et au
 * maximum égale à ::MAX_COLORS. Le champ ::colors est initialisé par la
 * fonction ::new_game().
 *
 * @var game::stacks
 *   Le nombre de piles du jeu.
 *
 * @remark Cette valeur est constante pour un jeu donné, et ne peut pas être
 * modifiée. Si `g` est un pointeur sur une structure ::game correctement
 * initialisée, le jeu correspondant a `g->stacks - g->colors` piles vides.
 * Cette valeur doit être supérieure ou égale à ::MIN_FREE_STACKS. Le champ
 * ::stacks est initialisé par la fonction ::new_game().
 *
 * @var game::capacity
 *   La capacité de chaque pile du jeu, c'est-à-dire sa hauteur totale.
 *
 * @remark Cette valeur est constante pour un jeu donné, et ne peut pas être
 * modifiée. Cette valeur doit être au moins égale à ::MIN_CAPACITY. Le
 * champ ::capacity est initialisé par la fonction ::new_game().
 *
 * @var game::board
 *
 * Le plateau de jeu. C'est un tableau à deux dimensions alloué dynamiquement de
 * taille `(::stacks * ::capacity)`. Le plateau de jeu est donc un tableau de
 * ::stacks piles, chacune de ces piles étant un tableau dynamique pouvant
 * contenir ::capacity éléments. Si `g` pointe sur une structure ::game
 * correctement allouée, on peut donc accéder à l'élément `g->board[s][h]` où
 * `s` est une pile (entre 0 et `g->stacks - 1`) et `h` est une hauteur (entre 0
 * et `g->capacity - 1`).
 *
 * @remark Si `g` pointe sur une structure ::game correctement allouée, c'est
 * la valeur de `g->first_free[s]` qui indique si une case est libre ou non
 * dans la pile `s`. Les cases de `g->board[s]` dont l'indice est supérieur ou
 * égal à `g->first_free[s]` sont considérées comme libres.\n\n Par
 * contre, si `h` représente une hauteur et que `0 <= h < g->first_free[s]`, la
 * couleur en position `h` dans la pile `s` est `g->board[s][h]`. C'est donc un
 * entier entre 0 et `g->colors - 1`. Pour les indices `h >= g->first_free[s]`,
 * le contenu de `g->board[s][h]` n'a pas d'importance.\n\n
 *
 * Le tableau ::board est est alloué par la fonction ::new_game().
 *
 * @sa first_free.
 *
 *
 * @var game::first_free
 *  Le tableau des premiers éléments libres de chaque pile.
 * Il est alloué par la fonction ::new_game().
 *
 * @remark Cette valeur est un tableau dynamique de taille ::stacks. Si `g`
 * pointe sur une structure ::game correctement allouée, chaque élément du
 * tableau `g->first_free` est un entier entre 0 et ::capacity. Si
 * `g->first_free[s] == 0`, alors la pile `s` est vide. Si `g->first_free[s] ==
 * capacity`, alors la pile `s` est pleine. Plus généralement, si
 * `g->first_free[s] == i`, alors la pile `s` contient `i` éléments aux hauteurs
 * `0,1,...,(i-1)`. Ainsi, les couleurs successives dans la pile, de haut en
 * bas, sont `g->board[s][0]`, ..., `g->board[s][i-1]`.
 *
 * @var game::history
 *
 * L'historique du jeu.
 *
 * @remark Cette valeur est un pointeur vers une structure ::history. Cette
 * structure est allouée par la fonction ::new_game(). Voir la documentation de
 * ::history pour plus de détails.
 *
 * @var game::refcount
 *
 * Le nombre de références vers ce jeu.
 *
 * @remark Cette valeur est initialisée à 1 par la fonction ::new_game().
 *@remark
 * Cette valeur est incrémentée à chaque fois qu'un nouveau pointeur vers ce jeu
 * est mémorisé. Elle est décrémentée à chaque fois qu'un pointeur vers ce jeu
 * disparaît. Lorsque cette valeur atteint 0, la structure ::game est libérée.
 *
 */

struct game {
  short colors;
  short stacks;
  short capacity;
  unsigned char **board;
  short *first_free;
  history *history;
  short refcount;
};

typedef struct game game;

/** @brief Nombre maximal de couleurs dans un jeu */
#define MAX_COLORS 21

/** @brief Nombre minimal de couleurs dans un jeu */
#define MIN_COLORS 2

/** @brief Capacité minimale (ie, hauteur totale de chaque pile) */
#define MIN_CAPACITY 2

/** @brief Nombre minimal de piles libres au départ */
#define MIN_FREE_STACKS 1

/** @brief Utilisé pour lire/écrire une case vide dans un flux */
#define FREE_SLOT UCHAR_MAX

/** @brief Taille initiale du tableau history->array à la création d'un jeu */
#define HISTORY_INITIAL_CAPACITY 1

#endif // GAME_H_
