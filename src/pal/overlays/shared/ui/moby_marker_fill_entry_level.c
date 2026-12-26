#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    u8 pad18[0x34 - 0x18];
    u16 mode_bits;
    u8 pad36[0xBC - 0x36];
    s16 class_id;
    u8 padBE[0xC0 - 0xBE];
    vu0_q front;
    u8 padD0[0xF8 - 0xD0];
    f32 yaw;
} MarkedMoby;

typedef struct {
    s16 type;
    s32 f4;
    f32 x;
    f32 fC;
    f32 angle;
    MarkedMoby *moby;
    s16 f18;
} MobyMarkerSlot;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0x170 - 0x1C];
} Slot634;

typedef struct {
    u8 pad0[0xC];
    u8 fC;
    u8 padD[3];
} MobyMarkerType;

typedef struct {
    u8 pad0[0x634];
    MarkedMoby *f634;
} Player634;

extern s32 moby_marker_slot_find_or_claim(MarkedMoby *);
extern void *local_hero_get(s32 arg0);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);

extern s32 *hero_count_ptr;
extern s32 is_multiplayer;
extern u8 screen_mirror_enabled;
extern MobyMarkerSlot D_0030E360[];
extern Slot634 D_0030EA80[];
extern MobyMarkerType moby_marker_type_table[];

// Fills moby's D_0030E360 entry (slot from `moby_marker_slot_find_or_claim`): type, arg2, counter +2 capped at 30, 0x10/0x14 floats, f10 from type flag 8.
void moby_marker_fill_entry_level(MarkedMoby *moby, s32 type, s32 arg2) {
    s32 idx;
    s32 i;
    MarkedMoby *m;

    idx = moby_marker_slot_find_or_claim(moby);
    if (idx < 0) {
        return;
    }
    if (type == 0) {
        for (i = 0; i < *hero_count_ptr; i++) {
            if (((Player634 *)local_hero_get(i))->f634 == moby) {
                D_0030EA80[i].f18 = idx;
            }
        }
        if (is_multiplayer != 1) {
            arg2 = 2;
        }
    }
    if (type == 3 && moby->class_id != 0x268B) {
        type = 0x11;
    }
    D_0030E360[idx].type = type;
    D_0030E360[idx].f4 = arg2;
    D_0030E360[idx].f18 += 2;
    D_0030E360[idx].f18 = D_0030E360[idx].f18 > 30 ? 30 : D_0030E360[idx].f18;
    D_0030E360[idx].x = D_0030E360[idx].moby->x;
    D_0030E360[idx].fC = D_0030E360[idx].moby->y;
    if ((D_0030E360[idx].type + moby_marker_type_table)->fC & 8) {
        m = D_0030E360[idx].moby;
        if (m->mode_bits & 0x100) {
            D_0030E360[idx].angle = math_atan2_pal(vec_x(m->front), vec_y(m->front));
        } else {
            D_0030E360[idx].angle = m->yaw;
        }
        if (screen_mirror_enabled != 0) {
            D_0030E360[idx].angle = -D_0030E360[idx].angle;
            D_0030E360[idx].angle = angle_add_pal(D_0030E360[idx].angle, 1.5707964f);
        } else {
            D_0030E360[idx].angle = angle_sub_pal(D_0030E360[idx].angle, 1.5707964f);
        }
    } else {
        D_0030E360[idx].angle = 0.0f;
    }
}
