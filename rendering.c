#include "rendering.h"

SDL_Color GAME_COLORS[MAX_COLORS] = {
  {250, 25,  115, 255 }, {66,  212, 254, 255 }, {255, 255, 55,  255}, {60,  180, 75,  255 },
  {245, 130, 49,  255 }, {0,   0,   117, 255 }, {255, 255, 255, 255}, {210, 180, 245, 255 },
  {170, 255, 195, 255 }, {67,  99,  216, 255 }, {250, 40,  240, 255}, {70,  153, 144, 255 },
  {100, 0,   80,  255 }, {100, 100, 100, 255 }, {134, 49,  46,  255}, {255, 216, 177, 255 },
  {128, 128, 0,   255 }, {250, 190, 212, 255 }, {191, 239, 69,  255}, {255, 250, 200, 255 },
  {190, 10,  10,  255 }
};

short from = -1, to = -1, illegal_from, illegal_to;

bool flags[NB_FLAGS];

void render_stack_border(SDL_Rect *r) {
  SDL_SetRenderDrawColor(renderer, COLOR_TUPLE(WHITE));

  SDL_RenderDrawLine(renderer, r->x, TOP_OFFSET, r->x + r->w, TOP_OFFSET);
  SDL_RenderDrawLine(renderer, r->x, TOP_OFFSET, r->x, r->y + r->h);
  SDL_RenderDrawLine(renderer, r->x + r->w, TOP_OFFSET, r->x + r->w,
                     r->y + r->h);
  SDL_RenderDrawLine(renderer, r->x, r->y + r->h, r->x + r->w, r->y + r->h);
}

void render_text(char *s, int xoff, int yoff, SDL_Color color, TTF_Font *font) {
  CHECK_NULL(1, s, "Message");

  if (strlen(s) == 0)
    return;

  SDL_Surface *surface_msg = TTF_RenderUTF8_Solid(font, s, color);
  SDL_Texture *msg         =
    SDL_CreateTextureFromSurface(renderer, surface_msg);

  SDL_Rect msg_rect = (SDL_Rect) {
    .x = xoff,
    .y = yoff,
    .w = surface_msg->w,
    .h = surface_msg->h
  };

  SDL_RenderCopy(renderer, msg, NULL, &msg_rect);

  SDL_FreeSurface(surface_msg);
  SDL_DestroyTexture(msg);
}

void render_text_info_zone(game *g, char *s, int delta) {
  render_text(s, LEFT_OFFSET,
              TOP_OFFSET + (g->capacity + 3 + delta) * SQUARE_SIZE, WHITE,
              Sans24);
}

void render_num_moves(game *g) {
  char s[] = "%d coups joués.";
  char buf[strlen(s) + 1 + MAX_DECIMAL_SIZE(short)];
  sprintf(buf, s, g->history->num_moves);
  render_text(buf, LEFT_OFFSET, TOP_OFFSET + (g->capacity + 2) * SQUARE_SIZE,
              WHITE, Sans24);
}

void render_stack_labels(game *g, short stack, SDL_Color color) {
  CHECK_NULL(1, g, "Game");

  if (!(stack < g->stacks && stack >= 0))
    FATAL("Stack number %d is not valid\n", stack);

  char s[MAX_DECIMAL_SIZE(short) + 1] = {0};
  sprintf(s, "%d", stack + 1);
  int delta                           = stack < 9 ? 1 : 0;

  render_text(s,
              LEFT_OFFSET + 2 * stack * SQUARE_SIZE + delta * SQUARE_SIZE / 4,
              TOP_OFFSET + (g->capacity) * SQUARE_SIZE, color, Sans24);
}

SDL_Rect stack_border(game *g, short stack) {
  return (SDL_Rect) {
           .x = LEFT_OFFSET + 2 * stack * SQUARE_SIZE,
           .y = TOP_OFFSET,
           .w = SQUARE_SIZE,
           .h = SQUARE_SIZE * g->capacity
  };
}

void render_single_stack(game *g, short stack) {
  for (short height = g->capacity - 1; height >= 0; height--) {
    if (height < g->first_free[stack])
      SDL_SetRenderDrawColor(renderer, COLOR_TUPLE(COLOR(g, stack, height)));
    else {
      SDL_SetRenderDrawColor(renderer, COLOR_TUPLE(BLACK));   // empty cells:
                                                              // black
    }
    SDL_Rect rect = (SDL_Rect) {
      .x = LEFT_OFFSET + 2 * stack * SQUARE_SIZE,
      .y = TOP_OFFSET + (g->capacity - height - 1) * SQUARE_SIZE,
      .w = SQUARE_SIZE,
      .h = SQUARE_SIZE
    };
    SDL_RenderFillRect(renderer, &rect);
  }
}

void render_stacks(game *g) {
  // Stacks
  for (short stack = 0; stack < g->stacks; stack++) {
    render_single_stack(g, stack);
    SDL_Rect rect = stack_border(g, stack);
    render_stack_border(&rect);
    render_stack_labels(g, stack, WHITE);
  }
}

void render_game(game *g) {
  CHECK_NULL(1, g, "Game");

  render_stacks(g);

  // Info on current move or key pressed
  if (flags[INVALID_GAME])
    render_text_info_zone(g, "Fichier de jeu invalide.", 1);
  else if (flags[INVALID_PARAMETERS])
    render_text_info_zone(g, "Paramètres du jeu invalides.", 1);
  else if (flags[TEXTINPUT_MODE]) {
    if (flags[SAVE]) {
      render_text_info_zone(g, "Fichier de jeu où sauvegarder :", 1);
      render_text_info_zone(g, textinput.content, 2);
    }
    else if (flags[LOAD]) {
      render_text_info_zone(g, "Fichier de jeu à charger :", 1);
      render_text_info_zone(g, textinput.content, 2);
    }
    else if (flags[GENERATE]) {
      render_text_info_zone(g,
                            "Couleurs, piles libres, remplissage initial, hauteur extra ?",
                            1);
      render_text_info_zone(g,
                            "(entrez ces 4 entiers séparés par des espaces) :",
                            2);
      render_text_info_zone(g, textinput.content, 3);
    }
  }
  else {
    if (from != -1) {
      char s[MAX_DECIMAL_SIZE(short) + strlen(SELECTED_MESSAGE) + 1];
      sprintf(s, SELECTED_MESSAGE, from + 1);
      render_text_info_zone(g, s, 0);
    }

    if (flags[ILLEGAL]) {
      char s[2 * MAX_DECIMAL_SIZE(short) + strlen(ILLEGAL_MESSAGE) + 1];
      sprintf(s, ILLEGAL_MESSAGE, illegal_from + 1, illegal_to + 1);
      render_text_info_zone(g, s, 0);
    }

    if (flags[SORTED])
      render_text_info_zone(g, SORTED_MESSAGE, 1);

    if (flags[SAVED])
      render_text_info_zone(g, SAVED_MESSAGE, 1);

    if (flags[LOADED])
      render_text_info_zone(g, LOADED_MESSAGE, 1);

    if (flags[GENERATED])
      render_text_info_zone(g, GENERATED_MESSAGE, 1);

    if (flags[HELP]) {
      char *s1 = "  (a)ffiche - (l)it - (e)nregistre - (g)énère";
      char *s2 = "  (u)ndo - (r)edo - (t)rie - (m)ouvements";
      char *s3 = "  (h)elp - (q)uitte - (ESC) annule";
      char *s4 = "  (d)fs - (b)fs";
      render_text_info_zone(g, s1, 1);
      render_text_info_zone(g, s2, 2);
      render_text_info_zone(g, s3, 3);
      render_text_info_zone(g, s4, 4);
    }

    if (flags[WIN])
      render_text_info_zone(g, WIN_MESSAGE, 0);
  }

  render_num_moves(g);
}
