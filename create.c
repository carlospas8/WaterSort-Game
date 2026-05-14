#include "create.h"

#include <stdio.h>

#include "alloc.h"

game* new_game(short colors, short free_stacks, short capacity)
{
  if (parameters_in_bounds(colors, free_stacks, capacity) == false) {  // vérification des paramètres
    return NULL;
  }
  game* g;
  MALLOC(g, 1);  // allocation du game
  CHECK_NULL(1, g, "Game");
  g->colors = colors;
  g->stacks = colors + free_stacks;
  g->capacity = capacity;
  g->refcount = 1;
  MALLOC(g->board, g->stacks);           // allocation des piles du jeu
  for (int i = 0; i < g->stacks; i++) {  // pour chaque pile
    MALLOC(g->board[i], g->capacity);    // on alloue capacity cases
    CHECK_NULL(1, g->board[i], "Case pile");
  }
  MALLOC(g->first_free, g->stacks);  // allocation tableau first free
  MALLOC(g->history, 1);             // allocation historique
  CHECK_NULL(2, g->board, "Board", g->first_free, "First free");
  MALLOC(g->history->array, HISTORY_INITIAL_CAPACITY);  // allocation tableau des mouvements de l'historique
  CHECK_NULL(1, g->history->array, "Array");
  g->history->capacity = HISTORY_INITIAL_CAPACITY;
  g->history->length = 0;
  g->history->num_moves = 0;
  return g;
}

void free_game(game* g)
{
  if (g == NULL) {
    return;
  }

  // On décrémente le compteur de références
  g->refcount--;

  // Si le compteur de références atteint 0, libère la mémoire
  if (g->refcount == 0) {
    // On libère la mémoire des tableaux dynamiques de la structure game
    for (int i = 0; i < g->stacks; i++) {
      free(g->board[i]);
    }
    free(g->history->array);
    free(g->history);
    free(g->board);
    free(g->first_free);

    // Libère la structure game elle-même
    free(g);
  }
}

game* random_game(short colors, short free_stacks, short level, short extra)
{
  game* g = new_game(colors, free_stacks, level + extra);  // Création du jeu
  int tabcompteurs[colors];  // Utile pour respecter le nombre d'apparitions de chaque couleur
  for (int cpt = 0; cpt < colors; cpt++) {
    tabcompteurs[cpt] = 0;  // Initialisation du tabelau
  }
  for (int i = 0; i < colors; i++) {
    for (int c = 0; c < level; c++) {
      int color;
      color = random() % colors;
      while (tabcompteurs[color] >= level) {  // Pour s'assurer qu'on met le bon nombre de fois chaque couleur
        color = random() % colors;
      }
      g->board[i][c] = color;  // On y met la couleur
      tabcompteurs[color]++;
    }
  }
  for (int b = 0; b < g->colors; b++) {  // Il y a colors piles non vides
    g->first_free[b] = level;            // Level correspond au premier indice libre
  }
  for (int j = 0; j < free_stacks; j++) {
    g->first_free[colors + j] = 0;  // À partir de colors les piles sont vides
  }
  if (is_correct(g) == true) {
    return g;
  }
  return NULL;
}

game* read_game(const char* filename)
{
  FILE* file = fopen(filename, "r");  // On ouvre le fichier
  if (file == NULL) {
    return NULL;
  }
  short col, st, cap;
  fscanf(file, "colors: %hd stacks: %hd   capacity: %hd ", &col, &st,
         &cap);                                             // On lit les valeurs de colors, stacks et capacity
  if (parameters_in_bounds(col, st - col, cap) == false) {  // Vérification des paramètres
    return NULL;
  }
  game* g = new_game(col, st - col, cap);  // Création du jeu avec les paramètres fournis
  short color;
  for (int i = 1; i <= cap; i++) {
    for (int j = 0; j < st; j++) {
      if (fscanf(file, "%hd", &color) == 1) {
        if (color != -1) {
          g->board[j][cap - i] = color;  // On y met la couleur
          if (i == 1) {
            g->first_free[j] = cap;  // On donne la valeur de first_free
          }
        } else {
          g->first_free[j] = cap - i;
          g->board[j][cap - i] = FREE_SLOT;  // Pas de couleur, case vide
        }
      }
    }
  }
  if (is_correct(g) == false) {
    return NULL;
  }

  return g;
}

game* duplicate_game(const game* src)
{
  short colors = src->colors;
  short stacks = src->stacks;
  short capacity = src->capacity;
  game* g = new_game(colors, stacks - colors, capacity);  // Création du jeu à dupliquer avec les bons paramètres
  for (int i = 0; i < g->stacks; i++) {
    for (int j = 0; j < g->capacity; j++) {
      g->board[i][j] = src->board[i][j];  // Recopie des couleurs
    }
  }
  for (int x = 0; x < g->stacks; x++) {
    g->first_free[x] = src->first_free[x];  // Recopie des valeurs de first_free
  }

  REALLOC(g->history->array, src->history->capacity);  // Nécessaire pour le remplissage de l'historique
  g->history->capacity = src->history->capacity;

  for (int y = 0; y < src->history->length; y++) {  // Remplissage de l'historique
    g->history->array[y].from = src->history->array[y].from;
    g->history->array[y].to = src->history->array[y].to;
    g->history->array[y].how_many = src->history->array[y].how_many;
  }
  g->history->num_moves = src->history->num_moves;  // Recopie des données de l'historique
  g->history->length = src->history->length;

  g->refcount = src->refcount;

  return g;
}
