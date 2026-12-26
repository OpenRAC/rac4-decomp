/* PAL version of func_L01_006ACC90: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Vehicle {
    s32 net_id;
    u8 pad4[0x1C];
    u8 motion_history[0xF0];
    s32 net_limits;
    u8 pad114[0xDC];
    vu0_q f1F0;
    vu0_q f200;
    vu0_q f210;
    vu0_q f220;
    u8 pad230[0x40];
    vu0_q f270;
    vu0_q f280;
    u8 blend_start[0x10];
    u8 blend_offset[0x10];
    s32 moby;
    u8 pad2B4[0xC];
    s32 f2C0;
    u8 pad2C4[0x10];
    s32 f2D4;
    s32 flags;
    s16 kind;
    u8 pad2DE[6];
    s16 f2E4;
    u8 pad2E6[0xE];
    s32 blend_frames;
    u8 pad2F8[0x2C];
    s32 class_data;
    u8 pad328[8];
    s32 f330;
    s32 f334;
    u8 pad338[8];
} Vehicle;

typedef struct OnlineSessionState {
    u8 pad0[0x218];
    s32 f218;
} OnlineSessionState;

typedef struct Type3 {
    s32 f0;
    u8 pad4[0xD];
    u8 f11;
    u8 pad12[0x1E];
    s32 f30;
    u8 pad34[0x14];
    s32 f48;
} Type3;

typedef struct MatchMode {
    s32 f0;
} MatchMode;

s32 vehicle_state_count = 0;
extern MatchMode D_L01_0021E8A4;
extern s32 vehicle_class_data[];
extern u8 vehicle_state_pool_short[];
extern OnlineSessionState online_session_state_pal[];
extern void *moby_get_reaction_vars(void *);
extern void *vehicle_state_construct(void *arg0);
extern s32 vehicle_class_data_register(void *arg0);
extern void func_L01_006ACC28(void *arg0);
extern void moby_set_skin_bits(void *arg0, s32 arg1);
extern void vehicle_net_history_reset(void *arg0, void *arg1, s32 arg2);

// Allocate the next 0x340-byte object for moby, link it to moby and to its slot entry, and copy moby's fields.
void *vehicle_state_create(void *arg0, void *moby) {
    u8 *moby_bytes;
    s32 entry_index;
    u8 *entry;
    Vehicle *object;
    OnlineSessionState *base;
    Type3 *v;

    moby_bytes = moby;
    entry_index = vehicle_class_data_register(arg0);
    entry = (u8 *)vehicle_class_data[entry_index];
    object = (Vehicle *)vehicle_state_construct(vehicle_state_pool_short + vehicle_state_count * 0x340);
    *(s32 *)(moby_bytes + 0x90) = (s32)object;
    *(s32 *)((u8 *)object + 0x324) = (s32)entry;
    {
        s32 next = vehicle_state_count + 1;
        object->kind = entry_index;
        object->moby = (s32)moby_bytes;
        object->net_id = next | 0x2000000;
    }
    object->f2E4 = *(u16 *)(moby_bytes + 0xB2);
    if (D_L01_0021E8A4.f0 == 1) {
        moby_set_skin_bits(moby_bytes, 0xA);
        object->f2D4 = *(s32 *)(entry + 0x10);
    } else {
        moby_set_skin_bits(moby_bytes, 0);
        object->f2D4 = 0x32;
        *(s32 *)(*(u8 **)(moby_bytes + 0xAC) + 0x10) = 0;
    }
    object->flags = *(s32 *)(entry + 0xC);
    object->f270 = *(vu0_q *)(moby_bytes + 0x10);
    object->f280 = *(vu0_q *)(moby_bytes + 0xF0);
    object->net_limits = (s32)(entry + 0x60);
    object->f210 = *(vu0_q *)(moby_bytes + 0x10);
    object->f220 = *(vu0_q *)(moby_bytes + 0xF0);
    object->f1F0 = *(vu0_q *)(moby_bytes + 0x10);
    {
        vu0_q t = *(vu0_q *)(moby_bytes + 0xF0);
        qzero_f4((u8 *)object + 0x290);
        object->f200 = t;
    }
    qzero_f4((u8 *)object + 0x2A0);
    base = online_session_state_pal;
    object->blend_frames = 0;
    object->f2C0 = base->f218;
    vehicle_net_history_reset(object->motion_history, moby_bytes + 0x10, base->f218);
    *(s32 *)((u8 *)object + 0x330) = 0;
    *(s32 *)((u8 *)object + 0x334) = 0;
    vehicle_state_count = vehicle_state_count + 1;
    func_L01_006ACC28(entry);
    v = (Type3 *)moby_get_reaction_vars(moby_bytes);
    if (v != 0) {
        v->f11 = 0;
        v->f48 = 6;
        v->f30 = 0;
        v->f0 = 0;
    }
    return object;
}
