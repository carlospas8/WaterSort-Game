#ifndef MAIN_H_
#define MAIN_H_

#include "game.h"
#include "init_graphic.h"
#include "controller.h"
#include <stdlib.h>
#include <getopt.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <time.h>

#define LEVEL_DIR "./Levels"

void usage(char *progname);

void parse_argv(int argc, char *argv[]);

void save_command_line(char *command_name, int h, int c, int f, int e, int s);

game *first_game(char *command_name, int load, int h, int c, int f, int e,
                 char *file,
                 int s);

#endif // MAIN_H_
