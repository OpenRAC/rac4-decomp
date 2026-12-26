#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q rows[4];
} Matrix;

typedef struct {
    s32 mobys[8];
    s32 active;
    s32 x;
    s32 y;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
} HudMobys;

typedef struct {
    s32 width;
    s32 height;
    u8 pad08[8];
    s32 x;
    s32 y;
} Screen;

typedef struct {
    u8 pad00[0x20];
    s32 x;
    s32 y;
    u8 pad28[8];
} OffsetPacket;

extern HudMobys hud_moby_state;
extern u8 occlusion_mask[];
extern Matrix camera_view_axes;
extern vu0_q hud_moby_lights[];
extern s32 D_0021EBA0[2], D_0021EBB0[2], D_0021EBC0[2], D_0021EBD0[2];
extern Screen screen_info;
extern OffsetPacket hud_moby_window_offset_packet;
extern u8 *display_list_cursor;

extern void func_0013C478(Matrix *);
extern void matrix_rotate_z(Matrix *, Matrix *, f32);
extern void matrix_rotate_x(Matrix *, Matrix *, f32);
extern void matrix_rotate_y(Matrix *, Matrix *, f32);
extern void camera_build_view_matrices(void);
extern void mem_copy_quadword_pairs(void *, const void *, s32);
extern void moby_clear_scratch_table(void);
extern void moby_save_scratch_table(void);
extern void moby_restore_scratch_table(void);
extern void moby_draw_begin(void);
extern void moby_draw_list(s32, s32, s32);
extern void moby_draw_finish(void);
extern void gs_add_scissor(s32, s32, s32, s32);

/* Draws the HUD's mobys, when active, with the camera at the origin and the draw window offset
   and scissored to their rectangle, then restores the full screen. */
void hud_moby_draw(void) {
    if (hud_moby_state.active != 0) {
        Matrix matrix;
        s32 i;

        occlusion_mask[0x7F] |= 0x80;
        func_0013C478(&matrix);
        matrix_rotate_x(&matrix, &matrix, 0.0f);
        matrix_rotate_y(&matrix, &matrix, 0.0f);
        matrix_rotate_z(&matrix, &matrix, -3.1415927f);
        mem_copy_quadword_pairs(&camera_view_axes, &matrix, 0x40);
        qzero_r((u8 *)&camera_view_axes - 0x20);
        camera_build_view_matrices();
        hud_moby_lights[0] = *(vu0_q *)&D_0021EBA0;
        hud_moby_lights[2] = *(vu0_q *)&D_0021EBB0;
        hud_moby_lights[1] = *(vu0_q *)&D_0021EBC0;
        hud_moby_lights[3] = *(vu0_q *)&D_0021EBD0;
        moby_draw_begin();
        moby_clear_scratch_table();
        moby_save_scratch_table();
        hud_moby_window_offset_packet.x = screen_info.x - hud_moby_state.x;
        hud_moby_window_offset_packet.y = screen_info.y - hud_moby_state.y;
        mem_copy_quadword_pairs(display_list_cursor, &hud_moby_window_offset_packet, 0x30);
        display_list_cursor += 0x30;
        gs_add_scissor(hud_moby_state.left, hud_moby_state.right, hud_moby_state.top, hud_moby_state.bottom);
        for (i = 0; i < 8; i++) {
            if (hud_moby_state.mobys[i] != 0) {
                moby_draw_list(hud_moby_state.mobys[i], 1, 0);
            }
        }
        hud_moby_window_offset_packet.x = screen_info.x;
        hud_moby_window_offset_packet.y = screen_info.y;
        mem_copy_quadword_pairs(display_list_cursor, &hud_moby_window_offset_packet, 0x30);
        display_list_cursor += 0x30;
        gs_add_scissor(0, screen_info.width - 1, 0, screen_info.height - 1);
        moby_restore_scratch_table();
        moby_draw_finish();
    }
}
