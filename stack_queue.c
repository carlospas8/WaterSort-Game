#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "alloc.h"
#include "check.h"
#include "create.h"
#include "moves.h"
#include "print.h"
#include "queue.h"
#include "solver.h"
#include "sort.h"
#include "stack.h"

/* L'implémentation utilisée est tirée du TP01 du cours d'ALgorithmique des Structures de Données de Thomas Place */

/*************************/
/* Fonctions auxiliaires */
/*************************/
void grow_stack(p_stack p)
{
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  REALLOC(p->array, p->size_array * 2);
  p->size_array = p->size_array * 2;
  if (p->array == NULL) {
    exit(EXIT_FAILURE);
  }
}

void shrink_stack(p_stack p)
{
  p->size_array = p->size_array / 2;
  REALLOC(p->array, p->size_array);
  if (p->array == NULL) {
    exit(EXIT_FAILURE);
  }
}

/************************/
/* Fonctions primitives */
/************************/

/* Création */
p_stack create_stack(void)
{
  p_stack p;
  MALLOC(p, 1);
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  MALLOC(p->array, 1);
  if (p->array == NULL) {
    exit(EXIT_FAILURE);
  }
  p->size_array = 1;
  p->size_stack = 0;
  return p;
}

/* Suppression */
void delete_stack(p_stack p)
{
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  free(p->array);
  free(p);
}

/* Test du vide */
bool isempty_stack(p_stack p)
{
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  if (p->size_stack == 0) {
    return true;
  }
  return false;
}

/* Taille*/
int size_stack(p_stack p)
{
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  return p->size_stack;
}

/*  Dépiler */
game* pop(p_stack p)
{
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  if (p->size_stack < p->size_array / 2) {
    shrink_stack(p);
  }
  game* res = p->array[p->size_stack - 1];
  p->size_stack += -1;
  return res;
}

/* Empiler */
void push(game* val, p_stack p)
{
  if (p == NULL || p->array == NULL) {
    exit(EXIT_FAILURE);
  }
  p->size_stack++;
  if (p->size_stack >= p->size_array) {
    grow_stack(p);
  }
  p->array[p->size_stack - 1] = val;
}

/* L'implémentation utilisée est tirée du TP02 du cours d'ALgorithmique des Structures de Données de Thomas Place. IL
 * s'agit d'une implémentation des tuyaux avec deux piles, cependant nous avons l'utiliser commme s'il s'agissait d'une
 * file */

/***********************/
/* Fonction auxiliaire */
/***********************/

void balanced_transfer(p_stack p1, p_stack paux, p_stack p2)
{
  int n = size_stack(p1);
  for (int i = 0; i < n / 2; i++) {
    push(pop(p1), paux);
  }
  for (int i = 0; !isempty_stack(p1); i++) {
    push(pop(p1), p2);
  }
  for (int i = 0; !isempty_stack(paux); i++) {
    push(pop(paux), p1);
  }
  return;
}

/************************/
/* Fonctions primitives */
/************************/

/* Création */
p_dequeue create_dequeue(void)
{
  p_dequeue p;
  MALLOC(p, 1);
  p->auxstack = create_stack();
  p->leftstack = create_stack();
  p->rightstack = create_stack();
  return p;
}

/* Suppression */
void delete_dequeue(p_dequeue p)
{
  delete_stack(p->auxstack);
  delete_stack(p->leftstack);
  delete_stack(p->rightstack);
  free(p);
  return;
}

/* Test du vide */
bool isempty_dequeue(p_dequeue p)
{
  if (getsize_dequeue(p) == 0) {
    return true;
  }
  return false;
}

/* Taille */
int getsize_dequeue(p_dequeue p) { return size_stack(p->leftstack) + size_stack(p->rightstack); }

/*  Insérer */
void leftinsert(game* val, p_dequeue p)
{
  push(val, p->leftstack);
  return;
}

void rightinsert(game* val, p_dequeue p)
{
  push(val, p->rightstack);
  return;
}

/* Retirer */
game* leftpull(p_dequeue p)
{
  if (isempty_stack(p->leftstack)) {
    balanced_transfer(p->rightstack, p->auxstack, p->leftstack);
  }
  return pop(p->leftstack);
}
game* rightpull(p_dequeue p)
{
  if (isempty_stack(p->rightstack)) {
    balanced_transfer(p->leftstack, p->auxstack, p->rightstack);
  }
  return pop(p->rightstack);
}
