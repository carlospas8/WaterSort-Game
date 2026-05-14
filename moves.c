#include "moves.h"

#include <stdio.h>

#include "alloc.h"
#include "create.h"
#include "error.h"

int is_legal_move(const game* g, const move* m)
{
  if (g == NULL || m == NULL) {
    return 0;
  }

  if (m->from == m->to) {  // On ne peut pas aller d'une pile vers elle-même
    return 0;
  }

  // Celui de départ est vide ou celui d'arrivée est plein
  if (g->first_free[m->from] == 0 || g->first_free[m->to] == g->capacity) {
    return 0;
  }

  // Si  les  piles ne sont pas vides et que la couleur d'arrivée et de départ ne coincide pas
  if (g->first_free[m->from] != 0 && g->first_free[m->to] != 0) {
    if (g->board[m->from][g->first_free[m->from] - 1] != g->board[m->to][g->first_free[m->to] - 1]) {
      return 0;
    }
  }
  // Les autres cas sont valides, ils retournent true, ils peuvent avoir lieu
  return 1;
}

int get_legal_moves(const game* g, move* moves)
{
  if (g == NULL || moves == NULL) {
    return false;
  }
  int cpt = 0;
  for (int s = 0; s < g->stacks; s++) {
    if (g->first_free[s] != 0) {  // Si la pile est vide on a pas besoin de la tester
      for (int c = 0; c < g->stacks; c++) {
        move current_move = {s, c};                               // On enregistre le coup
        if (s != c && is_legal_move(g, &current_move) == true) {  // Si le coup est légal on l'enregistre et on
                                                                  // Incrémente le pointeur
          moves[cpt] = current_move;
          cpt = cpt + 1;
        }
      }
    }
  }
  return cpt;  // Nombre total de coups légaux
}

void print_legal_moves(const game* g)
{
  if (is_correct(g) == false) {
    return;
  }
  if (g == NULL) {
    return;
  }
  move* moves;
  MALLOC(moves, g->capacity * g->stacks);
  int nbmoves = get_legal_moves(g, moves);
  printf("%d legal moves:\n", nbmoves);
  for (unsigned char s = 0; s < g->stacks; s++) {
    if (g->first_free[s] != 0) {  // Si la pile est vide on a pas besoin de la tester
      for (unsigned char c = 0; c < g->stacks; c++) {
        move current_move = {s, c};                     // On enregistre le coup
        if (is_legal_move(g, &current_move) == true) {  // Si le coup est légal on l'affiche
          printf("%u -> %u\n ", current_move.from + 1,
                 current_move.to +
                     1);  // +1 car décallage entre l'indice de la pile et la valeur de la pile dans le jeu graphique
        }
      }
    }
  }
}

void perform_move(game* g, move* m)
{
  if (g == NULL || m == NULL) {
    return;
  }
  if (is_legal_move(g, m) == 0) {    // Si le mouvement est illégal
    printf("Mouvement illégal!\n");  // On affiche un message d'erreur
    print_game(g);                   // On affiche le jeu
    print_legal_moves(g);            // On affiche les coups légaux
    return;                          // On rend la main à la fonction appelante sans modifier le jeu pointé par g
  }
  int cpt = 0;                        // Compte la quantité de liquide déplacée
  while (is_legal_move(g, m) == 1) {  // Tant que le mouvement est légal
    cpt = cpt + 1;
    g->board[m->to][g->first_free[m->to]] =
        g->board[m->from][g->first_free[m->from] - 1];          // On met la bonne couleur dans la pile d'arrivée
    g->board[m->from][g->first_free[m->from] - 1] = FREE_SLOT;  // On enlève la couleur de la pile de départ
    g->first_free[m->to] += 1;                                  // On met à jour le first_free de la pile d'arrivée
    g->first_free[m->from] += -1;                               // et celui de la pile de départ
  }
  if (g->history->length >= g->history->capacity) {
    REALLOC(g->history->array, 2 * g->history->capacity);  // Réallocation de l'historique potentiellement nécessaire
    CHECK_NULL(1, g->history->array, "Réallocation array");
    g->history->capacity = 2 * g->history->capacity;
  }

  g->history->array[g->history->num_moves].from = m->from;  // On enregistre les modifications dans l'historique
  g->history->array[g->history->num_moves].to = m->to;      // num_moves est la suivante case libre
  g->history->array[g->history->num_moves].how_many = cpt;
  g->history->num_moves += 1;
  g->history->length = g->history->num_moves;  // Pour se mettre à la bonne place après des undo/redo

  return;
}

bool undo_last_move(game* g)
{
  if (g == NULL) {
    return false;
  }
  if (g->history->num_moves == 0) {
    printf("Pas de mouvements à défaire!\n");
    return false;
  }
  unsigned char p_depart = g->history->array[g->history->num_moves - 1].from;  // On retient la pile de départ
  unsigned char p_arr = g->history->array[g->history->num_moves - 1].to;       // On retient la pile d'arrivée
  int color = g->board[p_arr][g->first_free[p_arr] - 1];                       // On retient la couleur

  for (int i = 0; i < g->history->array[g->history->num_moves - 1].how_many; i++) {
    g->board[p_depart][g->first_free[p_depart]] = color;    // On met la bonne couleur dans la pile d'arrivée
    g->board[p_arr][g->first_free[p_arr] - 1] = FREE_SLOT;  // On enlève la couleur de la pile de départ
    g->first_free[p_depart] += 1;                           // On met à jour le first_free de la pile d'arrivée
    g->first_free[p_arr] += -1;                             // et celui de la pile de départ
  }
  g->history->num_moves += -1;  // Décrémentation des coups joués

  return true;
}

bool redo_next_move(game* g)
{
  if (is_correct(g) == false || g->history->length - g->history->num_moves == 0) {
    printf("Pas de mouvements à refaire!\n");  // S'il n'y a pas de différence
                                               // entre num_moves et length , ça
                                               // veut dire que
    return false;                              // aucun coup ne peut être annulé
  }
  unsigned char p_depart = g->history->array[g->history->num_moves].from;  // On retient la pile de départ
  unsigned char p_arr = g->history->array[g->history->num_moves].to;       // On retient la pile d'arrivée
  int color = g->board[p_depart][g->first_free[p_depart] - 1];             // On retient la couleur

  for (int i = 0; i < g->history->array[g->history->num_moves].how_many; i++) {
    g->board[p_arr][g->first_free[p_arr]] = color;                // On met la bonne couleur dans la pile d'arrivée
    g->board[p_depart][g->first_free[p_depart] - 1] = FREE_SLOT;  // On enlève la couleur de la pile de départ
    g->first_free[p_arr] += 1;                                    // On met à jour le first_free de la pile d'arrivée
    g->first_free[p_depart] += -1;                                // et celui de la pile de départ
  }
  g->history->num_moves += 1;
  return true;
}
