#include "common.h"
#include "names/game_data.h"

typedef struct Type2 {
    char pad0[0x14];
    s32 f14;
} Type2;

typedef struct Type1 {
    s32 f0;
    Type2 *f4;
} Type1;

typedef struct Type3 {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
} Type3;

extern void *func_00448A20(s32 arg0);
extern s32 func_00448A68(s32);
extern Type1 *func_005010E0(void);

s32 gui_clip_depth = 0;
extern f32 ui_screen_width;
extern f32 ui_screen_height;
extern Type1 gui_manager[];
extern Type3 D_00335EE0[];

/* Returns the current clip rectangle in screen units (left, right, top, bottom) for the current
   view. */
void func_00501E20(s32 *left, s32 *right, s32 *top, s32 *bottom) {
    Type1 *p;
    s32 id;
    f32 *v;
    Type3 *t;

    if (gui_manager[0].f4 != 0) {
        p = gui_manager;
    } else {
        p = func_005010E0();
    }
    id = -1;
    if (p->f4 != 0) {
        id = p->f4->f14;
    }
    v = func_00448A20(func_00448A68(id));
    t = &D_00335EE0[gui_clip_depth];
    *left = t->f0 * ui_screen_width + v[0] * 512.0f;
    *right = t->f8 * ui_screen_width + v[0] * 512.0f;
    *top = t->f4 * ui_screen_height + v[2] * 416.0f;
    *bottom = t->fC * ui_screen_height + v[2] * 416.0f;
}
