#include "common.h"

typedef struct {
    s16 id;
    u8 pad2[0x12];
    s32 unk14;
    s32 timer;
} Slot;

typedef struct {
    u8 pad0[0x14C];
    s32 flags;
    u8 pad150[0x20];
} Player;

typedef struct {
    u8 pad0[8];
    f32 time;
    s32 timer;
} State;

extern s32 D_0021DDB4;
extern s32 *D_0021DDA4;
extern Slot D_00308460[64];
extern State D_00308B60;
extern Player D_00308B80[];

extern s32 func_00453508(s32 *);
extern s32 func_004534D0(s32 *);

// Once per frame (when D_0021DDB4 is 0): frees every one of the 64 slots of D_00308460 whose
// timer runs out (id -1), and when the timer of D_00308B60 runs out sets it back to 30 and sets
// bit 0x20 in the flags of each player of D_00308B80. Then adds 1/50 s to the clock at +8.
void func_004A9CD0(void) {
    s32 i;

    if (D_0021DDB4 == 0) {
        for (i = 0; i < 64; i++) {
            if (D_00308460[i].id != -1 && func_00453508(&D_00308460[i].timer) != 0) {
                D_00308460[i].id = -1;
                D_00308460[i].unk14 = 0;
            }
        }
        if (func_004534D0(&D_00308B60.timer) != 0) {
            D_00308B60.timer = 30;
            for (i = 0; i < *D_0021DDA4; i++) {
                D_00308B80[i].flags |= 0x20;
            }
        }
    }
    D_00308B60.time += 0.016666668f;
}
