/* Not matching yet: SIZE ours 348 / disc 356 (tools/try_func.py func_L00_00596838 --diff). Not part of the build. */
#include "common.h"

typedef struct {
    s32 pad[5];
    s32 count;
} Game;

extern void func_00453658(void *, u32);
extern u8 D_0021DE30[8];
extern u8 D_0021DE40[8];
extern u8 *D_00222DD8;
extern s32 D_00222DE4;
extern u8 *D_00222E30[];
extern s32 D_002202CC;
extern Game D_00172160;
u8 D_0021E1F4 = 0;

static inline void flip(u8 *entry) {
    s32 i;

    for (i = 0; i < D_00222DE4; i++, entry += 0x20) {
        entry[0x1E] ^= 8;
    }
}

/* Applies a changed display setting: flips the setting's flag bit on every entry of the entry lists, updates the matching level value and remembers the new setting. */
void func_L00_00596838(s32 force) {
    s32 i;
    s32 j;
    u8 *from;
    u8 *to;

    if (D_0021E1F4 != 0 || force != 0) {
        func_00453658(D_0021DE40, 0xE);
        D_0021E1F4 = 0;
    }
    from = D_0021DE30;
    to = D_0021DE40;
    if (D_0021DE30[1] != D_0021DE40[1]) {
        flip(D_00222DD8);
        if (D_00172160.count > 1) {
            for (j = 1; j < D_00172160.count; j++) {
                flip(D_00222E30[j]);
            }
        }
    }
    if (D_0021DE30[7] != 0) {
        D_002202CC = 0xBE;
    } else {
        D_002202CC = 0x80;
    }
    for (i = 13; i != -1; i--) {
        *to++ = *from++;
    }
}
