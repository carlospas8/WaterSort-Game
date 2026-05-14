/**
 * @file sort.h
 * @brief Fonctions pour trier un jeu.
 */

#ifndef SORT_H_
#define SORT_H_

#include "game.h"
#include "create.h"

/** @brief Compare deux piles.
 *
 * @details La fonction ::compare_stacks() compare deux piles de jeu @p s1 et @p
 * s2. Elle renvoie :
 *
 * - `-1` si la première pile est plus petite que la seconde,
 *
 * - `1` si la première pile est plus grande que la seconde,
 *
 * - 0 si les deux piles sont les mêmes.
 *
 * La comparaison se fait sur trois critères, donnés par ordre d'importance :
 *
 * - d'abord sur la hauteur des piles. La *hauteur* d'une pile est la quantité
 *   de liquide qu'elle contient. Autrement dit, si l'une des piles est plus
 *   haute que l'autre, elle est considérée comme plus grande pour la
 *   comparaison.
 *
 * - puis, sur le nombre de zones de couleur qui alternent dans les piles.
 *   Autrement dit, à hauteur égale, les piles qui ont le moins de zones de
 *   couleurs seront considérées comme plus petites.
 *
 *   Par exemple, la pile suivante, représentée avec les mêmes conventions que
 *   dans la description de la fonction ::read_game(), contient 4 zones de
 *   couleurs qui alternent (même si deux des zones ont la même couleur `5`) :
 *
 *  ```
 *  -1
 *  -1
 *   5
 *   5
 *   3
 *   5
 *   2
 *   2
 *  ```
 *
 * - Enfin, en cas de piles de même hauteurs et contenant le même nombre de
 *   zones, l'ordre est donné par la suite des couleurs. Les suites de couleurs
 *   de @p s1 et @p s2 sont comparées par ordre lexicographique. Plus
 *   précisément, supposons les deux piles différentes et notons :
 *
 *   - c<sub>1</sub>, ..., c<sub>n</sub> la suite des couleurs de la première
 *     pile, lues à partir de l'indice 0,
 *
 *   - d<sub>1</sub>, ..., d<sub>n</sub> la suite des couleurs de la deuxième
 *     pile, lues à partir de l'indice 0,
 *
 *   - `k` le premier indice tel que c<sub>k</sub> ≠ d<sub>k</sub>.
 *
 *  Si c<sub>k</sub> < d<sub>k</sub>, alors on considère @p s1 plus petite que
 *  @p s2, et si c<sub>k</sub> > d<sub>k</sub>, on considère @p s1 plus
 *  grande que @p s2.
 *
 * @note On rappelle que la hauteur des piles est donnée par le tableau
 * \link game::first_free first_free\endlink.
 *
 * @param[in] g Un pointeur vers le jeu.
 *
 * @param[in] s1 La première pile.
 *
 * @param[in] s2 La seconde pile.
 *
 * @return `-1` si la première pile est plus petite que la
 * seconde, `1` si la première pile est plus grande que la
 * seconde, et `0` si les deux piles sont égales.
 */

short compare_stacks(const game *g, short s1, short s2);

/** @brief Trie un jeu.
 *
 * @details La fonction ::sort_game() trie les piles du jeu dans l'ordre
 * croissant pour la fonction ::compare_stacks. Le jeu pointé par le paramètre
 * @p g est modifié directement par cette fonction.
 *
 * @attention La fonction doit conserver l'historique du jeu, c'est-à-dire les
 * coups pouvant être défaits ou refaits. Comme les numéros des piles changent,
 * il faut mettre à jour l'historique en tenant compte de ce changement.
 *
 * @param[in,out] g Un pointeur vers le jeu à trier.
 *
 * @sa compare_stacks().
 */

void sort_game(game *g);

/**
 * @brief Teste si deux jeux sont égaux.
 *
 * @details La fonction ::game_equal() compare les deux jeux pointés par ses
 * paramètres. Elle renvoie `true` si les deux jeux, **une fois triés par la
 * fonction ::sort_game()**, sont égaux, `false` sinon. Autrement dit, on
 * considère que deux jeux qui ne diffèrent que par la permutation des piles
 * sont égaux. La fonction sort_game() ne doit pas modifier les jeux pointés par
 * ses paramètres.
 *
 * @attention On rappelle que la fonction ::sort_game() modifie le jeu pointé
 * par son paramètre. Il faut en tenir compte pour ne pas modifier les jeux
 * pointés par les paramètres de la fonction ::game_equal().
 *
 * @param[in] g1 Un pointeur vers le premier jeu.
 *
 * @param[in] g2 Un pointeur vers le second jeu.
 *
 * @return `true` si les deux jeux pointés par @p g1 et @p g2 sont égaux une
 * fois triés, `false` sinon.
 */

bool game_equal(const game *g1, const game *g2);

#endif // SORT_H_
