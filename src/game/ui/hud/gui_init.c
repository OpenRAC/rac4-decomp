#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *gui_resource_buffer_get(void);
extern void gui_resource_buffer_load(void);
extern void *gui_page_handle_get(s32 arg0);
extern void ui_players_init_forward();
extern void *icon_source_get_instance(void);
extern void *image_loader_get(s32 arg0);
extern void *gui_empty_source_get_instance(void);
extern void *image_unpacker_get(s32 arg0);
extern void gui_page_set_resource(u8 **a0, s32 a1);
extern void gui_page_set_load_slot(u8 **a0, s32 a1);
extern s32 gui_page_init(u8 **arg0, u32 arg1);
extern s32 func_00500E20(void *arg0, s32 arg1, void *arg2);
extern void *gui_manager_init(void);
extern s32 gui_manager_set_page(void *arg0, u32 arg1, s32 arg2);
extern s32 gui_manager_init_pool(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 gui_manager_select_page(s32 *a0, s32 a1);
extern void gui_screen_scale_init(s32 arg0);
extern void gui_set_reference_size(f32 fparg0, f32 fparg1);
extern s32 gui_register_element_handlers(void);

extern u8 gui_manager_short[];
extern u8 gui_source1_load_buffer[];
extern u8 gui_source4_load_buffer[];
extern u8 gui_source0_load_buffer[];
extern u8 gui_source2_load_buffer[];
extern u8 gui_source3_load_buffer[];

static __inline__ s32 load(void *mgr, s32 slot, s32 size, void *buf, s32 count) {
    return gui_manager_init_pool(mgr, slot, size, (s32)buf, count) != 0;
}

/* Sets up the five interface slots, registers their resources and ten element sources with the
   manager and loads five data blocks. Returns nonzero when all loads succeed. */
s32 gui_init(void) {
    s32 ok = 1;
    s32 good;
    u8 *manager;
    u8 **slot;
    s32 i;

    gui_register_element_handlers();
    gui_screen_scale_init(0);
    gui_manager_init();
    gui_resource_buffer_load();
    manager = gui_manager_short;
    manager = *(s32 *)(manager + 4) == 0 ? gui_manager_init() : manager;
    good = ok != 0;
    for (i = 0; i < 5; i++) {
        gui_page_init(gui_page_handle_get(i), i);
        slot = gui_page_handle_get(i);
        gui_page_set_resource(slot, (s32)gui_resource_buffer_get());
        gui_page_set_load_slot(gui_page_handle_get(i), 0x20);
        gui_manager_set_page(manager, i, (s32)gui_page_handle_get(i));
    }
    func_00500E20(manager, 0, icon_source_get_instance());
    func_00500E20(manager, 1, image_loader_get(0));
    func_00500E20(manager, 2, image_loader_get(1));
    func_00500E20(manager, 3, image_loader_get(2));
    func_00500E20(manager, 4, image_loader_get(3));
    func_00500E20(manager, 5, gui_empty_source_get_instance());
    func_00500E20(manager, 6, image_unpacker_get(0));
    func_00500E20(manager, 7, image_unpacker_get(1));
    func_00500E20(manager, 8, image_unpacker_get(1));
    func_00500E20(manager, 9, image_unpacker_get(1));
    ok = good & load(manager, 0, 0x400, gui_source0_load_buffer, 0x10);
    ok &= load(manager, 1, 0x2A800, gui_source1_load_buffer, 0x70);
    ok &= load(manager, 2, 0x2000, gui_source2_load_buffer, 0xC0);
    ok &= load(manager, 3, 0x2000, gui_source3_load_buffer, 0x70);
    ok &= load(manager, 4, 0x228C0, gui_source4_load_buffer, 0x210);
    gui_manager_select_page((s32 *)manager, 0);
    ui_players_init_forward(1);
    gui_set_reference_size(1.0f, 1.0f);
    return ok;
}
