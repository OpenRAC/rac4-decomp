#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern void func_L00_0066CCE8(void *, s32);
extern u8 *moby_array;
extern u8 *match_rules;

/* Runs the disable callback on the two linked mobys of pvars +0x2B8 and +0x2F8 and hides them,
   then hides the other mobys the point is linked to. */
void capture_point_hide_links(u8 *moby) {
    s32 i;
    u8 *vars;

    vars = *(u8 **)(moby + 0xAC);
    for (i = 0; i < 2; i++) {
        s32 moby_index;
        u8 *linked_moby;
        void *methods;
        u8 *options;

        if (i == 0) {
            moby_index = *(s32 *)(vars + 0x2B8);
        } else {
            moby_index = *(s32 *)(vars + 0x2F8);
        }
        if (moby_index == -1) {
            continue;
        }
        linked_moby = moby_array + (moby_index << 8);
        methods = func_L00_005DEBD0(*(s16 *)(linked_moby + 0xBC), 7, 0xC);
        if (methods == 0) {
            continue;
        }
        options = match_rules;
        if ((*(s8 *)(options + 9) == 0 || *(s8 *)(options + 0xA) != 0) && options[0xD] != 0) {
            continue;
        }
        ((void (*)(void *))*(s32 *)((u8 *)methods + 8))(linked_moby);
        if (match_rules[0xD] != 0) {
            continue;
        }
        *(s32 *)(linked_moby + 0x98) = 0;
        *(u16 *)(linked_moby + 0x34) = (*(u16 *)(linked_moby + 0x34) | 0x41) & 0xEFFF;
        func_L00_0066CCE8(linked_moby, 1);
    }
    {
        s32 moby_index = *(s32 *)(vars + 0x2D4);
        if (moby_index != -1) {
            u8 *methods = moby_array + (moby_index << 8);
            *(s32 *)(methods + 0x98) = 0;
            *(u16 *)(methods + 0x34) = (*(u16 *)(methods + 0x34) | 0x41) & 0xEFFF;
            func_L00_0066CCE8(methods, 1);
        }
    }
    {
        s32 moby_index = *(s32 *)(vars + 0x2D0);
        if (moby_index != -1) {
            u8 *methods = moby_array + (moby_index << 8);
            *(s32 *)(methods + 0x98) = 0;
            *(u16 *)(methods + 0x34) = (*(u16 *)(methods + 0x34) | 0x41) & 0xEFFF;
            func_L00_0066CCE8(methods, 1);
        }
    }
    {
        s32 moby_index = *(s32 *)(vars + 0x2BC);
        if (moby_index != -1) {
            *(moby_array + (moby_index << 8) + 0x67) = 8;
        }
    }
    {
        s32 moby_index = *(s32 *)(vars + 0x2EC);
        if (moby_index != -1) {
            u8 *methods = moby_array + (moby_index << 8);
            if (methods != 0 && *(s16 *)(methods + 0xBC) == 0x10C3) {
                *(s32 *)(methods + 0x98) = 0;
                *(u16 *)(methods + 0x34) = (*(u16 *)(methods + 0x34) | 0x41) & 0xEFFF;
                func_L00_0066CCE8(methods, 1);
            }
        }
    }
}
