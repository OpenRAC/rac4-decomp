#include "common.h"

typedef struct {
    u8 pad0[0x300];
    u8 f300;
    u8 pad301[3];
} Type1;

extern s32 func_00505B20(void);

extern s32 D_0021DE10;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern Type1 D_1F87F0[];
extern u8 D_30B358[];

static inline s32 get_count(u8 *list)
{
    return *(s32 *)(list + 0x50);
}

static inline u8 *get_elem(u8 *list, s32 idx)
{
    if (idx < 0) {
        idx = *(s32 *)(list + 0x54);
    }
    if (idx < 0) {
        return 0;
    }
    return *(u8 **)(list + 0x34) + idx * 0x18;
}

/* Find the matching active entry index for the current level in the player's list. */
s32 func_004BF7D8(void)
{
    u8 *object;
    s32 ret;
    s32 i;
    s32 idx;
    s32 flags;

    object = D_30B358 + func_00505B20() * 0x258;
    ret = -1;
    idx = (D_0021DE10 - 1) % 20;
    flags = ((Type1 *)(idx * sizeof(Type1) + (u32)D_1F87F0))->f300;
    if (((flags >> 3) & 1) == 0) {
        for (i = 0; i < get_count(object + 0x1EC); i++) {
            u8 *elem;
            u8 *item;
            s32 val;

            elem = get_elem(object + 0x1EC, i);
            item = *(u8 **)(elem + 8);
            val = *(s32 *)(item + 4);
            if (D_0021EDD4 == 0 && D_0021EDD8 == 1) {
                val += 0x14;
            }
            if (val == D_0021DE10 && *(s32 *)(item + 8) == 0) {
                ret = i;
            }
        }
    }
    return ret;
}
