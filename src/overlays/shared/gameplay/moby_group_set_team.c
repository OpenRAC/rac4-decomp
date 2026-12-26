#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern u8 *moby_array_start;

/* Applies a team to the up to 16 mobys listed in the pvars: calls the class handler for classes
   0x261F and 0x2628, and writes the team into bits 11-14 of +0x36 for others. */
void moby_group_set_team(void *moby, s32 team) {
    s32 *slots;
    s32 i;
    u8 *member;
    void (*callback)(void *, s32);
    void *interface_table;
    s16 class_id;
    u16 flags;

    i = 0xF;
    slots = *(s32 **)((u8 *)moby + 0xAC);
    do {
        if (*slots != -1) {
            member = moby_array_start + (*slots << 8);
            if (member != 0) {
                class_id = *(s16 *)(member + 0xBC);
                if (class_id == 0x261F) {
                    interface_table = func_L00_005DEBD0(0x261F, 0, 0x18);
                    if (interface_table != 0) {
                        callback = *(void (**)(void *, s32))((u8 *)interface_table + 0xC);
                        goto call;
                    }
                } else if (class_id == 0x2628) {
                    interface_table = func_L00_005DEBD0(0x2628, 0, 0x20);
                    if (interface_table != 0) {
                        callback = *(void (**)(void *, s32))((u8 *)interface_table + 0x4);
call:
                        if (callback != 0) {
                            callback(member, team);
                        }
                    }
                } else {
                    flags = *(u16 *)(member + 0x36);
                    if (flags & 0x8000) {
                        *(u16 *)(member + 0x36) = (flags & 0x87FF) | (team << 11);
                    }
                }
            }
        }
        slots++;
        i--;
    } while (i >= 0);
}
