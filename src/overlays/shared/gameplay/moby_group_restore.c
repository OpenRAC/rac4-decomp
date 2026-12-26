#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern u8 *moby_array_start;

/* Restores the mobys listed in the pvars (all, or only one class when the argument is nonzero):
   classes 0x261F and 0x2628 get their handler called, others get their flags and collision back. */
void moby_group_restore(u8 *moby, s32 class_id) {
    s32 *slots;
    s32 i;
    u8 *member;
    u8 *member_class;
    void *interface_table;
    void (*callback)(void *);

    i = 0xF;
    slots = *(s32 **)(moby + 0xAC);
    do {
        if (*slots != -1) {
            member = moby_array_start + (*slots << 8);
            if (class_id == 0 || *(s16 *)(member + 0xBC) == class_id) {
                if (*(s16 *)(member + 0xBC) == 0x261F) {
                    interface_table = func_L00_005DEBD0(0x261F, 0, 0x18);
                    if (interface_table != 0) {
                        callback = *(void (**)(void *))((u8 *)interface_table + 0x14);
                        goto call;
                    }
                } else if (*(s16 *)(member + 0xBC) == 0x2628) {
                    interface_table = func_L00_005DEBD0(0x2628, 0, 0x20);
                    if (interface_table != 0) {
                        callback = *(void (**)(void *))((u8 *)interface_table + 0x10);
                    call:
                        if (callback != 0) callback(member);
                    }
                } else {
                    member_class = *(u8 **)(member + 0x24);
                    *(u16 *)(member + 0x34) &= 0xFFBE;
                    *(u16 *)(member + 0x34) |= *(u16 *)(member_class + 0x44) & 0x1000;
                    *(s32 *)(member + 0x98) = *(s32 *)(member_class + 0x10);
                }
            }
        }
        slots++;
        i--;
    } while (i >= 0);
}
