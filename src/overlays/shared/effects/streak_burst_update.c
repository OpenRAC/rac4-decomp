#include "common.h"
#include "names/levels.h"

typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x19];
    u8 f19;
};

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 state;
    char _p21[0x6A - 0x21];
    u16 timer;
    char _p6C[0xAC - 0x6C];
    Type2 *vars;
};

void func_004310E0(Type1 *);
void burst_streaks_update_trails(Type1 *, Type2 *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* Waits for the timer to run out, then runs `burst_streaks_update_trails` each frame for up to 120 frames or
   until the byte at +0x19 of the data is 0, then removes the moby. */
void streak_burst_update(Type1 *moby) {
    Type2 *vars = moby->vars;
    s32 done;

    switch (moby->state) {
    case 1:
        if (moby->timer == 0) {
            moby_set_state_level((u8 *)moby, 2, -1);
        } else {
            moby->timer--;
        }
        break;
    case 2:
        moby->timer++;
        if (moby->timer >= 0x78) {
            done = 1;
        } else {
            burst_streaks_update_trails(moby, vars);
            done = vars->f19 == 0;
        }
        if (done) {
            moby_set_state_level((u8 *)moby, 3, -1);
        }
        break;
    case 3:
        func_004310E0(moby);
        break;
    }
}
