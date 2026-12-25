#include "common.h"
#include "names/game.h"

extern void moby_set_tint(int arg0, int arg1, int arg2, int arg3);

// Calls `moby_set_tint` with fixed arguments, forwarding both incoming arguments.
void func_00477650(int arg0, int arg1) {
    moby_set_tint(arg0, 1, 0, arg1);
}
