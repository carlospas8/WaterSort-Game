#ifndef CONTROLLER_H_
#define CONTROLLER_H_

#include <time.h>
#include "rendering.h"
#include "solver.h"
#include "create.h"
#include "check.h"
#include "print.h"
#include "sort.h"
#include "moves.h"

extern int screen_width, screen_height;
extern short from, to, illegal_from, illegal_to;

void reset_flags(void);

void set_single_flag(enum flags f);

void event_loop(game *g);

#endif // CONTROLLER_H_
