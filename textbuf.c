#include "textbuf.h"

void expand_text_buffer(text_buffer *text, size_t increment) {
  REALLOC(text->content, text->capacity + increment);
  text->capacity += increment;
}

void append_to_text_buffer(text_buffer *text, char *suffix) {
  size_t increment = strlen(suffix);

  if (text->capacity < strlen(text->content) + increment + 1) {
    size_t new_size = max(increment, 2 * text->capacity);
    expand_text_buffer(text, new_size);
  }

  strncat(text->content, suffix, text->capacity);
  text->length += increment;
}

void remove_char(text_buffer *text) {
  // while (text->length && text->content[text->length - 1] < -64) {
  // text->length--;
  // }
  if (text->length)
    text->length--;
  text->content[text->length] = 0;
}
