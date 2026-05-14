/**
 * @file print.h
 * @brief Fonctions d'affichage et de sauvegarde.
 */

#ifndef PRINT_H_
#define PRINT_H_

#include <stdbool.h>
#include <stdio.h>
#include "game.h"

/**
 * @brief Affiche les coups pouvant être défaits et ceux pouvant être refaits.
 *
 * @details La fonction ::print_undo_redo() affiche sur le flux donné en second
 * argument :
 *
 * - La valeur des champs \link ::history::length length\endlink, \link
 *   ::history::capacity capacity\endlink et \link ::history::num_moves
 *   num_moves\endlink de l'historique du jeu pointé par `g`.
 *
 * - Sur une ligne, la suite des coups à effectuer pour défaire les derniers
 *   coups, dans l'ordre où ils seraient effectués (le premier coup à défaire en
 *   premier). Chaque coup est affiché comme il serait effectué pour faire un
 *   *undo* : `départ -> arrivée (quantité);` (cela correspond au fait que dans
 *   le jeu, on a joué le coup `arrivée -> départ`).
 *
 * - sur une autre ligne, la suite des coups à effectuer pour refaire les coups
 *   qui ont été défaits, dans l'ordre où ils seraient effectués (le premier
 *   coup à refaire en premier). Chaque coup est affiché comme il serait
 *   effectué pour faire un *redo* : `départ -> arrivée`.
 *
 * **Exemple d'affichage :**
 * @code
 * History length:   6
 * History capacity: 8
 * Number of moves:  4
 * Moves to undo: 14 -> 3 (1); 14 -> 4 (2); 13 -> 9 (1); 13 -> 12 (3);
 * Moves to redo: 2 -> 3; 2 -> 4;
 * @endcode
 *
 * @note Les numéros des piles doivent être affichés comme leur indice **+ 1**.
 * En effet, il est préférable d'avoir la même présentation que dans l'interface
 * graphique. Or, les indices du tableau \link ::game::board board\endlink
 * partent de 0, mais dans l'interface graphique, les piles sont présentées avec
 * des numéros partant de la valeur 1.
 *
 * @param[in] g Un pointeur vers le jeu pour lequel on veut afficher ces
 * informations.
 *
 * @param[in] f Un pointeur vers le flux où afficher.
 *
 *  @sa save_game().
 *
 */

void print_undo_redo(const game *g, FILE *f);


/**
 * @brief Affiche l'historique du jeu.
 *
 * @details La fonction ::print_history() affiche sur le flux donné en second
 * argument :
 *
 * - La valeur des champs \link ::history::length length\endlink, \link
 *   ::history::capacity capacity\endlink et \link ::history::num_moves
 *   num_moves\endlink de l'historique du jeu pointé par `g`.
 *
 * - L'historique du jeu depuis le départ, c'est-à-dire la suite des coups joués
 *   (un par ligne, numérotés).
 *
 * **Exemple d'affichage :**
 * @code
 * History length:   11
 * History capacity: 16
 * Number of moves:  11
 * History:
 *   1 : 1 -> 5
 *   2 : 3 -> 1
 *   3 : 4 -> 5
 *   4 : 3 -> 4
 *   5 : 2 -> 3
 *   6 : 2 -> 5
 *   7 : 1 -> 2
 *   8 : 4 -> 1
 *   9 : 3 -> 4
 *   10: 2 -> 3
 *   11: 1 -> 2
 * @endcode
 *
 * @note Les numéros des piles doivent être affichés comme leur indice **+ 1**.
 * En effet, il est préférable d'avoir la même présentation que dans l'interface
 * graphique. Or, les indices du tableau \link ::game::board board\endlink
 * partent de 0, mais dans l'interface graphique, les piles sont présentées avec
 * des numéros partant de la valeur 1.
 *
 * @remark Cette fonction est utile pour les fonctions ::bfs() et ::dfs() de
 * résolution d'un jeu : elle permettra d'afficher la solution trouvée.
 *
 * @param[in] g Un pointeur vers le jeu pour lequel on veut afficher ces
 * informations.
 *
 * @param[in] f Un pointeur vers le flux où afficher.
 *
 */

void print_history(const game *g, FILE *f);

void assemble_game(const game *g, FILE *file);
/**
 * @brief Sauvegarde un jeu dans un fichier.
 *
 * @details La fonction ::save_game() doit sauvegarder un jeu dans un fichier
 * sous le même format que celui lu par la fonction ::read_game(). La fonction
 * devra donc écrire d'abord trois lignes de la forme suivante dans le fichier,
 * dans cet ordre :
 *
 * ```
 * colors:   <ncols>
 * stacks:   <ns>
 * capacity: <cap>
 * ```
 *
 * La fonction sauvegarde ensuite le «dessin» du jeu, sous la forme
 * décrite dans la documentation de la fonction ::read_game().
 *
 * Enfin, après cela, la fonction doit sauvegarder l'historique sous la forme
 * affichée par la fonction ::print_undo_redo().
 *
 * @remark
 * - On demande que cette fonction présente le jeu **en colonnes**, comme il
 *   serait dessiné.
 *
 * - Le jeu produit doit pouvoir être relu par la fonction ::read_game().
 *
 * - Les numéros de pile penvent apparaître (ou non), sous le jeu, alignés avec
 *   les colonnes.
 *
 * - Les cases vides sont représentées par la valeur ::FREE_SLOT.
 *
 * - Vous pouvez afficher après l'historique d'autres informations qui vous
 *   paraissent utiles pour mettre au point le programme.
 *
 * @note Cette fonction et la fonction ::read_game() se ressemblent beaucoup. Il
 * faut éviter la duplication de code en écrivant une fonction qui sera utilisée
 * par les deux.
 *
 * @param[in] g Un pointeur vers le jeu à sauver.
 *
 * @param[in] filename Le nom du fichier dans lequel sauver le jeu.
 *
 * @return `true` si le jeu a pu être sauvegardé, `false` sinon.
 *
 * @sa read_game(), print_game(), print_undo_redo().
 */

bool save_game(const game *g, const char *filename);

/**
 * @brief Affiche un jeu sur la sortie standard.
 *
 * @details La fonction ::print_game() affiche un jeu sur la sortie standard
 * sous le même format que la fonction ::save_game(). Elle affiche ainsi
 * l'état du jeu et sa liste de coups à défaire et à refaire.
 *
 * @param[in] g Un pointeur vers le jeu à afficher.
 *
 * @note Cette fonction et la fonction ::save_game() se ressemblent beaucoup.
 * Il faut éviter la duplication de code en écrivant une fonction qui sera
 * utilisée par les deux.
 *
 * @sa save_game().
 */

void print_game(const game *g);

#endif // PRINT_H_
