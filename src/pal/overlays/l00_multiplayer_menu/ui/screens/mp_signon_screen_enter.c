#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*x48)(VObj *, f32, f32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0;
    VObj *xB4;
    VObj *xB8;
    VObj *xBC;
    VObj *xC0;
    VObj *xC4;
    VObj *xC8;
    u8 padCC[0x240 - 0xCC];
    s32 x240;
} Obj;

typedef struct Object Object;
typedef struct {
    char pad[0x14];
    s32 (*isType)(Object *, u32);
} OVTable;
struct Object {
    char pad[8];
    OVTable *vtable;
};

typedef struct {
    s32 pad;
    char *table;
} Manager;

extern Manager gui_manager_level[];
extern u32 D_0022052C;
extern s32 dnas_signon_state;
s32 D_002234CC = 0;
extern s32 mp_signon_load_buffer;
extern s32 D_00223394;
extern u8 mp_signon_load_area[];
extern u8 disc_file_table_pal[];
extern u8 language_setting[];

extern void mp_screen_setup_frame_pal(Obj *, s32, u32);
extern void mp_screen_start_widgets(Obj *);
extern void disc_read_cancel_if_busy(void);
extern void music_stop_and_wait(void);
extern s32 get_thread_id(void);
extern s32 change_thread_priority(s32, s32);
extern s32 func_L00_005667C0(s32);
extern Manager *gui_manager_init(void);
extern Object *gui_page_find_element(void *, u32);
extern void disc_read_wait(s32 repeat);
extern u32 disc_read_blocking_pal(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void *image_unpacker_get_pal(s32);
extern s32 image_unpacker_set_buffers_pal(void *, s32, s32);
extern void ui_image_widget_set_source_pal(Object *, void *);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index_level_pal(s32 handle, u32 resource);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);

static inline Manager *getManager(void)
{
    Manager *p = gui_manager_level;
    if (p->table)
        return p;
    return gui_manager_init();
}
static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, D_0022052C))
        return p;
    return 0;
}
static inline Object *getTyped(Obj *o)
{
    Manager *m = getManager();
    char *state = m->table;
    void *table = 0;
    if (state)
        table = *(void **)(state + (*(s32 *)(state + 0x14) << 2));
    return valid(gui_page_find_element(table, o->x240 | 0xC));
}

void mp_signon_screen_enter(Obj *p) {
    s32 h;
    s32 base;
    Object *o;
    u8 *s;

    mp_screen_setup_frame_pal(p, 0x11, 0xFFFFFFFF);
    mp_screen_start_widgets(p);
    disc_read_cancel_if_busy();
    music_stop_and_wait();
    h = get_thread_id();
    dnas_signon_state = 0;
    D_002234CC = change_thread_priority(h, 0x60);
    func_L00_005667C0(h);
    base = (s32)mp_signon_load_area & ~0x3F;
    D_00223394 = base + 0x4000;
    mp_signon_load_buffer = base;
    o = getTyped(p);
    s = disc_file_table_pal;
    if (*(s32 *)(s + 0xB8BC) != 0) {
        disc_read_wait(1);
        disc_read_blocking_pal(0, mp_signon_load_buffer, *(s32 *)(s + 0xB8B8) + *(s32 *)(s + 0xB444), *(s32 *)(s + 0xB8BC), 0, 0, 0);
        image_unpacker_set_buffers_pal(image_unpacker_get_pal(1), mp_signon_load_buffer, D_00223394);
    } else {
        image_unpacker_set_buffers_pal(image_unpacker_get_pal(1), 0, 0);
    }
    ui_image_widget_set_source_pal(o, image_unpacker_get_pal(1));
    p->xB0->x58->x20(p->xB0, 1, 0);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB8->x58->x20(p->xB8, 1, 0);
    if (language_setting[0] == 3) {
        f32 sc = 0.74f;
        p->xB8->x58->x48(p->xB8, sc, sc);
    }
    p->xBC->x58->x20(p->xBC, 2, 0);
    p->xC0->x58->x20(p->xC0, 2, 0);
    p->xC4->x58->x20(p->xC4, 1, 0);
    p->xC8->x58->x20(p->xC8, 2, 0);
    gui_element_set_visible(p->x240 | 0xB, 0);
    gui_element_set_visible(p->x240 | 0x7, 0);
    gui_element_set_visible(p->x240 | 0x8, 0);
    gui_element_set_visible(p->x240 | 0x6, 0);
    gui_element_set_visible(p->x240 | 0x3, 0);
    gui_element_set_visible(p->x240 | 0x2, 0);
    gui_element_set_visible(p->x240 | 0x5, 0);
    gui_element_set_visible(p->x240 | 0x4, 0);
    gui_element_set_image_index_level_pal(p->x240 | 0xC, 1);
    mp_screen_set_image(p, 0x20, 2, 0xF, 0x10);
}
