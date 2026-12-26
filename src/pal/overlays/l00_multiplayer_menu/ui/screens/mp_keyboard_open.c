#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x48];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
    void (*x58)(VObj *, f32, f32, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0[0x35];
} ObjHead;

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0[0x2F];
    VObj *x16C;
    VObj *x170;
    u8 pad174[0x180 - 0x174];
    VObj *x180;
    u8 pad184[0x260 - 0x184];
    s32 x260;
    u8 x264;
    u8 x265;
    u8 x266;
    u8 x267;
    u8 x268;
    u8 pad269[0x26C - 0x269];
    s32 x26C;
    s32 x270;
    s16 x274;
    u8 pad276[0x358 - 0x276];
    s32 x358;
    u8 x35C;
} Obj;

typedef struct {
    f32 v[6];
} F6;

extern u8 game_settings[];
extern F6 mp_keyboard_tail_key_delays;
extern u8 mp_keyboard_default_layouts[];
extern u8 D_004EBF48[];
extern u8 mp_keyboard_language_two_layouts[];
extern u8 mp_keyboard_language_three_layouts[];
extern u8 mp_keyboard_language_four_layouts[];
extern u8 mp_keyboard_language_five_layouts[];

extern void mp_menu_play_sound(s32 id);
extern void mp_screen_push_layer_pal(Obj *);
extern void mp_screen_open_frame_pal(Obj *, s32, u32);
extern void mp_keyboard_init_charset(void);
extern void mp_keyboard_load_layouts(u8 *, s32);
extern void mp_screen_start_widgets(Obj *);
extern void mp_keyboard_update_key_labels(Obj *);

void mp_keyboard_open(Obj *p) {
    F6 tbl;
    VObj **pp;
    s32 i;
    f32 f;

    if (p->x264) {
        mp_menu_play_sound(10);
    }
    mp_screen_push_layer_pal(p);
    mp_screen_open_frame_pal(p, 0xA3, 0xFFFFFFFF);
    mp_keyboard_init_charset();
    if (p->x268) {
        p->x270 = 2;
        mp_keyboard_load_layouts(mp_keyboard_default_layouts, 2);
    } else {
        switch (game_settings[0xBD]) {
        case 2:
            p->x270 = 3;
            mp_keyboard_load_layouts(mp_keyboard_language_two_layouts, 3);
            break;
        case 3:
            p->x270 = 3;
            mp_keyboard_load_layouts(mp_keyboard_language_three_layouts, 3);
            break;
        case 4:
            p->x270 = 3;
            mp_keyboard_load_layouts(mp_keyboard_language_four_layouts, 3);
            break;
        case 5:
            p->x270 = 4;
            mp_keyboard_load_layouts(mp_keyboard_language_five_layouts, 4);
            break;
        case 0:
        case 1:
        default:
            p->x270 = 4;
            mp_keyboard_load_layouts(D_004EBF48, 4);
            break;
        }
    }
    switch (game_settings[0xBD]) {
    case 2:
        p->x180->x58->x48(p->x180, 0.9f, 0.9f);
        break;
    case 3:
        p->x180->x58->x48(p->x180, 0.9f, 0.9f);
        p->x16C->x58->x48(p->x16C, 0.9f, 0.9f);
        p->x170->x58->x48(p->x170, 0.85f, 0.85f);
        break;
    }
    mp_screen_start_widgets(p);
    tbl = mp_keyboard_tail_key_delays;
    pp = ((ObjHead *)p)->xB0;
    for (i = 0; i < 0x35; i++) {
        if (i < 0x2F) {
            pp[i]->x58->x54(pp[i], 0);
            pp[i]->x58->x58(pp[i], 1.0f, 0.0f, 0);
        } else {
            f = tbl.v[i - 0x2F];
            pp[i]->x58->x54(pp[i], 0);
            pp[i]->x58->x58(pp[i], f, 0.0f, 1);
        }
    }
    p->x265 = 0;
    p->x267 = 0;
    p->x274 = 0;
    p->x358 = 0;
    {
        s32 one = 1;
        p->x26C = one;
        p->x266 = one;
    }
    mp_keyboard_update_key_labels(p);
    p->x35C = 0;
    p->x260 = -1;
}
