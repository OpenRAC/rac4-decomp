#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 w0;
    s32 w1;
} Pair;

extern s32 joint_pool_entries;
extern s32 joint_pool_base;
extern s32 joint_pool_next;
extern s32 joint_pool_free_count;
extern s32 D_00221460;
extern s32 joint_pool_entry_count;
extern s32 D_00221468;
extern s32 D_0022146C;

/* Compacts the block pool: moves the blocks of live entries down over freed ones. */
void joint_pool_compact(void)
{
    s32 i;
    s32 slot;
    s32 last;

    if (D_00221468 < 0x400 - joint_pool_entry_count && D_00221460 < joint_pool_free_count) {
        return;
    }
    last = D_0022146C;
    slot = *(u16 *)(last * 8 + joint_pool_entries + 4);
    for (i = last + 1; i < joint_pool_entry_count; i++) {
        u8 *entry = (u8 *)(i * 8 + joint_pool_entries);

        if (entry[7] == 0) {
            u8 *obj = *(u8 **)entry;
            u128 *src = *(u128 **)(obj + 0x58);
            s32 n;
            s32 j;

            n = entry[6];
            *(s32 *)(obj + 0x58) = joint_pool_base + slot * 64;
            *(u16 *)(i * 8 + joint_pool_entries + 4) = slot;
            for (j = 0; j < n; j++) {
                u128 *dst = (u128 *)(slot * 64 + joint_pool_base);

                slot++;
                dst[0] = src[j * 4 + 0];
                dst[1] = src[j * 4 + 1];
                dst[2] = src[j * 4 + 2];
                dst[3] = src[j * 4 + 3];
            }
            ((Pair *)joint_pool_entries)[last++] = ((Pair *)joint_pool_entries)[i];
        }
    }
    joint_pool_next = joint_pool_base + slot * 64;
    joint_pool_free_count = 0x3094 - slot;
    joint_pool_entry_count = last;
    D_0022146C = 0x7FFFFFFF;
    D_00221468 = 0;
    D_00221460 = 0;
}
