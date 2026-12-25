/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct Type1 {
    s32 key;
    s32 f4;
    s32 f8;
} Type1;

typedef struct Type2 {
    s32 f0;
    Type1 ents[32];
} Type2;

extern s32 net_clock_get();
extern void func_01EBF100();

/* Looks up key in the 32-entry table; when absent, claims the first empty entry (`net_clock_get`) or reports a full table (func_01EBF100). */
s32 func_01EBB8E0(Type2 *t, s32 key)
{
    u32 i;
    u32 slot;
    s32 k;

    slot = 32;
    for (i = 0; i < 32; i++) {
        k = t->ents[i].key;
        if (k == key) {
            return 0;
        }
        if (k == 0 && slot == 32) {
            slot = i;
        }
    }
    if (slot != 32) {
        t->ents[slot].key = key;
        net_clock_get(&t->ents[slot].f4);
    } else {
        func_01EBF100(t->f0);
    }
    return 0;
}
