#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern void func_L00_0066CCE8(void *, s32);
extern void capture_point_hide_links(void *);
extern u8 *moby_array;
extern u8 *capture_node_hooks;

/* Hides the node and its linked objects and clears their collision, telling the class 0x261E
   object's handler; with the flag set it also hides the two objects linked by index. */
void node_hide(u8 *node, s32 hide_indexed) {
    u8 *pvars = *(u8 **)(node + 0xAC);
    s32 i;

    if (*(u8 **)(pvars + 0xC) != 0) {
        *(u16 *)(*(u8 **)(pvars + 0xC) + 0x34) |= 0x41;
        *(u16 *)(*(u8 **)(pvars + 0xC) + 0x34) &= 0xEFFF;
        *(s32 *)(*(u8 **)(pvars + 0xC) + 0x98) = 0;
        func_L00_0066CCE8(*(u8 **)(pvars + 0xC), 1);
    }
    if (*(u8 **)(pvars + 0x20) != 0) {
        u8 *q = *(u8 **)(*(u8 **)(pvars + 0x20) + 0xAC);
        if (q != 0) {
            *(s16 *)(q + 0x16) = 1;
        }
        *(u16 *)(*(u8 **)(pvars + 0x20) + 0x34) |= 0x41;
    }
    if (*(u8 **)(pvars + 0x24) != 0) {
        *(u16 *)(*(u8 **)(pvars + 0x24) + 0x34) |= 0x41;
    }
    capture_point_hide_links(node);
    {
        s32 idx = *(s32 *)(pvars + 0x2F4);
        if (idx != -1) {
            u8 *p = moby_array + (idx << 8);
            if (p != 0 && *(s16 *)(p + 0xBC) == 0x261E && capture_node_hooks != 0) {
                void (*fn)(void *, s32) = *(void (**)(void *, s32))(capture_node_hooks + 0xC);
                if (fn != 0) {
                    fn(p, 0);
                }
            }
        }
    }
    if (hide_indexed != 0) {
        for (i = 0; i < 2; i++) {
            s32 idx;
            if (i == 0) {
                idx = *(s32 *)(pvars + 0x2B8);
            } else {
                idx = *(s32 *)(pvars + 0x2F8);
            }
            if (idx != -1) {
                u8 *p = moby_array + (idx << 8);
                if (p != 0) {
                    void **cb = func_L00_005DEBD0(*(s16 *)(p + 0xBC), 7, 0xC);
                    if (cb != 0) {
                        ((void (*)(void *))cb[2])(p);
                    }
                    *(s32 *)(p + 0x98) = 0;
                    *(u16 *)(p + 0x34) = (*(u16 *)(p + 0x34) | 0x41) & 0xEFFF;
                    func_L00_0066CCE8(p, 1);
                }
            }
        }
    }
    *(s32 *)(node + 0x98) = 0;
    *(u16 *)(node + 0x34) = (*(u16 *)(node + 0x34) | 0x41) & 0xEFFF;
    func_L00_0066CCE8(node, 1);
}
