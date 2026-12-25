/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_01E9C0B0(void *);
extern void net_free_mp(void *);
extern s32 net_context_count[];
extern void *net_context_head[];
extern void *net_context_tail[];

// Unlinks an object from a list, then frees its parts and the object itself.
void func_L00_005670A8(u8 *a0) {
    u8 *prev;
    u8 *next;

    prev = *(u8 **)(a0 + 0x4);
    next = *(u8 **)(a0 + 0x0);
    if (prev != NULL) {
        *(u8 **)prev = next;
        next = *(u8 **)(a0 + 0x0);
        prev = *(u8 **)(a0 + 0x4);
    } else {
        net_context_head[0] = next;
    }
    if (next != NULL) {
        *(u8 **)(next + 0x4) = prev;
    } else {
        net_context_tail[0] = prev;
    }
    func_01E9C0B0(a0 + 0x14);
    net_free_mp(*(void **)(a0 + 0x50));
    net_free_mp(a0);
    net_context_count[0] -= 1;
}
