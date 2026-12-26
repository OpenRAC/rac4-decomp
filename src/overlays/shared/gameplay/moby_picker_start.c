/* cflags:  */
#include "names/level_01.h"
#include "names/levels.h"
extern int moby_picker_pick_random(void *);
extern int func_00568E30(int);
extern void *func_00588670(int, int, int);
extern char *moby_array;
typedef struct { char pad[0x80]; void *interface; short f84; short selected; short result; } MobyPickerVars;
typedef struct { char pad[0xac]; MobyPickerVars *state; } Actor;
/* Picks a slot at random, gets interface 11 of that slot's moby, calls its first function with
   the two arguments and remembers the result. Returns whether the low 16 bits of the result are
   nonzero. */
int moby_picker_start(Actor *moby, int a1, int a2) {
    MobyPickerVars *vars = moby->state;
    char *chosen;
    void *v;
    int started;
    if (!moby_picker_pick_random(moby)) return 0;
    chosen = moby_array + ((unsigned int)*(int *)((unsigned int)vars + ((unsigned int)vars->selected << 3)) << 8);
    v = func_00588670(func_00568E30(*(short *)(chosen + 0xbc)), 11, 16);
    vars->interface = v;
    started = (*(int (**)(char *, int, int))v)(chosen, a1, a2);
    vars->result = started;
    return ((unsigned int)started << 16) != 0;
}
