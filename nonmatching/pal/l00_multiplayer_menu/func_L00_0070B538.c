/* PAL SCES_532.85 near miss. BYTES 44/732 (22 words differ).
 * First differing words at +0xC4, +0xCC, +0xD0, +0xD4.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0070B538__pal nonmatching/pal/l00_multiplayer_menu/func_L00_0070B538.c --diff
 */
#include "common.h"
typedef struct {
    s32 off, len;
} Chunk;
typedef struct {
    s32 id, off, len, xC, x10;
} Entry;
typedef struct {
    u8 *base, *x4, *x8;
    s32 xC;
    u8 *x10, *x14, *x18;
    s32 x1C;
    u8 *x20, *x24, *x28, *x2C, *x30, *x34, *x38, *x3C, *x40;
    s32 x44;
    u8 *end;
    s32 size;
} Layout;
typedef struct {
    Chunk first, chunks[73];
    Entry entries[44];
} Archive;
extern Layout D_003B16D0;
u8 D_L00_00220A6C = 0;
u8 *D_L00_00220A70 = NULL;
u8 *D_L00_00220A68 = NULL;
extern u8 *D_00240000[], *D_0021DE18, *D_0021DE14;
typedef struct {
    u8 pad[0xC3CC];
    s32 x, y, z;
} Table;
extern Table D_001C20C0;
extern u8 D_0036DED0[], D_003846D0[], D_0039AED0[];
extern struct {
    u8 pad[0x14];
    u8 *ptr;
} D_001721E0;
extern u8 *D_004D70E8[], *D_00220DD4, *D_0021DE34;
extern Entry *D_004D7268[], *D_004D7210[];
extern void func_00453E48(u8 *, s32);
extern void func_00163550(s32);
extern int func_001638B0(s32, u8 *, s32, s32, s32, s32, s32);
extern u8 *func_L00_00620E10(void);
extern void func_L00_00620F38(u8 *);
extern void func_L00_00778578(u8 *, s32);
extern void func_L00_007161B8(void);
extern void func_L00_0071C118(u8 *, s32);
void func_L00_0070B538__pal(void) {
    u8 *b, *p;
    Archive *arc;
    Entry *e;
    u8 **dst;
    s32 i;
    if (D_L00_00220A6C)
        return;
    D_0021DE18 = D_00240000[43];
    D_0021DE14 = D_0021DE18 - (11 * 1024 * 1024);
    func_00453E48(D_0021DE14, (11 * 1024 * 1024));
    D_003B16D0.base = D_0021DE14;
    D_003B16D0.end = D_0021DE18;
    func_00163550(1);
    b = D_0021DE18 - (8000 * 1024);
    func_00163550(1);
    func_001638B0(0, b, D_001C20C0.y + D_001C20C0.x, D_001C20C0.z, 0, 0, 0);
    D_L00_00220A70 = b;
    arc = (Archive *)b;
    D_003B16D0.x24 = b + arc->first.off;
    D_003B16D0.x28 = D_003B16D0.x24 + arc->first.len;
    D_003B16D0.x2C = b + arc->chunks[0].off;
    for (i = 0; i < 73; i++) {
        D_004D70E8[i] = b + arc->chunks[i].off;
        D_003B16D0.x30 = b + arc->chunks[i].off + arc->chunks[i].len;
    }
    D_L00_00220A68 = func_L00_00620E10();
    func_L00_00620F38(D_003B16D0.x24);
    D_003B16D0.x3C = b + arc->entries[0].off;
    for (i = 0; i < 44; i++) {
        if (i & 1)
            D_004D7268[i / 2] = &arc->entries[i];
        else
            D_004D7210[i / 2] = &arc->entries[i];
        D_003B16D0.x40 = b + arc->entries[i].off + arc->entries[i].len;
    }
    func_L00_00778578(D_0021DE14, 0xC8000);
    func_L00_007161B8();
    func_00453E48(D_0036DED0, 0x16800);
    func_00453E48(D_003846D0, 0x16800);
    func_00453E48(D_0039AED0, 0x16800);
    func_L00_0071C118(D_0021DE14 + 0xC8000, (2464 * 1024));
    D_001721E0.ptr = *(u8 **)(D_00220DD4 + 0x60) = D_0021DE34;
    D_003B16D0.size = D_003B16D0.end - D_003B16D0.base;
    D_003B16D0.xC = D_003B16D0.x10 - D_003B16D0.x8;
    D_003B16D0.x1C = D_003B16D0.x20 - D_003B16D0.x18;
    D_003B16D0.x44 = D_003B16D0.end - D_003B16D0.x40;
    D_L00_00220A6C = 1;
}
