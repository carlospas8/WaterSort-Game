/***********************************************/
/***********************************************/
/** Implémentation des piles par les tableaux **/
/***********************************************/
/***********************************************/

#ifndef STACK_H_
#define STACK_H_

#include <stdbool.h>
#include <stdarg.h>

/***********************/
/* Déclaration du type */
/***********************/

typedef struct {
    int size_array; // La taille totale du tableau alloué en mémoire
    int size_stack; // Le nombre d'éléments dans la pile représentée
    game** array; // Un pointeur vers le tableau contenant des pointeurs vers les valeurs de la pile représentée
} stack;

typedef stack* p_stack; // on manipule des pointeurs sur des piles

/*************************/
/* Fonctions auxiliaires */
/*************************/
void grow_stack(p_stack);
// Double la taille du tableau utilisé dans la représentation

void shrink_stack(p_stack);
// Divise par deux la taille du tableau utilisé dans la représentation
// (on supposera que moins de la moitié des cases sont utilisées pour stocker des valeurs)

/************************/
/* Fonctions primitives */
/************************/

/* Création */
p_stack create_stack(void);

/* Suppression */
void delete_stack (p_stack);

/* Test du vide */
bool isempty_stack(p_stack);

/* Taille */
int size_stack(p_stack p);

/* Lecture */
// int read_stack(p_stack p,int i);
// Lit la ième valeur dans la pile
// Les valeurs sont numérotées en partant de zéro et la valeur d'indice 0 est en bas de la pile.

/*  Dépiler */
game* pop(p_stack p);

/* Empiler */
void push(game* val,p_stack p);

/* Fonction d'affichage d'un nombre arbitraire de piles */
void print_stacks(int h, int nb, ...);
// Cette fonction est déjà écrite
// Utilisation printstacks(h,nb,p1,p2,p3,p5,...)
// h est la hauteur minimale d'affichage (si h est inférieure à la hauteur de plus grande pile, il est replacé par cette hauteur).
// nb est le nombre de piles à afficher.
// p1,p2,p3,p4,p5,... sont les nbs piles à afficher.
// Attention, la fonction est prévues pour afficher des nombres à (au plus) 5 chiffres

#endif // STACK_H_