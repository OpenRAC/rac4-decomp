#include "common.h"
#include "names/level_00.h"

typedef struct Type2 Type2;
typedef struct Type3 {
    char _p0[0x1C];
    void (*f1C)(Type2 *);
} Type3;

struct Type2 {
    char _p0[0x58];
    Type3 *f58;
};

typedef struct Type1 {
    char _p0[0xC];
    Type2 *fC;
    char _p10[0xAC - 0x10];
    s32 fAC;
    Type2 *fB0[1];
} Type1;

s32 mp_screen_fade = 0;
u8 mp_screen_fading_out = 0;

void func_L00_005E9A70(s32 *, f32, f32);

/* Updates the screen: ticks the parent and every widget, and moves the screen fade toward 0 or 1
   in steps of 1/15. */
void func_L00_0071B690(Type1 *screen) {
    s32 i;

    if (screen->fC != NULL) {
        screen->fC->f58->f1C(screen->fC);
    }
    if (mp_screen_fading_out != 0) {
        func_L00_005E9A70(&mp_screen_fade, 0.0f, 0.06666667f);
    } else {
        func_L00_005E9A70(&mp_screen_fade, 1.0f, 0.06666667f);
    }
    for (i = 0; i < screen->fAC; i++) {
        screen->fB0[i]->f58->f1C(screen->fB0[i]);
    }
}
