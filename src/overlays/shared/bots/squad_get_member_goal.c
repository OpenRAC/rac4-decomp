#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x1D0];
    u8 *members[4];
} Squad;

typedef struct {
    u8 pad0[0x10];
    s32 member_cuboids[4];
    u8 pad20;
    u8 uses_cuboids;
} Type2;

extern void *func_L00_005F2FB8(void);

extern s32 game_frame_count;
s32 level_cuboids = 0;
s32 level_cuboid_count = 0;

/* Returns the quadword at 0x30 of the entry of the table at `level_cuboids` picked by the index in the object, or the slot quadword at 0xB0 for arg0. */
u128 squad_get_member_goal(u32 arg0) {
    u8 *base;
    u8 *obj;
    Type2 *info;
    s32 v;
    s32 valid;

    base = func_L00_005F2FB8();
    valid = arg0 < 4;
    if (!valid) {
        arg0 = 0;
    }
    if (game_frame_count < 4) {
        *(u128 *)(base + arg0 * 16 + 0xB0) = *(u128 *)(((Squad *)base)->members[arg0] + 0x10);
    }
    obj = *(u8 **)(base + 0x24);
    if (obj != 0) {
        info = *(Type2 **)(obj + 0xAC);
        if (info->uses_cuboids != 0) {
            v = info->member_cuboids[arg0];
            if (v >= 0 && v < level_cuboid_count) {
                return *(u128 *)(level_cuboids + v * 128 + 0x30);
            }
        }
    }
    return *(u128 *)(base + arg0 * 16 + 0xB0);
}
