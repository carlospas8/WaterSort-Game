/**
 * @file solver.h
 * @brief Fonctions de recherche d'une solution pour un jeu.
 */

#ifndef SOLVER_H_
#define SOLVER_H_

#include <stdlib.h>

#include "game.h"
#include "print.h"
#include "moves.h"

/**
 * @brief Résout le jeu g en utilisant l'algorithme de parcours en largeur
 */
void bfs(game *g);

/**
 * @brief Résout le jeu g en utilisant l'algorithme de parcours en profondeur
 */
void dfs(game *g);

#endif // SOLVER_H_
