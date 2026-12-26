/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 f4;
    u8 pad5[7];
    s32 fC;
    f32 f10[3];
    f32 f1C[3];
} ShotRecord;

extern u8 weapon_get_omega_mod(s32, s32);

/* Populate the position, direction and metadata of a type-eight record. */
void shot_record_fill_type_eight(u8 *obj, ShotRecord *record)
{
    u8 *state;
    u8 *owner;
    u8 *anchor;
    vu0_q relative;
    vu0_q offset;

    if (record->kind != 8) {
        return;
    }
    state = *(u8 **)(obj + 0xAC);
    vec_unpack(record->f10, *(vu0_q *)state);
    if (obj[0x67] != 0) {
        vec_unpack(record->f1C, *(vu0_q *)(state + 0x10));
    } else {
        u8 *leader = *(u8 **)(state + 0x64);
        u8 *leaderState = *(u8 **)(leader + 0xAC);
        vu0_q direction = *(vu0_q *)(leaderState + 0x10);
        vec_unpack(record->f1C, direction);
    }
    owner = *(u8 **)(state + 0x48);
    record->f4 += weapon_get_omega_mod(*(s32 *)(owner + 0x26E4), 2) * 10;
    record->fC = *(s32 *)(state + 0x4C);
    anchor = *(u8 **)(state + 0x60);
    if (anchor != NULL) {
        vu0_q anchorPos = *(vu0_q *)(anchor + 0x10);
        relative = *(vu0_q *)(state + 0x30);
        __asm__("vsub.xyz %0, %1, %2"
                : "=j"(relative) : "0"(relative), "j"(anchorPos));
        offset = relative;
        vec_unpack(record->f10, offset);
    }
}
