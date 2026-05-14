/**
 * @file moves.h
 * @brief Fonctions de gestion des mouvements.
 */

#ifndef MOVES_H_
#define MOVES_H_

#include <stdbool.h>

#include "game.h"
#include "print.h"

/**
 * @brief La fonction ::is_legal_move() renvoie `true` si le mouvement est légal
 * (c'est-à-dire, s'il est possible selon les règles du jeu), `false` sinon.
 *moves[cpt] = move;
          cpt = cpt + 1;
 * @param[in] g Un pointeur vers le jeu.
 *
 * @param[in] m Un pointeur vers le mouvement à tester.
 *
 * @return `true` si le mouvement est légal, `false` sinon.
 */

int is_legal_move(const game* g, const move* m);

/**
 * @brief La fonction ::get_legal_moves() renvoie le nombre de mouvements
 * légaux dans le jeu pointé par @p g et les stocke dans le tableau @p moves.
 *
 * @attention Le tableau @p moves n'est pas alloué par la fonction
 * ::get_legal_moves(), mais par la fonction appelante. La fonction appelante
 * doit donc s'assurer qu'il est assez grand pour contenir tous les mouvements
 * possibles.
 *
 * @param[in] g Un pointeur vers le jeu.
 *
 * @param[in,out] moves Un tableau de mouvements, supposé assez grand pour
 * stocker tous les mouvements légaux.
 *
 * @return Le nombre de mouvements légaux trouvés.
 */

int get_legal_moves(const game* g, move* moves);

/**
 * @brief La fonction ::print_legal_moves() affiche sur la sortie standard les
 * mouvements possibles dans le jeu pointé par son paramètre. Les mouvements
 * doivent être affichés dans l'ordre lexicographique :
 *
 * - d'abord les mouvements partant de la pile 1, puis ceux de la pile 2, etc.
 *
 * - pour chaque pile de départ, les mouvements doivent être affichés dans
 * l'ordre croissant des piles d'arrivée.
 *
 * @note Les numéros des piles doivent être affichés comme leur indice **+ 1**.
 * En effet, il est préférable d'avoir la même présentation que dans l'interface
 * graphique. Or, les indices du tableau \link ::game::board board\endlink
 * partent de 0, mais dans l'interface graphique, les piles sont présentées avec
 * des numéros partant de la valeur 1.
 *
 * **Exemple d'affichage :**\n
 *
 *  Sur le jeu suivant:
 *  \image html moves.png
 *  \image latex moves.png "Un jeu" width=10cm
 *
 * la fonction doit afficher les coups suivants :
 * ```
 * 4 legal moves:
 *      1 -> 10
 *      3 -> 10
 *      8 -> 7
 *      9 -> 10
 * ```
 *
 * @param[in] g Un pointeur sur le jeu pour lequel on veut afficher les
 * mouvements possibles.
 */

void print_legal_moves(const game* g);

/**
 * @brief La fonction ::perform_move() effectue un mouvement.
 *
 * @details La fonction ::perform_move() :
 *
 * - Vérifie que le mouvement pointé par son second paramètre @p m est légal
 *   dans le jeu pointé par son premier paramètre @p g, c'est-à-dire qu'il est
 *   possible selon les règles du jeu. Si ce n'est pas le cas, la fonction
 *
 *   - affiche un message d'erreur, ainsi que jeu et les mouvements possibles.
 *
 *   - rend la main à la fonction appelante sans modifier le jeu pointé par
 *     @p g.
 *
 * - Si le mouvement est possible, elle modifie le jeu pointé par @p g pour
 *   effectuer le mouvement, en mettant à jour toutes les structures concernant
 *   le jeu (y compris l'historique \link ::game::history history\endlink).
 *
 * @param[in,out] g Un pointeur vers le jeu dans lequel effectuer le mouvement.
 *
 * @param[in] m Un pointeur vers le mouvement à effectuer.
 */

void perform_move(game* g, move* m);

/**
 * @brief La fonction ::undo_last_move() annule le dernier mouvement effectué.
 *
 * @details La fonction ::undo_last_move() vérifie qu'il y a dans l'historique
 * au moins un mouvement pouvant être défait.
 *
 * - Si ne n'est pas le cas, elle affiche un message et renvoie `false`.
 *
 * - Si c'est le cas, elle met à jour le jeu pointé par @p g en effectuant le
 * mouvement arrière (de type ::backmove) qui, dans l'historique, est celui
 * devant être annulé. Elle renvoie ensuite `true`.
 *
 * @param[in,out] g Un pointeur vers le jeu dans lequel annuler un mouvement.
 *
 * @return `true` si un mouvement a pu être annulé, `false` sinon.
 */

bool undo_last_move(game* g);

/**
 * @brief La fonction ::redo_next_move() refait le dernier mouvement annulé.
 *
 * @details La fonction ::redo_next_move() vérifie qu'il y a dans l'historique
 * au moins un mouvement pouvant être refait (c'est-à-dire, qui vient d'être
 * annulé).
 *
 * - Si ne n'est pas le cas, elle affiche un message et renvoie `false`.
 *
 * - Si c'est le cas, elle met à jour le jeu pointé par @p g en effectuant le
 *   mouvement inverse du ::backmove de l'historique correspondant au mouvement
 *   à refaire. Elle renvoie ensuite `true`.
 *
 * @param[in,out] g Un pointeur vers le jeu dans lequel refaire le dernier
 * mouvement annulé.
 *
 * @return `true` si un mouvement a pu être refait, `false` sinon.
 */

bool redo_next_move(game* g);

#endif  // MOVES_H_
