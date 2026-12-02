/* cflags: -ffast-math */
/* Not matching yet: SIZE ours 448 / disc 488. Packs the angle triplet and conditional coordinates. Packed extraction, scratch stores and scheduling differ.
 * Reproduce with python tools/check_func.py --version pal func_L00_006F2F98 nonmatching/pal/shared/func_L00_006F2F98.c --diff
 */
#include "common.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef int Quadword __attribute__((mode(TI)));

typedef union {
    Quadword packed;
    f32 xyz[4];
} Position;

typedef struct {
    s32 id;
    u8 pad04[0x1EC];
    Position position;
    f32 initialAngles[4];
    u8 pad210[0x20];
    f32 nextAngles[4];
    u8 pad240[0xA0];
    u8 flag;
} ActorEntry;

typedef struct {
    u8 flags;
    u8 pad01[3];
    s32 id;
    s32 slot;
    s16 angles[3];
    u16 coordinates[3];
} ActorMessage;

extern f32 func_004543B8(f32);
extern void func_L00_00703430(u8 *);

void func_L00_006F2F98(ActorEntry *entry, s32 slot, s32 first, s32 second, s32 next) {
    const f32 scale = 5215.18896484375f;
    ActorMessage data;
    f32 angleY, angleZ;

    if (next != 0) {
        data.angles[0] = (s16)(s32)(func_004543B8(entry->nextAngles[0]) * scale);
        angleY = func_004543B8(entry->nextAngles[1]) * scale;
        angleZ = entry->nextAngles[2];
    } else {
        Position pos;
        pos.packed = entry->position.packed;
        data.coordinates[0] = (u16)(s32)(MAX(MIN(pos.xyz[0], 1024.0f), 0.0f) * 64.0f);
        data.coordinates[1] = (u16)(s32)(MAX(MIN(pos.xyz[1], 1024.0f), 0.0f) * 64.0f);
        data.coordinates[2] = (u16)(s32)(MAX(MIN(pos.xyz[2], 1024.0f), 0.0f) * 64.0f);
        data.angles[0] = (s16)(s32)(func_004543B8(entry->initialAngles[0]) * scale);
        angleY = func_004543B8(entry->initialAngles[1]) * scale;
        angleZ = entry->initialAngles[2];
    }
    data.angles[1] = (s16)(s32)angleY;
    data.angles[2] = (s16)(s32)(func_004543B8(angleZ) * scale);
    data.id = entry->id;
    data.slot = slot;
    if (first != 0) {
        data.flags = 1;
    } else if (next != 0) {
        data.flags = 4;
    } else {
        data.flags = 0;
    }
    if (entry->flag != 0) {
        data.flags |= 8;
    }
    if (second != 0) {
        data.flags |= 2;
    }
    func_L00_00703430((u8 *)&data);
}
