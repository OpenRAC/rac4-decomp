/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x1B4];
    f32 effect_strength;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
};

s32 func_L00_005B0038(void *, void *, void *);
extern s32 D_0022241C_[];
extern s32 func_L15_004E0030;
#define D_0022241C (D_0022241C_[0])

/* Stores the strength at pvars+0x1B4 and queues func_L15_004E0030 to draw the effect. */
void func_L15_004E0948(Type1 *moby, f32 strength) {
    moby->vars->effect_strength = strength;
    func_L00_005B0038(&D_0022241C, &func_L15_004E0030, moby);
}
