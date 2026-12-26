#include "pal/l00_menu_layout.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x58 - 0x24];
    s32 (*x58)(VObj *, s32, f32, f32);
    u8 pad5C[0xA8 - 0x5C];
    s32 (*xA8)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0;
    u8 padB4[0xD8 - 0xB4];
    VObj *xD8;
    u8 padDC[0xE4 - 0xDC];
    VObj *xE4;
    u8 padE8[0x240 - 0xE8];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
    u8 pad264[0x26C - 0x264];
    s32 x26C[5];
} Obj;

s32 D_L00_00221484 = 0;
s32 mp_preview_skin = 0;
s32 mp_preview_model_value = 0;
extern s32 game_settings[];
extern u8 mp_profile_editor_was_opened;

extern void mp_screen_setup_frame_pal(Obj *, s32, u32);
extern void gui_manager_set_page_skip_draw_frames(s32);
extern s32 gui_element_set_size_level(s32, f32, f32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern void mp_screen_start_widgets(Obj *);
extern void mp_profile_editor_fill_skin_options(Obj *);
extern void func_L00_00757F50(s32);

void mp_profile_editor_open(Obj *p) {
    s32 i;
    s32 r;
    s32 t;

    mp_screen_setup_frame_pal(p, 0x17, 0xFFFFFFFF);
    gui_manager_set_page_skip_draw_frames(2);
    gui_element_set_size_level(p->x240 | 0x20, 0.9f, 0.9f);
    mp_screen_set_image(p, 0x43, 1, 0x15, 0x16);
    mp_screen_set_image(p, 0x44, 2, 3, 0xFFFFFFFF);
    mp_screen_start_widgets(p);
    p->xE4->x58->x20(p->xE4, 2, 0);
    mp_profile_editor_fill_skin_options(p);
    p->x260 = 1;
    func_L00_00757F50(0xA);
    mp_preview_model_value = 0;
    for (i = 4; i >= 0; i--) {
        p->x26C[i] = -1;
    }
    p->xB0->x58->x58(p->xB0, 1, 0.4f, 0.0f);
    D_L00_00221484 = game_settings[3];
    mp_profile_editor_was_opened = 1;
    r = (*(VObj **)((u8 *)p + 0xD8))->x58->xA8(*(VObj **)((u8 *)p + 0xD8));
    mp_preview_skin = r;
    mp_preview_models_start(0.04f, -0.66f, -2.26f, r, 1, 0x118, 0x1E0, 0x50, 0x17C);
}
