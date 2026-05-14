#ifndef TEXTBUF_H_
#define TEXTBUF_H_

#include <stdlib.h>
#include <string.h>
#include "alloc.h"
#include "tools.h"

typedef struct {
  char *content;
  size_t capacity;
  size_t length;
} text_buffer;

/* /Users/mz/Enseignement/23-24/C/Projet/Correction/textbuf.c */
void expand_text_buffer(text_buffer *text, size_t increment);

void append_to_text_buffer(text_buffer *text, char *suffix);

void remove_char(text_buffer *text);

#endif // TEXTBUF_H_
