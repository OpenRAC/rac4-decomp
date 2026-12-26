/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad0[0x24];
    void *moby_class;
} Moby;

typedef struct {
    char pad[0x13B0];
    u8 f13B0;
    u8 f13B1;
    u8 pad2[2];
} ShopMenu;

typedef struct {
    char pad[0x68];
    void *f68;
} MobyClass;

extern ShopMenu shop_menu;
s32 D_0021FBB4 = 0;
s32 D_0021FBB0 = 0;
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern void *shop_menu_get_screen(void);
extern void gui_id_base_reset(void *);
extern void gui_queue_screen(void *);
extern void ui_play_sound(s32);
extern void hud_moby_delete_all(void);
extern void hud_moby_set_window(s32, s32, s32, s32);
extern Moby *hud_moby_create(s32, s32, const vu0_q *);
extern void moby_attach_to_joint(Moby *, Moby *, s32, s32);
extern void moby_start_anim_blend(Moby *, void *, s32, f32, s32);
extern s32 bot_model_part_get_selected(s32);
extern s32 bot_skin_get_selected(s32);
extern void shop_menu_show_bot_part(Moby *, Moby *, s32);
extern void menu_preview_load_texture_set(Moby *, s32);
extern void gui_moby_animate_and_draw(Moby *);
extern void moby_update_pose(Moby *);
extern void moby_update_bounds(Moby *);

/* Sets up the two preview objects of the menu and shows the current selection on them. */
void shop_menu_page_open(void) {
    s32 saved;
    Moby *a;
    Moby *b;

    saved = gui_context_current();
    gui_context_select(0);
    gui_id_base_reset(shop_menu_get_screen());
    gui_queue_screen(shop_menu_get_screen());
    gui_context_select(saved);
    shop_menu.f13B1 = 1;
    shop_menu.f13B0 = 0;
    ui_play_sound(5);
    hud_moby_delete_all();
    hud_moby_set_window(0x19, 0xC5, 0x32, 0x16B);
    {
        vu0_q pos = vu0_pack(vu0_pair_const(0xC0000000, 0), vu0_pair_const(0xBF4CCCCD, 0));
        a = hud_moby_create(0, 0x268B, &pos);
    }
    {
        u64 zero = vu0_pair_const(0, 0);
        vu0_q pos = vu0_pack(zero, zero);
        b = hud_moby_create(1, 0x271D, &pos);
    }
    moby_attach_to_joint(a, b, 5, 0);
    moby_start_anim_blend(a, ((MobyClass *)a->moby_class)->f68, 8, 0.0f, 0);
    D_0021FBB4 = bot_model_part_get_selected(0);
    D_0021FBB0 = bot_skin_get_selected(0);
    shop_menu_show_bot_part(a, b, D_0021FBB4);
    menu_preview_load_texture_set(a, D_0021FBB0);
    gui_moby_animate_and_draw(a);
    moby_update_pose(a);
    moby_update_bounds(b);
    gui_moby_animate_and_draw(b);
    moby_update_pose(b);
    moby_update_bounds(b);
}
