#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Info {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 shared;
    u8 fA[2];
    s32 duration;
    s32 f10;
    u8 f14[0xC];
} Info;

typedef struct Slot {
    s32 id;
    u8 *object;
    s32 f8;
    s32 start;
    s32 held;
    s32 f14;
} Slot;

typedef struct Type3 {
    u8 pad[0x28];
    s32 f28;
} Type3;

extern s32 func_0047D4E8(void);
extern void func_004E2B60(s32, s32, s32, s32, s32);
extern Info notice_types[];
extern Slot squad_notices[];
extern s32 game_frame_count[1];
extern Type3 *extra_class_data[];
extern u8 D_00245EDB[];

typedef struct {
    u8 pad00[8];
    s16 id;
    s32 value;
} Request;

typedef struct Tint Tint;
extern Request *func_0047C950(u8 *);
extern void moby_set_tint(u8 *, s32, s32, Tint *);

/* Select a free or expired slot for an object, or replace the oldest entry. */
void func_0047D970(u8 *object, s32 arg)
{
    u8 *state = (u8 *)func_0047D4E8();
    Request *request;
    Slot *found;
    s32 i, index;

    if (state[1])
        return;
    request = func_0047C950(object);
    if (!request)
        return;
    found = 0;
    for (i = 0; i < 8; i++) {
        Slot *slot = &squad_notices[i];
        s32 duration = notice_types[squad_notices[i].id].duration;
        if ((squad_notices[i].held == 0 && duration > 0 &&
             game_frame_count[0] - squad_notices[i].start >= duration) ||
            game_frame_count[0] < squad_notices[i].start) {
            slot->object = 0;
            slot->id = 0;
            slot->f8 = -1;
            slot->held = 0;
            slot->start = 0;
            slot->f14 = -1;
        }
        if (squad_notices[i].id == 0) {
            found = &squad_notices[i];
        } else {
            if (squad_notices[i].id == request->id && notice_types[squad_notices[i].id].shared &&
                squad_notices[i].object == object) {
                return;
            }
            if (found == 0) {
                found = &squad_notices[i];
            } else if (found->id != 0 && squad_notices[i].start < found->start) {
                found = &squad_notices[i];
            }
        }
    }
    found->id = request->id;
    found->f8 = arg;
    found->object = object;
    found->start = game_frame_count[0];
    found->held = 0;
    found->f14 = request->value;
    moby_set_tint(object, 2, notice_types[found->id].f4, 0);
    index = notice_types[found->id].f10;
    if (index >= 0)
        func_004E2B60(extra_class_data[D_00245EDB[0]]->f28 + index * 32, 0, 0, 0, 0x400);
}
