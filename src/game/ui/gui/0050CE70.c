#include "common.h"
#include "names/game.h"

extern void screen_draw_depth_set(s32 arg0);
extern void screen_draw_depth_reset(void);
extern void func_004E7990(s32 command, long value, s32 unused);
extern void gui_clip_push(f32 a, f32 b, f32 c, f32 d);
extern void func_00501DF8(void);
extern void gui_element_draw(void *a0, void *a1, s32 a2, f32 fparg0);
extern s32 gui_group_has_flag(char *p, u32 mask);
extern u8 D_00220AC0;
extern s32 D_1DFCF0[];
extern s32 D_20C3F0[];
extern u32 D_221E20;

/* Draws a group: computes its rectangle, sets up the graphics state its flags ask for (masking
   for flag 2, clipping for flag 1), draws the children and restores the state (flag 8 also
   resets the draw depth). */
void func_0050CE70(void *group, s32 parent_rect, s32 context, f32 alpha)
{
    s32 rect[6];
    s32 var_s1;
    s32 *var_s0;
    s32 obj;

    rect[0] = 0;
    rect[1] = 0;
    ((f32 *)rect)[2] = 1.0f;
    ((f32 *)rect)[3] = 1.0f;
    rect[4] = 0;
    rect[5] = 0;
    obj = *(s32 *)((u8 *)group + 8);
    ((void (*)(void *, s32, void *, s32))(*(s32 *)(obj + 0x28)))(group, parent_rect, rect, 1);
    if (gui_group_has_flag(group, 2) != 0) {
        s32 *g = D_1DFCF0;
        func_004E7990(0x4E, 0x31000000 | (g[2] >> 13), 0);
        func_004E7990(0x4C, ((g[1] >> 13) | 0x80000) | ((long)-1 << 32), 0);
        if (D_00220AC0 != 0) {
            ((s32 *)D_221E20)[0] = 0x30000015;
            ((s32 *)D_221E20)[1] = (s32)D_20C3F0;
            ((s32 *)D_221E20)[2] = 0;
            ((s32 *)D_221E20)[3] = 0x50000015;
            D_221E20 += 0x10;
        }
        func_004E7990(0x47, 0x3000D, 0);
        screen_draw_depth_set(0xFFFFFF);
    }
    if (gui_group_has_flag(group, 1) != 0) {
        var_s1 = 0;
        gui_clip_push(((f32 *)rect)[0], ((f32 *)rect)[1], ((f32 *)rect)[2], ((f32 *)rect)[3]);
        if (*(s32 *)((u8 *)group + 0x1E8) > 0) {
            var_s0 = (s32 *)((u8 *)group + 0x40);
            do {
                gui_element_draw((void *)*var_s0, rect, context, alpha);
                var_s1 += 1;
                var_s0 += 1;
            } while (var_s1 < *(s32 *)((u8 *)group + 0x1E8));
        }
        func_00501DF8();
    } else {
        var_s1 = 0;
        if (*(s32 *)((u8 *)group + 0x1E8) > 0) {
            var_s0 = (s32 *)((u8 *)group + 0x40);
            do {
                gui_element_draw((void *)*var_s0, rect, context, alpha);
                var_s1 += 1;
                var_s0 += 1;
            } while (var_s1 < *(s32 *)((u8 *)group + 0x1E8));
        }
    }
    if (gui_group_has_flag(group, 2) != 0) {
        s32 *g;
        gui_group_has_flag(group, 4);
        g = D_1DFCF0;
        func_004E7990(0x4C, 0x80000 | (g[1] >> 13), 0);
        func_004E7990(0x4E, ((g[2] >> 13) | 0x31000000) | ((long)0x8000 << 17), 0);
        func_004E7990(0x47, 0x7000D, 0);
        screen_draw_depth_set(0xFFFFF0);
    }
    if (gui_group_has_flag(group, 8) != 0) {
        func_004E7990(0x47, 0x3000D, 0);
        screen_draw_depth_reset();
    }
}
