#include "common.h"

typedef struct Sub {
    char pad0[4];
    s16 ray_frames;
    s16 f6;
} Sub;

typedef struct Type1 {
    char pad0[0xAC];
    Sub *fAC;
} Type1;

extern void func_L01_004320A8(Type1 *);
extern void func_L01_004324A0(Type1 *);

/* Draws the two parts of a ray flash effect, each while its own frame count is above 0. */
void func_L01_004329D0(Type1 *moby) {
    Sub *vars = moby->fAC;

    if (vars->f6 > 0) {
        func_L01_004320A8(moby);
    }
    if (vars->ray_frames > 0) {
        func_L01_004324A0(moby);
    }
}
