#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 w0;
    s32 w1;
} Pair;

extern s32 D_00221550__pal;
extern s32 joint_pool_base;
extern s32 joint_pool_next;
extern s32 joint_pool_free_count;
extern s32 D_00221560__pal;
extern s32 joint_pool_entry_count;
extern s32 D_00221568__pal;
extern s32 D_0022156C__pal;

/* Compacts the block pool: moves the blocks of live entries down over freed ones. */
void joint_pool_compact(void)
{
    s32 i;
    s32 slot;
    s32 last;

    if (D_00221568__pal < 0x400 - joint_pool_entry_count && D_00221560__pal < joint_pool_free_count) {
        return;
    }
    last = D_0022156C__pal;
    slot = *(u16 *)(last * 8 + D_00221550__pal + 4);
    for (i = last + 1; i < joint_pool_entry_count; i++) {
        u8 *entry = (u8 *)(i * 8 + D_00221550__pal);

        if (entry[7] == 0) {
            u8 *obj = *(u8 **)entry;
            u128 *src = *(u128 **)(obj + 0x58);
            s32 n;
            s32 j;

            n = entry[6];
            *(s32 *)(obj + 0x58) = joint_pool_base + slot * 64;
            *(u16 *)(i * 8 + D_00221550__pal + 4) = slot;
            for (j = 0; j < n; j++) {
                u128 *dst = (u128 *)(slot * 64 + joint_pool_base);

                slot++;
                dst[0] = src[j * 4 + 0];
                dst[1] = src[j * 4 + 1];
                dst[2] = src[j * 4 + 2];
                dst[3] = src[j * 4 + 3];
            }
            ((Pair *)D_00221550__pal)[last++] = ((Pair *)D_00221550__pal)[i];
        }
    }
    joint_pool_next = joint_pool_base + slot * 64;
    joint_pool_free_count = 0x3094 - slot;
    joint_pool_entry_count = last;
    D_0022156C__pal = 0x7FFFFFFF;
    D_00221568__pal = 0;
    D_00221560__pal = 0;
}
