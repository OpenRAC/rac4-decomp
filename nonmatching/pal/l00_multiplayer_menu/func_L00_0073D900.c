/* cflags: -fno-schedule-insns */
/* PAL SCES_532.85 near miss.
 * BYTES 9/160 (7 words differ). The flag array and alternate tint exchange registers s3 and s4. Both call
 * relocations match.
 * Improves the prior 51/160. The branch-likely and pre-call method-table load now agree. The roster count and
 * permutation helpers use canonical func_L00_00764D50 and func_L00_00764D58, mapped to PAL L00 00769D60 and
 * 00769D68.
 * Run python3 tools/check_func.py --version pal func_L00_0073D900
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0073D900.c --diff.
 */
#include "common.h"

extern s32 func_L00_00764D50(void);
extern s32 func_L00_00764D58(s32);

typedef struct Obj3D900 Obj3D900;
typedef struct {
    u8 pad0[0x64];
    void (*f64)(Obj3D900 *, s32);
} Vt3D900;
struct Obj3D900 {
    u8 pad0[0x58];
    Vt3D900 *f58;
};

// Recolor the eight roster widgets from the flag bytes at +0x2EC.
typedef struct {
    u8 pad00[0xC4];
    Obj3D900 *widgets[8];
    u8 padE4[0x2EC - 0xE4];
    u8 flags[0x14];
} RosterTintPage;

void func_L00_0073D900(RosterTintPage *page) {
    Obj3D900 **slot;
    u8 *flags;
    s32 i;
    u32 alt;

    slot = page->widgets;
    flags = page->flags;
    i = 0;
    alt = 0x70B6AB9E;
    while (i < func_L00_00764D50()) {
        Vt3D900 *vt;
        s32 n;
        u32 color;

        vt = (*slot)->f58;
        n = func_L00_00764D58(i++);
        color = 0x80404040;
        if (flags[n] != 0) {
            color = alt;
        }
        vt->f64(*slot, (s32)color);
        slot += 1;
    }
}
