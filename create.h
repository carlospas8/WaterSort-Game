/**
 * @file create.h
 * @brief Fonctions de création et suppression de jeux.
 */

#ifndef MAKE_GAME_H_
#define MAKE_GAME_H_

#include <stdlib.h>
#include "game.h"
#include "check.h"

/**
 * @brief Alloue de la mémoire pour un jeu en vérifiant que les paramètres sont
 * valides.
 *
 * @details La fonction ::new_game() doit vérifier que les paramètres qu'elle
 * reçoit pour le jeu à créer sont corrects, à l'aide de la fonction
 *::parameters_in_bounds().
 *
 * - S'ils sont incorrects, ::new_game() renvoie `NULL`.
 *
 * - S'ils sont corrects, la fonction ::new_game() doit :
 *
 *   - Allouer une structure ::game,
 *
 *   - Allouer chacun des tableaux dynamiques accessibles à partir des champs de
 *     la structure ::game (comme \link ::game::board board \endlink, \link
 *     ::game::first_free first_free \endlink, \link ::game::history history
 *     \endlink ou les piles, ainsi que le tableau \link history::array
 *     array\endlink de la structure ::history). On rappelle en particulier que
 *     le tableau dynamique \link game::board board\endlink est un tableau à
 *     deux dimensions, \link game::board
 *     board[0..stacks-1][0..capacity-1]\endlink. Le tableau \link
 *     history::array array\endlink de l'historique est initialisé avec une
 *     capacité ::HISTORY_INITIAL_CAPACITY.
 *
 *   - Correctement initialiser les champs de la structure pour un nouveau jeu,
 *     sauf les valeurs \link ::game::board board[s][h] \endlink et \link
 *     ::game::first_free first_free[s] \endlink. Ces valeurs seront fixées lors
 *     de la lecture d'un jeu, ou la génération d'un jeu aléatoire.
 *
 * @param[in] colors Le nombre de couleurs du jeu à créer.
 *
 * @param[in] free_stacks Le nombre de piles vides du jeu à créer.
 *
 * @param[in] capacity La capacité de chaque pile du jeu à créer.
 *
 * @return Un pointeur vers une structure ::game correctement initialisée, ou
 * `NULL` en cas d'échec.
 *
 * @remark Le nombre total de piles du jeu à créer est @p colors + @p
 * free_stacks.
 *
 * @sa free_game(), duplicate_game(), random_game(), read_game().
 */

game *new_game(short colors, short free_stacks, short capacity);

/**
 * @brief Libère la mémoire occupée par un jeu.
 *
 * @details La fonction ::free_game() doit :
 *
 * - Décrémenter le compteur de références `g->refcount` du jeu pointé par @p g.
 *
 * - Si ce compteur passe à 0, libérer la mémoire occupée par chacun
 * des tableaux dynamiques de la structure ::game, puis par la structure
 * elle-même.
 *
 * @param[in] g Un pointeur vers le jeu à libérer.
 */

void free_game(game *g);

/**
 * @brief La fonction ::random_game() alloue un jeu puis l'initialise de façon
 * aléatoire en respectant le nombre de couleurs et le nombre d'unités de chaque
 * couleur.
 *
 * @details La fonction ::random_game() essaie d'allouer  un jeu (en utilisant
 * ::new_game().
 *
 * - Si ::new_game() n'a pas pu allouer de jeu, la fonction ::random_game()
 *   renvoie `NULL`.
 *
 * - Si ::new_game() renvoie un pointeur `g` vers un jeu correctement alloué,
 *   la fonction ::random_game(),
 *
 *   - remplit correctement le tableau `g->first_free`,
 *
 *   - remplit la partie du jeu occupée par du liquide de façon aléatoire, en
 *     utilisant :
 *
 *     - le bon nombre de couleurs,
 *
 *     - le bon nombre de fois qu'une couleur apparaît.
 *
 *
 * @note Il faut utiliser la fonction `random()`, et non la fonction `rand()`,
 * pour générer ce jeu. Il y a en effet deux générateurs pseudo-aléatoires
 * disponibles, `random()` et `rand()`. La fonction `main()` initialise le
 * générateur de nombres associé à la fonction `random()`, et affiche la graine
 * choisie, si elle n'a pas été imposée par l'option `--seed=<graine>`. Cela
 * permet de rejouer une partie, c'est-à-dire, de recréer un jeu généré
 * précédemment.
 *
 * @param[in] colors Le nombre de couleurs du jeu à créer.
 *
 * @param[in] free_stacks Le nombre de piles libres du jeu à créer. Ces piles
 *            seront placées en fin de tableau \link game::board board\endlink
 *            du jeu créé.
 *
 * @param[in] level Le niveau de remplissage de chaque pile non vide du jeu à
 *            créer.
 *
 * @param[in] extra La hauteur libre au dessus de chaque pile non vide.
 * Autrement dit, la capacité du jeu (la hauteur totale de chaque pile) est
 * level + extra.
 *
 * @return Un pointeur vers une structure ::game correctement initialisée, ou
 * `NULL` en cas d'échec.
 *
 * @sa new_game().
 */

game *random_game(short colors, short free_stacks, short level, short extra);

/**
 * @brief Lit un jeu décrit dans un fichier.
 *
 * @details La fonction ::read_game() doit lire un jeu décrit dans un fichier
 * texte. Elle vérifie que le jeu est correcte et si oui, alloue et initialise
 * correctement une structure ::game contenant les caractéristiques de ce jeu,
 * et renvoie un pointeur dessus.
 *
 * Le fichier texte contient contient d'abord trois lignes, de la forme
 * suivante, dans cet ordre :
 *
 * ```
 * colors:   <ncols>
 * stacks:   <ns>
 * capacity: <cap>
 * ```
 *
 * où `<ncols>`, `<ns>` et `<cap>` sont des entiers représentant le nombre de
 * couleurs, le nombre total de piles et la capacité de chacune des piles du jeu
 * à créer (le nombre d'espaces après le caractère `:` n'importe pas). Ces trois
 * entiers doivent respecter les contraintes décrites dans la documentation de
 * la fonction ::parameters_in_bounds(). Si ce n'est pas le cas, la fonction
 * renverra `NULL`.
 *
 * Après ces 3 premières lignes, le fichier contient `<ns>` colonnes, chacune
 * contenant `<cap>` entiers représentant les couleurs des éléments de la pile
 * correspondante. Les couleurs sont des entiers entre 0 et `<ncols> - 1`. La
 * valeur ::FREE_SLOT (qui vaut `-1`) indique une «cellule» vide. Un
 * exemple de jeu correct est celui-ci :
 *
 * ```
 * colors:   5
 * stacks:   7
 * capacity: 4
 * 0 0 1 2 2 -1 -1
 * 2 2 3 1 1 -1 -1
 * 3 4 1 0 4 -1 -1
 * 4 3 0 3 4 -1 -1
 * ```
 *
 * Dans cet exemple, les deux dernières piles sont vides.
 *
 * Un autre exemple correct est le suivant, qui présente un jeu dans lequel les
 * piles ne sont initialement pas pleines :
 *
 * ```
 * colors:   5
 * stacks:   6
 * capacity: 5
 * -1 -1 -1 -1 -1 -1
 *  1  0  3  3  3 -1
 *  1  4  2  2  2 -1
 *  4  2  3  4  0 -1
 *  4  1  1  0  0 -1
 * ```
 *
 * Enfin, la fonction devra pouvoir lire des jeux partiellement joués, comme le
 * suivant (obtenu à partir du jeu précédent en jouant quelques coups) :
 *
 * \image html en_cours.png
 * \image latex en_cours.png "Jeu partiellement joué" width=5cm
 *
 * Il sera représenté dans un fichier contenant :
 *
 * ```
 * colors:   5
 * stacks:   6
 * capacity: 5
 * -1 -1 3  -1  2  -1
 *  1 -1 3  -1  2  -1
 *  1  4  3 -1  2  -1
 *  4  2  3  4  0  -1
 *  4  1  1  0  0   0
 * ```
 *
 * @note Que les entiers soient présentés en colonnes ou non n'est pas
 * important : la fonction ::read_game() fonctionnera dans les deux cas.
 *
 * @remark
 * - Si la liste des couleurs dans le fichier est plus longue que `<cap> * <ns>`
 *   (la capacité totale du jeu), la fonction ::read_game() s'arrête après avoir
 *   lu le nombre attendu de couleurs, et ignore le reste du fichier. Cela
 *   permet de lire des fichiers qui contiendront d'autres informations après la
 *   description du contenu des piles, comme l'historique ou la liste de coups à
 *   défaire ou refaire.
 *
 * - Inversement, si cette liste est plus courte, la fonction ::read_game() fait
 *   comme si les couleurs manquantes étaient toutes des `0`.
 *
 * @note La fonction ::read_game() vérifie :
 * - que les paramètres donnés dans les 3 premières lignes sont corrects (par
 *   exemple, le nombre de piles ne peut pas être inférieur au nombre de
 *   couleurs),
 * - qu'ils correspondent à ce qui a été lu dans le reste du fichier,
 * - que le jeu décrit dans le fichier est légal (par exemple, que le jeu ne
 *   contient pas une case vide sous une case pleine, et que le nombre
 *   d'apparition de chaque couleur est le même, et qu'il est inférieur à la
 *   capacité de chaque pile du jeu, etc.).
 *
 * Elle doit enfin initialiser correctement tous les champs de la structure
 * ::game qu'elle alloue.
 *
 * @param[in] filename Le nom du fichier à lire.
 *
 * @return Un pointeur vers une structure ::game correctement initialisée, ou
 * `NULL` en cas d'échec.
 *
 * @sa save_game().
 */

game *read_game(const char *filename);

/**
 * @brief Copie un jeu.
 *
 * @details La fonction ::duplicate_game() doit créer une copie d'un jeu. Elle
 * doit
 * allouer une nouvelle structure ::game, et copier tous les champs de la
 * structure originale, y compris l'historique, dans la nouvelle structure.
 *
 * @param[in] src Un pointeur vers le jeu à copier.
 *
 * @return Un pointeur vers la structure ::game où src a été copié, ou `NULL` en
 * cas d'échec.
 */

game *duplicate_game(const game *src);

#endif // MAKE_GAME_H_
