#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct Voice {
    s32 f0;
    s32 f4;
    u8 pad8[0xC];
} Voice;

typedef struct Block {
    s32 owner;
    u8 *data;
    s32 count;
    u8 busy;
} Block;

typedef struct Heap {
    u8 pad0[0xC];
    u8 *fC;
    u8 *f10;
} Heap;

extern Voice D_002F3950[32];
extern Block D_002F3750[32];
extern u8 D_002F3C00[];
extern Heap D_0023AB00[];
extern s32 current_level[1];

extern s32 fill_words(void *, s32, s32);
extern s32 func_00499298(s32);

/* Clears the voice and block tables, gives every voice its number's value, and hands out the 28 sound blocks: three in the
 * fixed buffer and 25 in two parts of the heap. A block's count is its size in steps of 0x4C00 bytes. */
void func_004998F8(void) {
    s32 i;
    s32 n;
    u8 *data;
    u8 busy;

    fill_words(D_002F3950, 0, sizeof(D_002F3950));
    fill_words(D_002F3750, 0, sizeof(D_002F3750));
    for (i = 0; i < 32; i++) {
        D_002F3950[i].f4 = func_00499298(i);
    }
    n = 0;
    data = D_002F3C00;
    D_002F3750[n].data = data;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = 0;
    n++;
    D_002F3750[n].data = data + 0x9800;
    D_002F3750[n].count = 1;
    D_002F3750[n].busy = 0;
    n++;
    D_002F3750[n].data = data + 0xE400;
    D_002F3750[n].count = 1;
    D_002F3750[n].busy = 0;
    n++;
    data = D_0023AB00[0].fC + 0x6C000;
    busy = current_level[0] > 0;
    D_002F3750[n].data = data;
    D_002F3750[n].count = 8;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x26000;
    D_002F3750[n].count = 4;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x39000;
    D_002F3750[n].count = 4;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x4C000;
    D_002F3750[n].count = 4;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x5F000;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x68800;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x72000;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x7B800;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x85000;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x8E800;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x98000;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0xA1800;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0xAB000;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0xB4800;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0xBE000;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0xC7800;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0xD1000;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0xDA800;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0xE4000;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0xED800;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    data = D_0023AB00[0].f10 + 0x11C000;
    D_002F3750[n].data = data;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x9800;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x13000;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x1C800;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
    D_002F3750[n].data = data + 0x26000;
    D_002F3750[n].count = 2;
    D_002F3750[n].busy = busy;
    n++;
}
