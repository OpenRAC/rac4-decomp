/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct { float a, b, c, d; } ClipRect;
int gui_clip_depth = 0;
extern ClipRect gui_clip_stack[];
/* Shrinks the rectangle given by the four pointers (two minimums, two maximums) to its
   intersection with the current top of the clip stack. */
void func_00501B48(float *left, float *top, float *right, float *bottom) {
    ClipRect *p = &gui_clip_stack[gui_clip_depth];
    *left = p->a > *left ? p->a : *left;
    *top = p->b > *top ? p->b : *top;
    *right = p->c < *right ? p->c : *right;
    *bottom = p->d < *bottom ? p->d : *bottom;
}

/* These viewport helpers share the GP-resident view index. */
typedef struct {
    u8 prefix[0x14];
    s32 index;
} Context;
typedef struct {
    s32 first;
    Context *context;
} Manager;
typedef struct {
    f32 x, y, z, w;
} Rect;
extern Manager gui_manager[];
extern Manager *func_005010E0(void);
extern s32 func_00448A68(s32);
extern void *func_00448A20(s32);
extern f32 D_00220B7C, D_00220B80;
extern Rect D_00335EE0[];

extern void func_00501BA0(f32, f32, f32, f32), gui_clip_apply(void);
extern s32 *hero_count_ptr;
extern u8 D_00171DEB[];
/* Resets the clip stack to the full view (0 to 1 when D_00171DEB and the split setting are on,
   else the view's width) and applies it. */
void func_00501CB8(void)
{
    Manager *m = gui_manager;
    char *state;
    char *p;
    if (!m->context)
        m = func_005010E0();
    state = (char *)m->context;
    p = func_00448A20(func_00448A68(state ? *(s32 *)(state + 0x14) : -1));
    gui_clip_depth = 0;
    if (*hero_count_ptr && D_00171DEB[0])
        func_00501BA0(0.0f, 0.0f, 1.0f, *(f32 *)(p + 0x14));
    else
        func_00501BA0(0.0f, 0.0f, *(f32 *)(p + 0x10), *(f32 *)(p + 0x14));
    gui_clip_apply();
}
