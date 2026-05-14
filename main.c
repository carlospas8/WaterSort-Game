#include "main.h"

#define DEFAULT_HEIGHT 4
#define DEFAULT_COLORS 6
#define DEFAULT_FREE 2
#define DEFAULT_EXTRA 0

bool load_mode, generate_mode, save;

int height      = DEFAULT_HEIGHT,
    colors      = DEFAULT_COLORS,
    free_stacks = DEFAULT_FREE,
    extra       = DEFAULT_EXTRA;

char *loaded_filename;

char tmp_filename[] = LEVEL_DIR "/level-XXXXX.sh";

// clang-format off
static struct option long_options[] = {
    {"help"    , no_argument,       NULL, 'H'},
    {"load"    , required_argument, NULL, 'l'},
    {"height"  , required_argument, NULL, 'h'},
    {"colors"  , required_argument, NULL, 'c'},
    {"free"    , required_argument, NULL, 'f'},
    {"extra"   , required_argument, NULL, 'e'},
    {"seed"    , required_argument, NULL, 's'},
    {"save"    , no_argument,       NULL, 'S'},
    //
    {NULL, 0, NULL, 0}};
// clang-format on

int seed = -1;

void usage(char *progname) {
  printf("\nUsage: %s [options]\n\n", progname);
  printf("Options disponibles :\n"
         "\t--help ou -H :"
         "\n\t\tAffiche cette aide.\n"
         "\n"
         "\t--load=<nom de fichier> ou -l <nom de fichier> :"
         "\n\t\tCharge une partie depuis un fichier.\n"
         "\t\tIncompatible avec les options --height, --colors, --free et --extra.\n"
         "\n"
         "\t--height=<entier> ou -h <entier> :"
         "\n\t\tDéfinit la hauteur des piles (au moins 2, par défaut %d).\n"
         "\n"
         "\t--colors=<entier> ou -c <entier> :"
         "\n\t\tDéfinit le nombre de couleurs (entre 2 et %d, par défaut %d).\n"
         "\n"
         "\t--free=<entier> ou -f <entier> :"
         "\n\t\tDéfinit le nombre de piles libres (au moins %d, par défaut %d).\n"
         "\n"
         "\t--extra=<entier> ou -e <entier>:"
         "\n\t\tDéfinit le nombre de cases libres en haut de chaque pile non "
         "vide (par défaut %d).\n"
         "\n"
         "\t--seed=<entier> ou -s <entier> :"
         "\n\t\tDéfinit la graine du générateur aléatoire pour rejouer une "
         "partie.\n\n"
         "\t--save ou -S :"
         "\n\t\tSauvegarde la ligne ayant permis de générer le jeu"
         "\n\t\tdans le répertoire %s.\n"
         "\n",
         DEFAULT_HEIGHT,
         MAX_COLORS,
         DEFAULT_COLORS,
         MIN_FREE_STACKS,
         DEFAULT_FREE,
         DEFAULT_EXTRA,
         LEVEL_DIR);
}

void parse_argv(int argc, char *argv[]) {
  for ( ; ; ) {
    char c = getopt_long(argc, argv, "Hl:h:c:f:e:s:S", long_options, NULL);
    if (c == -1)
      break; // fin de lecture des options

    int value = -1;

    if (optarg)
      value = atoi(optarg);

    switch (c) {
    case 'H':
      usage(argv[0]);
      exit(EXIT_SUCCESS);

    case 'l':
      load_mode       = true;
      loaded_filename = strdup(optarg);
      break;

    case 'h':
      generate_mode = true;
      height        = value;
      break;

    case 'c':
      generate_mode = true;
      colors        = value;
      break;

    case 'f':
      generate_mode = true;
      free_stacks   = value;
      break;

    case 'e':
      generate_mode = true;
      extra         = value;
      break;

    case 'S':
      save = true;
      break;

    case 's':
      seed = value;
      if (seed <= -1) {
        fprintf(stderr, "%s La graine doit être positive\n\n", KO);
        usage(argv[0]);
        exit(EXIT_FAILURE);
      }
      break;

    default:
      break;
    }
  }
}

void save_command_line(char *command_name, int h, int c, int f, int e, int s) {
  INFO("Rejouer cette suite de jeux :\n"
       "  %s --height=%d --colors=%d --free=%d --extra=%d --seed=%d",
       command_name, h, c, f, e, s);

  if (save == false)
    return;

  int d           = mkostemps(tmp_filename, 5, O_APPEND);
  FILE *last_file = fdopen(d, "w");
  fprintf(last_file, "#!/bin/sh\n\n");
  fprintf(last_file, "%s --height=%d --colors=%d --free=%d --seed=%d\n",
          command_name, h, c, f, s);
  fclose(last_file);
  chmod(tmp_filename, 0755);
}

game *first_game(char *command_name, int load, int h, int c, int f, int e,
                 char *file,
                 int s) {
  game *g;

  if (load) {
    g = read_game(file);
    if (g == NULL) {
      ERROR("Loading file %s failed!", file);
      exit(EXIT_FAILURE);
    }
    return g;
  }

  if (s == -1) {
    s = time(NULL) % 1000;

    save_command_line(command_name, h, c, f, e, s);
  }

  srandom((unsigned int)s);

  if ((g = random_game(c, f, h, e)) == NULL)
    FATAL("Random game generation of initial game failed!");

  return g;
}

int main(int argc, char *argv[]) {
  atexit(shutdown_SDL);

  srandom((unsigned int)(time(NULL)));

  parse_argv(argc, argv);

  if (generate_mode && load_mode)
    FATAL("Please provide load XOR (height, colors and free).\n");

  game *g = first_game(argv[0], load_mode, height, colors, free_stacks, extra,
                       loaded_filename, seed);

  init_SDL(g->stacks, g->capacity);
  event_loop(g);
  exit(EXIT_SUCCESS);
}
