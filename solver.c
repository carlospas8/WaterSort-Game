/**
 * @file solver.c @brief Fonctions relatives à la résolution du jeu.
 * **Fichier à éditer !**
 */
#include "solver.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "alloc.h"
#include "check.h"
#include "queue.h"
#include "sort.h"
#include "stack.h"

static bool estMarque(game* g, game** tab, int ind)
{
  for (int i = 0; i < ind; i++) {         // Marquage avec un tableau
    if (game_equal(g, tab[i]) == true) {  // Si deux jeux sont égaux, g est marqué
      return true;
    }
  }
  return false;
}

static void marque(game* g, game** tab, int* ind)
{
  game* gbis = duplicate_game(g);  // On veut des copies du jeu
  tab[*ind] = gbis;                // On marque le tableau
  *ind = *ind + 1;                 // On incrémente le nombre de jeux marqués
}

void dfs(game* g)
{
  p_stack p = create_stack();  // Pile à utiliser
  game** tab;                  // On déclare un tableau qui va stocker les pointeurs des games marqués
  MALLOC(
      tab,
      g->capacity * g->colors * g->stacks * 50);  // On alloue le tableau qui va stocker les pointeurs des games marqués
  for (int i = 0; i < g->capacity * g->colors * g->stacks * 50; i++) {  // On alloue chaque case de ce tableau
    MALLOC(tab[i], 1);
    tab[i] = NULL;  // Initialisation à NULL
  }
  CHECK_NULL(1, tab, "Erreur avec le tableau de marquage");
  move* m;
  MALLOC(m, g->capacity * g->stacks);  // On alloue un tableau de mouvements assez grand
  push(g, p);
  int ind = 0;         // Indice du tableau des jeux marqués; il est égal au nombre de games stockés dans le tableau
  bool isWon = false;  // Permet de sortir de la boucle
  game* winning_game = NULL;  // Le jeu gagnant
  while (isempty_stack(p) == false && !isWon) {
    game* current_game = pop(p);                // On dépile
    game* gbis = duplicate_game(current_game);  // On veut des copies du jeu
    if (estMarque(gbis, tab, ind) == false) {   // On regarde s'il est marqué
      marque(gbis, tab, &ind);                  // S'il ne l'est pas, on le marque
      int nb_voisins = get_legal_moves(
          gbis, m);  // L'appel à get_legal_moves nous donne le nombre de voisins et stocke les mouvements
      for (int i = 0; i < nb_voisins; i++) {    // Pour chaque voisin
        perform_move(gbis, m + i);              // Faire coup
        if (is_won(gbis)) {                     // Si on a gagné:
          isWon = true;                         // changement de la variable permettant de sortir de la boucle
          winning_game = duplicate_game(gbis);  // on stocke le jeu gagnant
        }
        if (!isWon && !estMarque(gbis, tab, ind)) {  // S'il n'est pas marqué
          push(duplicate_game(gbis), p);             // Je l'empile
        }
        undo_last_move(gbis);  // Je défais le coup pour bien visiter tous les voisins
      }
    }
    free_game(gbis);
  }
  if (winning_game != NULL) {  // On joue les coups gagnants qui sont dans l'historique
    for (int y = 0; y < winning_game->history->length; y++) {
      backmove b = winning_game->history->array[y];
      move mo;
      mo.from = b.from;
      mo.to = b.to;
      perform_move(g, &mo);  // On joue tous les coups
    }
  }
  sort_game(g);
  print_history(winning_game, stdout);

  /* Libération de mémoire */
  for (int i = 0; i < g->capacity * g->stacks; i++) {  // On alloue chaque case de ce tableau
    free(tab[i]);
  }
  while (!isempty_stack(p)) {  // On libère aussi la mémoire des jeux qui sont dans la pile
    free_game(pop(p));
  }
  delete_stack(p);
  free(tab);
  free(m);
  free_game(winning_game);
}

void bfs(game* g)
{
  p_dequeue p = create_dequeue();  // File à utiliser
  game** tab;                      // On déclare un tableau qui va stocker les pointeurs des games marqués
  MALLOC(
      tab,
      g->capacity * g->colors * g->stacks * 50);  // On alloue le tableau qui va stocker les pointeurs des games marqués
  for (int i = 0; i < g->capacity * g->colors * g->stacks * 50; i++) {  // On alloue chaque case de ce tableau
    MALLOC(tab[i], 1);
    tab[i] = NULL;  // Initialisation à NULL
  }
  CHECK_NULL(1, tab, "Erreur avec le tableau de marquage");
  move* m;
  MALLOC(m, g->capacity * g->stacks);  // On alloue un tableau de mouvements assez grand
  leftinsert(g, p);
  int ind = 0;         // Indice du tableau des jeux marqués; il est égal au nombre de games stockés dans le tableau
  bool isWon = false;  // Permet de sortir de la boucle
  game* winning_game = NULL;  // Le jeu gagnant
  while (isempty_dequeue(p) == false && !isWon) {
    game* current_game = rightpull(p);          // Défiler c'est enlever à droite
    game* gbis = duplicate_game(current_game);  // On veut des copies du jeu
    if (estMarque(gbis, tab, ind) == false) {   // On regarde s'il est marqué,
      marque(gbis, tab, &ind);                  // s'il ne l'est pas, on le marque
      int nb_voisins = get_legal_moves(
          gbis, m);  // L'appel à get_legal_moves nous donne le nombre de voisins et stocke les mouvements
      for (int i = 0; i < nb_voisins; i++) {
        perform_move(gbis, m + i);              // Faire le coup
        if (is_won(gbis)) {                     // Si on a gagné:
          isWon = true;                         // changement de la variable permettant de sortir de la boucle
          winning_game = duplicate_game(gbis);  // On stocke le jeu gagnant
        }
        if (!isWon && !estMarque(gbis, tab, ind)) {  // S'il n'est pas marqué,
          leftinsert(duplicate_game(gbis), p);       // je l'enfile (ajouté à gauche)
        }
        undo_last_move(gbis);  // Je défais le coup pour bien visiter tous les voisins
      }
    }
    free_game(gbis);
  }
  if (winning_game != NULL) {  // On joue les coups gagnants qui sont dans l'historique
    for (int y = 0; y < winning_game->history->length; y++) {
      backmove b = winning_game->history->array[y];
      move mo;
      mo.from = b.from;
      mo.to = b.to;
      perform_move(g, &mo);  // On joue tous les coups
    }
  }
  sort_game(g);
  print_history(winning_game, stdout);

  /* Libération de mémoire */
  for (int i = 0; i < g->capacity * g->stacks; i++) {  // On alloue chaque case de ce tableau
    free(tab[i]);
  }
  while (!isempty_dequeue(p)) {  // On libère aussi la mémoire des jeux qui sont dans la pile
    free_game(rightpull(p));
  }
  delete_dequeue(p);
  free(tab);
  free(m);
  free_game(winning_game);
}

/* Ce dexième parcours (bfs) est beaucoup plus efficace en termes de nombre de coups (il le résout toujours avec le
nombre optimal de coups). Cependant il est beaucoup plus lent et donc moins performant en termes de temps. Pour un jeu
aléatoire lancé avec la commande ./projet, il met entre 45 et 220s à trouver une solution avec les essais aue nous avons
faits. Pour le tester il vaut mieux prendre de petites instances ou des jeux un peu en cours*/