#include "common.h"
#include "names/levels.h"

typedef struct Inner {
    char pad0[0xA8];
    s32 count;
} Inner;

typedef struct Outer {
    char pad0[0xAC];
    Inner *vars;
} Outer;

extern Outer *timed_kill_objective_find(void);

/* Adds one to the count of the objective controller moby, if there is one. */
void timed_kill_objective_add(void) {
    Outer *controller;
    Inner *vars;

    controller = timed_kill_objective_find();
    if (controller != NULL) {
        vars = controller->vars;
        vars->count = vars->count + 1;
    }
}
