#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Col {
    f32 x0;
    f32 x4;
    f32 x8;
    f32 xC;
    s32 x10;
    s32 x14;
} Col;

typedef struct Disp {
    s32 x0;
    s32 x4;
    s32 x8;
} Disp;

typedef struct Obj Obj;
typedef struct VT {
    u8 pad0[0x28];
    void (*f28)(Obj *, s32, Col *, s32);
} VT;
struct Obj {
    u8 pad0[8];
    VT *vt;
    u8 padC[0x40 - 0xC];
    void *list[(0x1E8 - 0x40) / 4];
    s32 count;
};

extern Disp D_001DFD70;
extern u8 D_00220B58;
extern u32 *display_list_cursor;
extern u8 D_0020C470[];

extern s32 gui_group_has_flag(Obj *, s32);
extern void func_004E88B8(s32, u64, s32);
extern void screen_draw_depth_set(s32);
extern void screen_draw_depth_reset(void);
extern void gui_clip_push(f32, f32, f32, f32);
extern void func_00502E68(void);
extern void gui_element_draw(void *, Col *, s32, f32);

/* Draws a group: computes its rectangle, sets up the graphics state its flags ask for (masking
   for flag 2, clipping for flag 1), draws the children and restores the state (flag 8 also
   resets the draw depth). */
void func_0050DF08(Obj *o, s32 parent_rect, s32 context, f32 scale) {
    Col c;
    s32 i;
    s32 j;

    c.x0 = 0.0f;
    c.x4 = 0.0f;
    c.x8 = 1.0f;
    c.xC = 1.0f;
    c.x10 = 0;
    c.x14 = 0;
    o->vt->f28(o, parent_rect, &c, 1);
    if (gui_group_has_flag(o, 2) != 0) {
        func_004E88B8(0x4E, (D_001DFD70.x8 >> 13) | 0x31000000, 0);
        func_004E88B8(0x4C, ((D_001DFD70.x4 >> 13) | 0x80000) | 0xFFFFFFFF00000000ULL, 0);
        if (D_00220B58 != 0) {
            display_list_cursor[0] = 0x30000015;
            display_list_cursor[1] = (u32)D_0020C470;
            display_list_cursor[2] = 0;
            display_list_cursor[3] = 0x50000015;
            display_list_cursor += 4;
        }
        func_004E88B8(0x47, 0x3000D, 0);
        screen_draw_depth_set(0xFFFFFF);
    }
    if (gui_group_has_flag(o, 1) != 0) {
        gui_clip_push(c.x0, c.x4, c.x8, c.xC);
        for (i = 0; i < o->count; i++) {
            gui_element_draw(o->list[i], &c, context, scale);
        }
        func_00502E68();
    } else {
        for (j = 0; j < o->count; j++) {
            gui_element_draw(o->list[j], &c, context, scale);
        }
    }
    if (gui_group_has_flag(o, 2) != 0) {
        gui_group_has_flag(o, 4);
        func_004E88B8(0x4C, (D_001DFD70.x4 >> 13) | 0x80000, 0);
        func_004E88B8(0x4E, ((D_001DFD70.x8 >> 13) | 0x31000000) | 0x100000000ULL, 0);
        func_004E88B8(0x47, 0x7000D, 0);
        screen_draw_depth_set(0xFFFFF0);
    }
    if (gui_group_has_flag(o, 8) != 0) {
        func_004E88B8(0x47, 0x3000D, 0);
        screen_draw_depth_reset();
    }
}
