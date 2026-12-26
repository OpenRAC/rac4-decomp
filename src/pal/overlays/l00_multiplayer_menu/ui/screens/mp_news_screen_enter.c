#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
    u8 pad58[0xE8 - 0x58];
    void (*xE8)(VObj *, void *);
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
    VObj *xCC;
    u8 padD0[0x240 - 0xD0];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    u8 x260;
    u8 pad261[0x270 - 0x261];
    u8 x270;
} Obj;

extern u8 language_setting[];

extern void mp_screen_setup_frame_pal(Obj *, s32, u32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern void mp_screen_start_widgets(Obj *);
extern s32 text_get(s32);

void mp_news_screen_enter(Obj *p) {
    mp_screen_setup_frame_pal(p, 0x14, 0xFFFFFFFF);
    p->xB8->x58->xE8(p->xB8, (void *)text_get(0x1014));
    p->xB8->x58->x54(p->xB8, 0);
    p->xB8->x58->x20(p->xB8, 2, 0);
    p->xBC->x58->x20(p->xBC, 2, 0);
    p->xB0->x58->x20(p->xB0, 1, 0);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xC0->x58->x54(p->xC0, 0);
    p->xC0->x58->x20(p->xC0, 2, 0);
    p->xC4->x58->x54(p->xC4, 0);
    p->xC4->x58->x20(p->xC4, 2, 0);
    p->xC8->x58->x54(p->xC8, 0);
    p->xC8->x58->x20(p->xC8, 2, 0);
    p->xCC->x58->x54(p->xCC, 0);
    p->xCC->x58->x20(p->xCC, 2, 0);
    if (language_setting[0] == 5) {
        f32 s = 0.9f;
        p->xC8->x58->x48(p->xC8, s, s);
        p->xC4->x58->x48(p->xC4, s, s);
    }
    gui_element_set_visible(p->x240 | 0x10, 0);
    gui_element_set_visible(p->x240 | 0x11, 0);
    gui_element_set_visible(p->x240 | 0xF, 0);
    mp_screen_set_image(p, 0, 1, 9, 0xA);
    mp_screen_set_image(p, 1, 2, 3, 0xFFFFFFFF);
    mp_screen_start_widgets(p);
    p->x260 = 1;
    p->x270 = 1;
}
