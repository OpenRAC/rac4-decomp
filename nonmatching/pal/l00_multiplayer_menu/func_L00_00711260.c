/* PAL SCES_532.85 near miss.
 * SIZE ours 208 / disc 200. The isolated object addresses the existing slot status globals differently.
 * The descending array cursor uses integer addresses so the final decrement never forms an invalid pointer.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00711260 nonmatching/pal/l00_multiplayer_menu/func_L00_00711260.c --diff
 */
#include "common.h"

typedef struct Entry {
    s32 f0;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[15];
    s32 f20;
    s32 f24;
    s32 f28;
} Entry;

extern u8 D_003F40B8[];
extern s32 D_003F41B8[];
extern Entry D_003B1738[];
extern u8 D_002234B8;
extern void func_L00_00713F30(void);

s32 D_L00_00220BC4 = 0;
u8 D_00220BCA = 0;
extern s32 D_L00_00220BCC;
extern u8 D_L00_00220BD4;
u8 D_00220BD5 = 0;
s32 D_00220BD8 = 0;
s32 D_00220BDC = 0;
s32 D_00220BE0 = 0;
s32 D_00220BE4 = 0;
u8 D_00220BE8 = 0;

/* Clear the pending-request words, the five slot records, and the menu flags. */
void func_L00_00711260(void) {
    u32 word;
    s32 i;
    s32 value;
    Entry *entry;
    Entry *end;
    s32 saved;

    word = (u32)D_003F41B8;
    D_003F40B8[0] = 0;
    D_00220BCA = 0;
    word += 4 * sizeof(s32);
    value = -1;
    i = 4;
    do {
        *(s32 *)word = value;
        i -= 1;
        word -= sizeof(s32);
    } while (i >= 0);
    D_L00_00220BCC = -1;
    D_00220BDC = -1;
    D_00220BE0 = -1;
    D_00220BE4 = -1;
    D_L00_00220BD4 = 0;
    D_00220BD5 = 0;
    D_00220BD8 = 0;
    D_00220BE8 = 0;
    D_002234B8 = 0;
    saved = D_L00_00220BC4;
    entry = D_003B1738;
    end = entry + 5;
    do {
        entry->f0 = -1;
        entry->f4 = 0;
        entry->f8 = 0;
        entry->fC = -1;
        entry->f10 = 0;
        entry->f20 = 0;
        entry->f24 = -1;
        entry->f28 = saved;
        entry += 1;
    } while (entry < end);
    func_L00_00713F30();
}
