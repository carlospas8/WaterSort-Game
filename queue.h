/**********************************************/
/**********************************************/
/** Implémentation des tuyaux par deux piles **/
/**********************************************/
/**********************************************/

#ifndef DEQUEUESTACK_H_
#define DEQUEUESTACK_H_

#include <stdbool.h>

/* Choix d'une implémentation des piles */
#include "stack.h"
// #include "extstack.h"


/**********************/
/* Définition du type */
/**********************/

typedef struct {
    p_stack leftstack; // Pile gauche
    p_stack rightstack; // Pile droite
    p_stack auxstack; // Pile auxiliaire
    // La taille n'est pas nécessaire, on peut la récupérer à partir des piles
} dequeue;

typedef dequeue* p_dequeue; // on manipule des pointeurs sur des tuyaux

/***********************/
/* Fonction auxiliaire */
/***********************/
void balanced_transfer(p_stack p1,p_stack p2,p_stack p3);
// Les piles p2 et p3 sont supposées vides.
// La fonction doit transferer la moitié inférieure de p1
// dans p3 en l'inversant (la valeur en bas de p1 doit se
// retrouver au sommet de p3). La pile p2 servira de pile
// auxiliaire pour le calcul.

/************************/
/* Fonctions primitives */
/************************/

/* Création */
p_dequeue create_dequeue(void);
	
/* Suppression */
void delete_dequeue (p_dequeue);
	
/* Taille */
int getsize_dequeue(p_dequeue p);
	
/* Test du vide */
bool isempty_dequeue(p_dequeue);
	
/*  Insérer */
void leftinsert(game*,p_dequeue);
void rightinsert(game*,p_dequeue);
	
/* Lecture */
game* leftread(p_dequeue,int i);
// Lit la ième valeur en partant de la gauche (la première à gauche a pour indice 0)
game* rightread(p_dequeue,int i);
// Lit la ième valeur en partant de la droite (la première à droite a pour indice 0)
	
/* Retirer */
game* leftpull (p_dequeue);
game* rightpull (p_dequeue);
// Ces deux primitives doivent utiliser la fonction "balanced_transfer" au bon-moment.
	


#endif // DEQUEUESTACK_H_