#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Type1;

typedef struct {
    u8 pad0[10];
    u8 points;
    u8 padB;
} Type2;

typedef struct {
    Type2 entries[64];
    u8 pad300[4];
} Type3;

extern Type3 level_progress[];
extern s32 func_0054AB08(s32, s32);
extern void *func_0054A998(s32);

/* Sum the points for qualifying uncompleted entries. */
s32 func_004FC518(void)
{
    s32 level, index;
    s32 points = 0;

    for (level = 1; level < 16; ++level) {
        for (index = 0; index < 64; ++index) {
            Type2 *entry = (Type2 *)((u8 *)level_progress + (index * 12 + ((level - 1) % 20) * 0x304));

            if ((s32)entry->points - 1 >= 0) {
                if (((Type1 *)func_0054A998(func_0054AB08(level, index)))->f18 != 0)
                    continue;
                if ((level == 1 || level == 21) && index < 9)
                    continue;
                {
                    Type2 *current = (Type2 *)((u8 *)level_progress + (index * 12 + ((level - 1) % 20) * 0x304));
                    s32 earned = current->points;
                    earned += points;
                    points = earned;
                }
            }
        }
    }
    return points;
}
