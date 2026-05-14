#include "check.h"

#include <stdio.h>
#include <stdlib.h>

#include "error.h"

bool parameters_in_bounds(short colors, short free_stacks, short capacity)
{
  if (colors < MIN_COLORS || colors > MAX_COLORS) {  // On check les couleurs
    return false;
  }
  if (free_stacks < MIN_FREE_STACKS || free_stacks > colors) {  // On check les piles libres
    return false;
  }
  for (int i = 0; i < colors + free_stacks; i++) {
    if (capacity < MIN_CAPACITY) {  // On check la capacité
      return false;
    }
  }
  return true;
}

bool is_correct(const game* g)
{
  int tabcouleurs[g->colors];  // On crée un tableau qui va compter combien de fois apparaît chaque couleur
  for (int i = 0; i < g->colors; i++) {
    tabcouleurs[i] = 0;  // Initialisation du tableau
  }

  // Passe les tests
  if (parameters_in_bounds(g->colors, g->stacks - g->colors, g->capacity) == false) {
    return false;
  }

  // Les couleurs ont toutes des valeurs valides dans first_free
  for (int i = 0; i < g->stacks; i++) {
    if (g->first_free[i] > g->capacity) {
      return false;
    }
  }
  // Pas de couleurs invalides
  for (int i = 0; i < g->stacks; i++) {
    for (int j = 0; j < g->first_free[i]; j++) {
      if (g->board[i][j] >= g->colors) {
        return false;  // Si une des couleurs n'est pas valide on renvoie faux
      }
      tabcouleurs[g->board[i][j]] += 1;  // On incrémente le tableau si la couleur est valide
    }
  }

  // Toutes les couleurs apparaissent le même nombre de fois
  // et aucune couleur supérieur à la capacité du jeu
  for (int i = 0; i < g->colors - 1; i++) {
    if (tabcouleurs[i] != tabcouleurs[i + 1] || tabcouleurs[i] > g->capacity) {
      return false;
    }
  }

  return true;
}

bool is_won(const game* g)
{
  for (int i = 0; i < g->stacks - 1; i++) {
    for (int j = i + 1; j < g->stacks; j++) {
      if (g->first_free[i] != 0 && g->first_free[j] != 0 && g->board[i][0] == g->board[j][0]) {
        return false;
      }
    }
  }
  for (int i = 0; i < g->stacks; i++) {
    for (int j = 0; j < g->first_free[i] - 1; j++) {
      if (g->board[i][j] != g->board[i][j + 1]) {
        return false;
      }
    }
  }
  return true;
}