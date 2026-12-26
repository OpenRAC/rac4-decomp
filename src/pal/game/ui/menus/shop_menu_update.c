#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    s32 mode;
    u32 flags;
    char pad8[0x1304];
    char context[0x6C];
    char pad1378[0x3A];
} State;
extern State shop_menu;
extern u32 frame_counter;
extern void gui_id_base_clear(void *);
extern void shop_menu_handle_input(void);
extern void shop_menu_fill_list(void);
extern s32 ui_list_update(void *);
extern void shop_menu_show_selected(void);
extern void shop_menu_update_bolt_counter(void);
extern void *hud_moby_get_pal(s32);
extern f32 math_sin(f32);
extern void gui_moby_animate_and_draw(void *);
extern void moby_update_pose_pal(void *);
extern void moby_update_bounds(void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
/* Per-frame update of the shop screen: runs its state, redraws the dirty parts and, for two
   objects, pulses the color and a rotation-like value with sines of the frame counter. */
void shop_menu_update(void *arg0)
{
    void *first;
    void *second;
    u32 packed;
    s32 phase;
    s32 shade;
    f32 volume;
    switch (shop_menu.mode) {
    case 0:
        shop_menu.mode = 2;
        break;
    case 2:
        shop_menu_handle_input();
        break;
    case 1:
        gui_id_base_clear(arg0);
        break;
    }
    {
        State *state = &shop_menu;
        if (state->flags & 1) {
            shop_menu_fill_list();
        }
        ui_list_update(state->context);
        if (state->flags & 2) {
            shop_menu_show_selected();
        }
        if (state->flags & 4) {
            shop_menu_update_bolt_counter();
        }
        first = hud_moby_get_pal(0);
        second = hud_moby_get_pal(1);
        if (first == NULL || second == NULL) {
            return;
        }
        phase = ((s32)frame_counter & 0x3F) - 0x20;
        shade = (s32)(math_sin((f32)phase * 0.09817477315664291f) * 32.0f + 96.0f);
        packed = (u32)shade;
        packed = (packed << 24) | (packed << 16) | (packed << 8) | 0x80;
        *(u32 *)((u32)first + 0x60) = packed;
        volume = (f32)((s32)(frame_counter & 0x1FF) - 0x100) * 0.012271846644580364f;
        volume = math_sin(volume) * 0.5f;
        *(f32 *)((u32)first + 0xF8) = volume;
        gui_moby_animate_and_draw(first);
        moby_update_pose_pal(first);
        moby_update_bounds(first);
        *(u32 *)((u32)second + 0x60) = packed;
        volume = (f32)((s32)(frame_counter & 0x1FF) - 0x100) * 0.012271846644580364f;
        volume = math_sin(volume) * 0.5f;
        *(f32 *)((u32)second + 0xF8) = volume;
        gui_moby_animate_and_draw(second);
        moby_update_pose_pal(second);
        moby_update_bounds(second);
        moby_attach_to_joint(first, second, 5, 0);
    }
}
