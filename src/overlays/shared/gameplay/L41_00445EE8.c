/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *match_rules;
extern s32 func_L00_005BCA78(s32);
extern void func_L00_005DD4A0(void *);
extern void func_L00_005E77D0(void *, s32, s32);
extern s32 moby_group_add_by_key(s32 arg0, s32 arg1);

// Acts on one object by its kind byte at +0x20: kind 0 flags it, kind 1 updates its float field when a helper matches.
void func_L41_00445EE8(u8 *obj) {
    u8 *sub;
    u8 *temp;

    sub = *(u8 **)(obj + 0xAC);
    switch (obj[0x20]) {
    case 0:
        temp = match_rules;
        if (temp[9] == 0 && temp[0x2F] == 0) {
            func_L00_005DD4A0(obj);
            return;
        }
        obj[0x30] = 0xFF;
        func_L00_005E77D0(obj, 1, -1);
        return;
    case 1:
        if (func_L00_005BCA78((s32)(sub + 0x44)) != 0) {
            moby_group_add_by_key((s32)obj, *(s32 *)(sub + 0x40));
            *(f32 *)(sub + 0x44) = 10.0f;
        }
        return;
    }
}
