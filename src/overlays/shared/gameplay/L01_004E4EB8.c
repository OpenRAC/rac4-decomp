/* cflags:  */
#include "names/level_01.h"
extern int func_L01_004E4F78(void *);
extern int func_00568E30(int);
extern void *func_00588670(int, int, int);
extern char *moby_array;
typedef struct { char pad[0x80]; void *callbacks; short f84; short selected; short f88; } State;
typedef struct { char pad[0xac]; State *state; } Actor;
/* Picks a slot at random, gets interface 11 of that slot's moby, calls its first function with
   the two arguments and remembers the result. Returns whether the low 16 bits of the result are
   nonzero. */
int func_L01_004E4EB8(Actor *moby, int a1, int a2) {
    State *vars = moby->state;
    char *chosen;
    void *v;
    int started;
    if (!func_L01_004E4F78(moby)) return 0;
    chosen = moby_array + ((unsigned int)*(int *)((unsigned int)vars + ((unsigned int)vars->selected << 3)) << 8);
    v = func_00588670(func_00568E30(*(short *)(chosen + 0xbc)), 11, 16);
    vars->callbacks = v;
    started = (*(int (**)(char *, int, int))v)(chosen, a1, a2);
    vars->f88 = started;
    return ((unsigned int)started << 16) != 0;
}
