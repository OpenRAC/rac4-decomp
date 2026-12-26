#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *func_L00_005DD000(s32, s32);
extern void func_L00_005DD4A0(void *);
extern void func_L00_005E4118(void *);
extern void path_mover_place_at_start(void *);
extern void *moby_list_take_stored(s32 arg0);
extern s32 *level_splines_short[];
extern s32 current_level;
extern u8 *moby_array;

/* Starts or continues an entry's slot: fills the slot record from the object and sets the entry's flags. */
s32 path_mover_update(u8 *moby) {
    u8 *vars;
    s32 first_time;
    s32 level;
    s32 slot;

    moby[0x30] = 0xFF;
    vars = *(u8 **)(moby + 0xAC);
    if ((moby[0xBE] ^ 1) & 1) {
        moby[0xBE] |= 1;
        first_time = 1;
    } else {
        first_time = 0;
    }
    if (first_time) return 1;
    level = current_level;
    if (moby[0x20] != 0) goto L3C4;

    if (*(s32 *)(vars + 0x114) == -1 && *(s32 *)(vars + 0x118) == *(s32 *)(vars + 0x114)) {
        func_L00_005DD4A0(moby);
        return 1;
    }
    {
        s32 path_index = *(s32 *)(vars + 0xE8);
        s32 n;
        s32 cur;
        u8 *q;
        u8 *p;

        if (path_index == -1) goto L328;
        n = *level_splines_short[path_index];
        if (n == 0) goto L328;
        cur = *(s32 *)(vars + 0x13C);
        if (!(cur < n)) goto L328;
        if (cur < 0) goto L328;
        moby[0x20] = 1;
        *(s32 *)(vars + 0xEC) = -1;
        slot = *(s32 *)(vars + 0x118);
        if (slot >= 0) goto L338;
        q = moby_list_take_stored(*(s32 *)(vars + 0x114));
        *(void **)(vars + 0x11C) = q;
        if (q == 0) {
            q = func_L00_005DD000(*(s32 *)(vars + 0x114), 0x80);
            *(void **)(vars + 0x11C) = q;
            if (q == 0) goto L328;
        }
        (*(u8 **)(vars + 0x11C))[0x30] = moby[0x30];
        *(u16 *)(*(u8 **)(vars + 0x11C) + 0x32) = *(u16 *)(moby + 0x32);
        (*(u8 **)(vars + 0x11C))[0x31] = 1;
        *(u64 *)(*(u8 **)(vars + 0x11C) + 0x38) = *(u64 *)(moby + 0x38);
        p = *(u8 **)(vars + 0x11C);
        if (*(s32 *)(p + 0x24) == 0) goto L328;
        func_L00_005E4118(p);
        goto L378;
    }

L328:
    func_L00_005DD4A0(moby);
    return 1;

L338:
    {
        u8 *m = moby_array + (slot << 8);
        u8 *m2;
        *(u8 **)(vars + 0x11C) = m;
        m[0x30] = moby[0x30];
        m2 = *(u8 **)(vars + 0x11C);
        *(s16 *)(m2 + 0x32) = (*(s16 *)(m2 + 0x32) < 0xFF) ? 0xFF : *(s16 *)(m2 + 0x32);
        *(s32 *)(vars + 0x114) = *(s16 *)(*(u8 **)(vars + 0x11C) + 0xBC);
    }

L378:
    {
        u32 class_id = *(u16 *)(*(u8 **)(vars + 0x11C) + 0xBC);
        if (class_id - 0x269B < 2) {
            *(s16 *)(vars + 0x110) = 0;
        } else {
            s32 scid = (s16)class_id;
            if (scid == 0x26A0 || scid == 0x212B || scid == 0x212C) {
                *(s16 *)(vars + 0x110) = 0;
            }
        }
    }
    path_mover_place_at_start(moby);
    level = current_level;

L3C4:
    if (level != 0xE && level != 0x22) return 0;
    moby[0x31] = 0;
    *(u16 *)(moby + 0x34) |= 3;
    *(u16 *)(*(u8 **)(vars + 0x11C) + 0x34) |= 2;
    *(u16 *)(*(u8 **)(vars + 0x11C) + 0x34) |= 1;
    (*(u8 **)(vars + 0x11C))[0x31] = 0;
    return 1;
}
