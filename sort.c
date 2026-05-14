#include "sort.h"

#include <stdio.h>

#include "alloc.h"

short compare_stacks(const game* g, short s1, short s2)
{
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  if (is_correct(g) == false) {
    exit(EXIT_FAILURE);
  }
  if (g->first_free[s1] < g->first_free[s2]) {  // On compare suivant la hauteur
    return -1;
  }
  if (g->first_free[s1] > g->first_free[s2]) {  // On compare suivant la hauteur
    return 1;
  }
  int nb_zones1 = g->first_free[s1];  // On suppose qu'il y a autant de zones que de cases coloriées
  int nb_zones2 = g->first_free[s2];
  for (int i = 0; i < g->first_free[s1] - 1; i++) {
    if (g->board[s1][i] == g->board[s1][i + 1]) {  // S'il y a deux couleurs succesives égales, il y a une zone en moins
      nb_zones1 += -1;
    }
  }
  for (int i = 0; i < g->first_free[s2] - 1; i++) {
    if (g->board[s2][i] == g->board[s2][i + 1]) {
      nb_zones2 += -1;
    }
  }
  if (nb_zones1 < nb_zones2) {  // On compare suivant le nombre de zones
    return -1;
  }
  if (nb_zones1 > nb_zones2) {  // On compare suivant le nombre de zones
    return 1;
  }
  for (int i = 0; i < g->capacity; i++) {
    if (g->board[s1][i] < g->board[s2][i]) {  // On compare suivant l'ordre lexicographique
      return -1;
    }
    if (g->board[s1][i] > g->board[s2][i]) {
      return 1;
    }
  }
  return 0;
}

void sort_game(game* g)
{
  int tab[g->capacity];

  for (int j = 0; j < g->stacks - 1; j++) {    // On répète pour toutes les piles
    short min = j;                             // Les piles d'avant sont déjà triées
    for (int i = j + 1; i < g->stacks; i++) {  // On cherche la pile la plus petite qu'on garde dans min
      if (compare_stacks(g, i, min) == -1) {
        min = i;
      }
    }
    for (int k = 0; k < g->capacity; k++) {
      tab[k] = g->board[j][k];            // On sauvegarde les couleurs dans tab (équivalent d'une variable temporaire)
      g->board[j][k] = g->board[min][k];  // On échange les couleurs des deux piles
      g->board[min][k] = tab[k];
    }
    int tmp_first_free = g->first_free[j];
    g->first_free[j] = g->first_free[min];  // On échange les valeurs de first_free des deux piles
    g->first_free[min] = tmp_first_free;
    for (int i = 0; i < g->history->length; i++) {
      if (g->history->array[i].from == min) {  // On échange également les apparitions dans l'historique
        g->history->array[i].from = j;
      } else if (g->history->array[i].from == j) {  // On échange également les apparitions dans l'historique
        g->history->array[i].from = min;
      }
      if (g->history->array[i].to == min) {  // On échange également les apparitions dans l'historique
        g->history->array[i].to = j;
      }

      else if (g->history->array[i].to == j) {  // On échange également les apparitions dans l'historique
        g->history->array[i].to = min;
      }
    }
  }
}

bool game_equal(const game* g1, const game* g2)
{
  if (g1 == NULL || g2 == NULL) {
    exit(EXIT_FAILURE);
  }
  game* g1bis = duplicate_game(g1);  // On ne doit pas modifier les jeux pointés par g1 et g2
  game* g2bis = duplicate_game(g2);  // voilà-porquoi on les dupliques,sinon l'appel à sort les modifierait
  sort_game(g1bis);                  // On les ordonne
  sort_game(g2bis);                  // pour éviter des différences à des permutations près

  if (g1->colors != g2->colors || g1->stacks != g2->stacks ||
      g1->capacity != g2->capacity) {  // On vérifie les paramètres
    free_game(g1bis);
    free_game(g2bis);
    return false;
  }

  for (int i = 0; i < g1->stacks; i++) {  // On vérifie si les couleurs sont les mêmes
    for (int j = 0; j < g1->first_free[i]; j++) {
      if (g1bis->board[i][j] != g2bis->board[i][j]) {
        free_game(g1bis);
        free_game(g2bis);
        return false;
      }
    }
  }
  free_game(g1bis);
  free_game(g2bis);
  return true;
}
