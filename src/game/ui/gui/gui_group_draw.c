#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void screen_draw_depth_set(s32 arg0);
extern void screen_draw_depth_reset(void);
extern void gs_add_register_write(s32 command, long value, s32 unused);
extern void gui_clip_push(f32 a, f32 b, f32 c, f32 d);
extern void gui_clip_pop(void);
extern void gui_element_draw(void *a0, void *a1, s32 a2, f32 fparg0);
extern s32 gui_group_has_flag(char *p, u32 mask);
extern u8 gui_draw_begun_flag;
extern s32 vram_layout_short[];
extern s32 screen_copy_packet_short[];
extern u32 display_list_cursor_short;

/* Draws a group: computes its rectangle, sets up the graphics state its flags ask for (masking
   for flag 2, clipping for flag 1), draws the children and restores the state (flag 8 also
   resets the draw depth). */
void gui_group_draw(void *group, s32 parent_rect, s32 context, f32 alpha)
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
        s32 *g = vram_layout_short;
        gs_add_register_write(0x4E, 0x31000000 | (g[2] >> 13), 0);
        gs_add_register_write(0x4C, ((g[1] >> 13) | 0x80000) | ((long)-1 << 32), 0);
        if (gui_draw_begun_flag != 0) {
            ((s32 *)display_list_cursor_short)[0] = 0x30000015;
            ((s32 *)display_list_cursor_short)[1] = (s32)screen_copy_packet_short;
            ((s32 *)display_list_cursor_short)[2] = 0;
            ((s32 *)display_list_cursor_short)[3] = 0x50000015;
            display_list_cursor_short += 0x10;
        }
        gs_add_register_write(0x47, 0x3000D, 0);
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
        gui_clip_pop();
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
        g = vram_layout_short;
        gs_add_register_write(0x4C, 0x80000 | (g[1] >> 13), 0);
        gs_add_register_write(0x4E, ((g[2] >> 13) | 0x31000000) | ((long)0x8000 << 17), 0);
        gs_add_register_write(0x47, 0x7000D, 0);
        screen_draw_depth_set(0xFFFFF0);
    }
    if (gui_group_has_flag(group, 8) != 0) {
        gs_add_register_write(0x47, 0x3000D, 0);
        screen_draw_depth_reset();
    }
}
