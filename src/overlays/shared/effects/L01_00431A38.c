#include "common.h"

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
void func_L01_004315D8(Type1 *, Type2 *);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);

/* Waits for the timer to run out, then runs func_L01_004315D8 each frame for up to 120 frames or
   until the byte at +0x19 of the data is 0, then removes the moby. */
void func_L01_00431A38(Type1 *moby) {
    Type2 *vars = moby->vars;
    s32 done;

    switch (moby->state) {
    case 1:
        if (moby->timer == 0) {
            func_L01_00591BD8((u8 *)moby, 2, -1);
        } else {
            moby->timer--;
        }
        break;
    case 2:
        moby->timer++;
        if (moby->timer >= 0x78) {
            done = 1;
        } else {
            func_L01_004315D8(moby, vars);
            done = vars->f19 == 0;
        }
        if (done) {
            func_L01_00591BD8((u8 *)moby, 3, -1);
        }
        break;
    case 3:
        func_004310E0(moby);
        break;
    }
}
