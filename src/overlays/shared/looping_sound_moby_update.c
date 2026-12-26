#include "common.h"
#include "names/levels.h"

extern void func_L00_0066D220(s32, s32, void *);

typedef struct { u8 pad[0x20]; u8 state; } Obj;

/* On the first call in state 0, advances the state and calls func_L00_0066D220(0, 4, moby). */
void looping_sound_moby_update(Obj *moby) {
    if (moby->state == 0) {
        moby->state++;
        func_L00_0066D220(0, 4, moby);
    }
}
