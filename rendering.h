#ifndef GRAPHIC_H_
#define GRAPHIC_H_

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "game.h"
#include "init_graphic.h"

// #include <SDL2/SDL_mixer.h> // pas de son au CREMI :(

#define SELECTED_MESSAGE "Pile sélectionnée : %hd (ESC pour annuler)."
#define ILLEGAL_MESSAGE "Mouvement illégal (de %hd à %hd)."
#define LOADED_MESSAGE "Fichier chargé."
#define GENERATED_MESSAGE "Jeu généré."
#define SAVED_MESSAGE "Fichier sauvegardé."
#define SORTED_MESSAGE "Jeu trié !"
#define WIN_MESSAGE "Gagné !"

#define COLOR(g, s, h) (GAME_COLORS[(g)->board[s][h]])

enum flags {QUIT, HELP, ILLEGAL, SORTED, TEXTINPUT_MODE,
            LOAD, LOADED, SAVE, SAVED, GENERATE, GENERATED,
            INVALID_GAME, INVALID_PARAMETERS, WIN, NB_FLAGS};

extern bool flags[NB_FLAGS];

void render_stack_border(SDL_Rect *r);

void render_text(char *s, int xoff, int yoff, SDL_Color color, TTF_Font *font);

void render_text_info_zone(game *g, char *s, int delta);

void render_num_moves(game *g);

void render_stack_labels(game *g, short stack, SDL_Color color);

SDL_Rect stack_border(game *g, short stack);

void render_single_stack(game *g, short stack);

void render_stacks(game *g);

void render_game(game *g);

#endif // GRAPHIC_H_
