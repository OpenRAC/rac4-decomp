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
u8 D_0021E1F4 = 1;

/* Flips the setting bit of every entry of a list. */
static inline void flip(u8 *entry) {
    s32 i;

    for (i = 0; i < D_00222DE4; i++, entry += 0x20) {
        entry[0x1E] ^= 8;
    }
}

/* Copies the 14 bytes of the settings. */
static inline void copy(u8 *to, u8 *from) {
    s32 i;

    for (i = 13; i != -1; i--) {
        *to++ = *from++;
    }
}

/* Applies a changed display setting: flips the setting's flag bit on every entry of the entry lists, updates the matching
 * level value and remembers the new settings. */
void func_L00_00596838(s32 force) {
    s32 j;

    if (D_0021E1F4 != 0 || force != 0) {
        func_00453658(D_0021DE40, 0xE);
        D_0021E1F4 = 0;
    }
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
    copy(D_0021DE40, D_0021DE30);
}
