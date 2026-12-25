/* PAL near miss. BYTES 167/904 (74 words differ).
 * Check: python3 tools/check_func.py --version pal func_0049A630 nonmatching/pal/game/func_0049A630.c --diff */
#include "common.h"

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

extern Voice D_002F3A50[32];
extern Block D_002F3850[32];
extern u8 D_002F3D00[];
extern u8 D_002FD500[];
extern u8 D_00302100[];
extern Heap D_0023AC00[];
extern s32 D_0021DE98;

extern s32 func_00453E20(void *, s32, s32);
extern s32 func_00499FD0(s32);

void func_0049A630(void) {
    s32 i;
    u8 *data;
    u8 *other;
    u8 *late;
    Block *blocks;
    u8 busy;

    func_00453E20(D_002F3A50, 0, sizeof(D_002F3A50));
    func_00453E20(D_002F3850, 0, sizeof(D_002F3850));
    for (i = 0; i < 32; i++) {
        D_002F3A50[i].f4 = func_00499FD0(i);
    }
    blocks = D_002F3850;
    data = D_002F3D00;
    blocks[0].data = data;
    blocks[0].busy = 0;
    blocks[0].count = 2;
    other = D_002FD500;
    blocks[1].data = other;
    blocks[1].busy = 0;
    blocks[1].count = 1;
    other = D_00302100;
    blocks[2].data = other;
    blocks[2].busy = 0;
    blocks[2].count = 1;
    data = D_0023AC00[0].fC + 0x6C000;
    busy = D_0021DE98 > 0;
    blocks[3].data = data;
    blocks[3].count = 8;
    blocks[3].busy = busy;
    blocks[4].data = data + 0x26000;
    blocks[4].count = 4;
    blocks[4].busy = busy;
    blocks[5].data = data + 0x39000;
    blocks[5].count = 4;
    blocks[5].busy = busy;
    blocks[6].data = data + 0x4C000;
    blocks[6].count = 4;
    blocks[6].busy = busy;
    blocks[7].data = data + 0x5F000;
    blocks[7].count = 2;
    blocks[7].busy = busy;
    blocks[8].data = data + 0x68800;
    blocks[8].count = 2;
    blocks[8].busy = busy;
    blocks[9].data = data + 0x72000;
    blocks[9].count = 2;
    blocks[9].busy = busy;
    blocks[10].data = data + 0x7B800;
    blocks[10].count = 2;
    blocks[10].busy = busy;
    blocks[11].data = data + 0x85000;
    blocks[11].count = 2;
    blocks[11].busy = busy;
    blocks[12].data = data + 0x8E800;
    blocks[12].count = 2;
    blocks[12].busy = busy;
    blocks[13].data = data + 0x98000;
    blocks[13].count = 2;
    blocks[13].busy = busy;
    blocks[14].data = data + 0xA1800;
    blocks[14].count = 2;
    blocks[14].busy = busy;
    blocks[15].data = data + 0xAB000;
    blocks[15].count = 2;
    blocks[15].busy = busy;
    blocks[16].data = data + 0xB4800;
    blocks[16].count = 2;
    blocks[16].busy = busy;
    blocks[17].data = data + 0xBE000;
    blocks[17].count = 2;
    blocks[17].busy = busy;
    blocks[18].data = data + 0xC7800;
    blocks[18].count = 2;
    blocks[18].busy = busy;
    blocks[19].data = data + 0xD1000;
    blocks[19].count = 2;
    blocks[19].busy = busy;
    blocks[20].data = data + 0xDA800;
    blocks[20].count = 2;
    blocks[20].busy = busy;
    blocks[21].data = data + 0xE4000;
    blocks[21].count = 2;
    blocks[21].busy = busy;
    blocks[22].data = data + 0xED800;
    blocks[22].count = 2;
    blocks[22].busy = busy;
    data = D_0023AC00[0].f10 + 0x11C000;
    blocks[23].data = data;
    blocks[23].count = 2;
    blocks[23].busy = busy;
    blocks[24].data = data + 0x9800;
    blocks[24].count = 2;
    blocks[24].busy = busy;
    blocks[25].data = data + 0x13000;
    blocks[25].count = 2;
    blocks[25].busy = busy;
    blocks[26].data = data + 0x1C800;
    blocks[26].count = 2;
    blocks[26].busy = busy;
    blocks[27].data = data + 0x26000;
    blocks[27].count = 2;
    blocks[27].busy = busy;
}
