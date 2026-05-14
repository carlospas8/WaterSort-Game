#include "print.h"

void print_undo_redo(const game* g, FILE* f)
{
  fprintf(f, "\nHistory lenght: %hu\n", g->history->length);  // on affiche les paramètres de l'historique
  fprintf(f, "History capacity: %hu\n", g->history->capacity);
  fprintf(f, "Number of moves: %hu\n", g->history->num_moves);
  fprintf(f, "Moves to undo: ");
  for (int i = g->history->num_moves - 1; i >= 0; i = i - 1) {  // affichage de la liste des coups à défaire
    fprintf(f, "%d -> %d (%d); ", g->history->array[i].to + 1, g->history->array[i].from + 1,
            g->history->array[i].how_many);
  }
  fprintf(f, "\nMoves to redo: ");  // affichage de la liste des coups à refaire
  for (int j = g->history->length - 1; j >= g->history->num_moves; j = j - 1) {
    fprintf(f, "%d -> %d; ", g->history->array[j].to + 1, g->history->array[j].from + 1);
  }
}

void print_history(const game* g, FILE* f)
{
  fprintf(f, "\nHistory lenght: %hu\n", g->history->length);    // affichage de la taille
  fprintf(f, "History capacity: %hu\n", g->history->capacity);  // affichage de la capacité
  fprintf(f, "Number of moves: %hu\n", g->history->num_moves);  // affichage du nombre de mouvements
  fprintf(f, "History:\n");
  for (int i = 0; i < g->history->num_moves; i++) {  // affichage des coups qui y sont
    fprintf(f, "  %d: %d -> %d\n", i + 1, g->history->array[i].to + 1, g->history->array[i].from + 1);
  }
}

void assemble_game(const game* g, FILE* file)
{
  fprintf(file, "colors: %hu\n", g->colors);
  fprintf(file, "stacks: %hu\n", g->stacks);
  fprintf(file, "capacity: %hu\n", g->capacity);
  for (int i = 1; i <= g->capacity; i++) {
    for (int j = 0; j < g->stacks; j++) {
      if (g->board[j][g->capacity - i] == 255) {
        short v = -1;  // pour le cas de FREE_SLOT
        fprintf(file, "%hd ", v);
      } else {
        fprintf(file, "%hd ", g->board[j][g->capacity - i]);  // on affiche la couleur
      }
    }
    fprintf(file, "\n");
  }
  print_undo_redo(g, file);  // on affiche les coups à défaire et à refaire
}

bool save_game(const game* g, const char* filename)
{
  if (g != NULL && filename != NULL) {
    FILE* f = fopen(filename, "w+");
    assemble_game(g, f);  // on écrit le jeu à l'intérieur
    return true;
  } else {
    return false;
  }
}

void print_game(const game* g)
{
  if (g != NULL) {
    assemble_game(g, stdout);
  }
}
