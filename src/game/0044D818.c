/* cflags: */
/* C from the PAL source src/pal/game/0044DEC0.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct State {
    u8 enabled;
    u8 unknown1[3];
    s32 index;
    s32 selected;
    s32 selector;
    u8 unknown10[8];
    u64 primary_key;
    u64 current;
    u64 current_secondary;
    u64 key30;
    u64 key38;
    u8 unknown40[8];
    u64 key48;
} State;
typedef struct Entry {
    u8 prefix[0x10];
    u64 value;
    u8 tail[8];
} Entry;
extern State D_00239540;
extern s32 D_003D7A40[];
extern Entry D_003D7A80[];
extern u32 *D_00221E20;

/* Selects entry id of the second table: id 1 means the entry mapped from the current index (2 when none).
 * Queues a packet pointing at the entry when its value differs from the current secondary one. */
void func_0044D818(void *unused, s32 id)
{
    if (D_00239540.enabled == 0)
        return;
    if (id == 0)
        return;
    if (id == 1) {
        if (D_00239540.index == -1)
            id = 2;
        else
            id = D_003D7A40[D_00239540.index];
    }
    if (D_00239540.selector != id && D_00239540.current_secondary == D_003D7A80[id].value) {
        D_00239540.selector = id;
        return;
    }
    if (D_00239540.current_secondary == D_003D7A80[id].value)
        return;
    D_00221E20[0] = 0x30000002;
    D_00221E20[1] = (u32)&D_003D7A80[id];
    D_00221E20[2] = 0;
    D_00221E20[3] = 0x50000002;
    D_00239540.selector = id;
    D_00239540.current_secondary = D_003D7A80[id].value;
    D_00221E20 += 4;
}
