#include "controller.h"

clock_t start, end;

void reset_flags(void) {
  for (int i = 0; i < NB_FLAGS; i++)
    flags[i] = false;
}

void set_single_flag(enum flags f) {
  for (enum flags i = 0; i < NB_FLAGS; i++)
    flags[i] = (i == f);
}

void event_loop(game *g) {
  SDL_Event event;

  while (!flags[QUIT]) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        set_single_flag(QUIT);
        break;
      }

      // Read file name.
      if (flags[TEXTINPUT_MODE])
        switch (event.type) {
        case SDL_TEXTINPUT:
          append_to_text_buffer(&textinput, event.text.text);
          break;

        case SDL_KEYDOWN:
          switch (event.key.keysym.sym) {
          case SDLK_BACKSPACE:
            if (textinput.length > 0)
              remove_char(&textinput);
            break;

          case SDLK_RETURN:
          case SDLK_KP_ENTER:
            if (flags[GENERATE]) {
              short colors, free_stacks, capacity, extra;
              int read = sscanf(textinput.content, "%hd %hd %hd %hd",
                                &colors, &free_stacks, &capacity, &extra);
              if (read != 4 || extra < 0 ||
                  !parameters_in_bounds(colors, free_stacks, capacity))
                set_single_flag(INVALID_PARAMETERS);
              else {
                game *g_new = random_game(colors, free_stacks, capacity,
                                          extra);
                if (g_new == NULL)
                  set_single_flag(INVALID_PARAMETERS);

                else {
                  free_game(g);
                  g = g_new;
                  reset_flags();
                  set_window_dimensions(g->stacks, g->capacity, &screen_width, &screen_height);
                  SDL_SetWindowSize(window, screen_width, screen_height);
                  set_single_flag(GENERATED);
                }
              }
              textinput.content[0] = '\0';
              textinput.length     = 0;
              break;
            }
            if (flags[LOAD]) {
              game *g_new = read_game(textinput.content);
              if (g_new == NULL)
                set_single_flag(INVALID_GAME);

              else {
                free_game(g);
                g = g_new;
                reset_flags();
                set_window_dimensions(g->stacks, g->capacity, &screen_width, &screen_height);
                SDL_SetWindowSize(window, screen_width, screen_height);
                set_single_flag(LOADED);
              }
              textinput.content[0] = '\0';
              textinput.length     = 0;
              break;
            }
            if (flags[SAVE]) {
              if (save_game(g, textinput.content))
                set_single_flag(SAVED);
              else
                set_single_flag(INVALID_GAME);
              textinput.content[0] = '\0';
              textinput.length     = 0;
              break;
            }
          default:
            break;
          }
        }

      if (event.type == SDL_KEYUP && !flags[TEXTINPUT_MODE]) {
        switch (event.key.keysym.sym) {
        case SDLK_b:
          reset_flags();
          start = clock();
          bfs(g);
          end   = clock();
          INFO("Time: %.3f", ((double)(end - start)) / CLOCKS_PER_SEC);
          break;

        case SDLK_d:
          reset_flags();
          start = clock();
          dfs(g);
          end   = clock();
          INFO("Time: %.3f", ((double)(end - start)) / CLOCKS_PER_SEC);
          break;

        case SDLK_l:
          set_single_flag(TEXTINPUT_MODE);
          flags[LOAD] = true;
          break;

        case SDLK_g:
          set_single_flag(TEXTINPUT_MODE);
          flags[GENERATE] = true;
          break;

        case SDLK_e:
          set_single_flag(TEXTINPUT_MODE);
          flags[SAVE] = true;
          break;

        case SDLK_ESCAPE:
          from = to = -1;
          reset_flags();
          break;

        case SDLK_a:
          print_game(g);
          break;

        case SDLK_h:
          set_single_flag(HELP);
          break;

        case SDLK_q:
          set_single_flag(QUIT);
          break;

        case SDLK_t:
          if (from != -1)
            break;
          set_single_flag(SORTED);
          sort_game(g);
          break;

        case SDLK_u:
          reset_flags();
          undo_last_move(g);
          break;

        case SDLK_r:
          reset_flags();
          redo_next_move(g);
          break;

        case SDLK_m:
          reset_flags();
          print_legal_moves(g);
          break;

        default:
          break;
        }
        break;
      }

      if (event.type == SDL_MOUSEBUTTONDOWN) {
        if (event.motion.y <= TOP_OFFSET ||
            event.motion.y >= screen_height - BOTTOM_OFFSET
            || event.motion.x <= LEFT_OFFSET ||
            event.motion.x >= screen_width - RIGHT_OFFSET)
          break;

        if (((event.motion.x - LEFT_OFFSET) / SQUARE_SIZE) % 2 == 1)
          break;

        reset_flags();
        // Get stack.
        if (from == -1)
          from = ((event.motion.x - LEFT_OFFSET) / (2 * SQUARE_SIZE));
        else {
          to = ((event.motion.x - LEFT_OFFSET) / (2 * SQUARE_SIZE));
          SDL_RenderPresent(renderer);
          move m = {.from = from, .to = to};
          if (!is_legal_move(g, &m)) {
            set_single_flag(ILLEGAL);
            illegal_from = from;
            illegal_to   = to;
          }
          else
            perform_move(g, &m);
          from = to = -1;
          if (is_won(g))
            set_single_flag(WIN);
        }
      }
    }

    // Loop : clear, render, present, wait
    SDL_SetRenderDrawColor(renderer, COLOR_TUPLE(BLACK));
    SDL_RenderClear(renderer);

    render_game(g);

    SDL_RenderPresent(renderer);
    SDL_Delay(10);
  }
}
