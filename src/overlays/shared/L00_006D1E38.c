#include "common.h"

typedef struct {
    u8 pad0[0x8];
    s32 xp;
    u8 padC[0x8];
    f32 f14;
    u8 pad18[0x18];
    s32 level;
    s32 pad34;
    s32 next_xp;
} PlayerXp;

typedef struct {
    s16 val;
    s16 pad;
} XpEntry;

extern PlayerXp D_00171B40;
extern XpEntry D_004C4818[];

void func_L00_006D1E38(u8 *arg0) {
    if (D_00171B40.level == 0 || D_00171B40.next_xp == 0) {
        D_00171B40.f14 = (f32)D_00171B40.xp;
    }
    arg0[0x2FB8] = 0;
    *(s32 *)(arg0 + 0x2FBC) = 0;
    {
        XpEntry *entry = D_004C4818;
        s32 total = 0;
        s32 i = 0;
        do {
            if (i < 40) {
                total += entry->val;
            } else if (i < 90) {
                total += (i + 35) * 40;
            } else {
                total += (i - 40) * 100;
            }
            if (D_00171B40.xp < total) {
                break;
            }
            D_00171B40.next_xp = total;
            i++;
            entry++;
        } while (i < 999);
        D_00171B40.level = (s32)D_00171B40.f14;
        D_00171B40.next_xp = total - D_00171B40.next_xp;
    }
}
