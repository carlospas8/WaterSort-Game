/**
 * @file check.h
 * @brief Fonctions de vérification de propriétés de jeux.
 */

#ifndef CHECK_GAME_H_
#define CHECK_GAME_H_

#include <stdbool.h>
#include "game.h"

/**
 * @brief Vérifie que les paramètres d'un jeu sont valides.
 *
 * @details La fonction ::parameters_in_bounds() vérifie que les paramètres
 * d'un jeu sont valides, c'est-à-dire que :
 *
 * - le nombre de couleurs est compris entre ::MIN_COLORS et ::MAX_COLORS,
 *
 * - le nombre de piles est supérieur ou égal à ::MIN_FREE_STACKS et strictement
 *   inférieur ou égal au nombre de couleurs (car au delà de cette borne, le jeu
 *   est sans intérêt),
 *
 * - la capacité de chaque pile est supérieure ou égale à ::MIN_CAPACITY.
 *
 * @param[in] colors Le nombre de couleurs du jeu à tester.
 *
 * @param[in] free_stacks Le nombre de piles vides du jeu à tester.
 *
 * @param[in] capacity La capacité de chaque pile du jeu à tester.
 *
 * @return `true` si les paramètres sont valides, `false` sinon.
 */

bool parameters_in_bounds(short colors, short free_stacks, short capacity);

/**
 * @brief La fonction ::is_correct() renvoie `true` si le jeu est valide,
 * `false` sinon.
 *
 * @details La fonction ::is_correct() doit vérifier que le jeu est valide,
 * c'est-à-dire
 * que :
 *
 * - le jeu passe les tests effectués par la fonction ::parameters_in_bounds(),
 *
 * - le tableau first_free contient des valeurs valides,
 *
 * - le jeu ne contient pas de couleur invalide dans la zone occupée par des
 *   couleurs.
 *
 * - le jeu ne contient pas de couleur qui apparaît plus de fois que la
 *   capacité du jeu.
 *
 * - toutes les couleurs apparaissent le même nombre de fois.
 *
 * @param[in] g Un pointeur vers le jeu à vérifier.
 *
 * @return `true` si le jeu est valide, `false` sinon.
 */

bool is_correct(const game *g);

/**
 * @brief La fonction ::is_won() renvoie `true` si le jeu est gagné, `false`
 * sinon.
 *
 * @param[in] g Un pointeur vers le jeu à tester.
 *
 * @return `true` si le jeu est gagné, `false` sinon.
 */

bool is_won(const game *g);

#endif // CHECK_GAME_H_
