/* Not matched: PAL SCES_532.85.
 * Exact, but only with two steering locals (slot, last).
 * Matches only through two steering locals: `slot = i;` at the top of the loop body (i only drives the loop),
 * and the named index `last = slot - 1;` before `&out->f0[last]`. Without both, BYTES 247/768 (83 words differ);
 * without `slot` only, BYTES 246/768; without `last` only (`&out->f0[slot - 1]`), BYTES 13/768 (4 words differ).
 * Reproduce: python3 tools/check_func.py --version pal func_L00_006FB220 nonmatching/pal/shared/func_L00_006FB220.c --diff
 */
#include "common.h"

typedef struct {
    u8 f0[2];
    u8 f2[2];
    u8 f4[2];
    u8 f6[2];
    u8 f8[0x14 - 0x8];
} Type1;

typedef struct {
    Type1 f0[4];
    u8 f50[0x11];
} Type2;

extern u8 D_004CF338[];
extern void func_00453F30(void *, const void *, u32);
extern s32 func_L00_006F7110(u8 *buf, s32 *bitpos, u8 nbits);
extern f32 func_00135770(f32);

/* Decodes the four slots written by func_L00_006FAF00: for each slot set in mask, flips the bits of the previous
 * slot's word named by up to three nibbles, or reads four raw nibbles; returns the number of bytes consumed. */
s32 func_L00_006FB220(u8 mask, Type2 *out) {
    u8 buf[0x30];
    u16 val;
    s32 pos;
    s32 prev;
    s32 i;
    s32 slot;
    s32 j;
    s32 saved;
    s32 ok;
    s32 n;
    u8 *bits;
    Type1 *rec;
    s32 last;

    func_00453F30(buf, out, 0x30);
    func_00453F30(&out->f0[0], D_004CF338, 0x14);
    func_00453F30(&out->f0[1], D_004CF338, 0x14);
    func_00453F30(&out->f0[2], D_004CF338, 0x14);
    func_00453F30(&out->f0[3], D_004CF338, 0x14);
    func_00453F30(out->f0[0].f6, &buf[0], 2);
    func_00453F30(out->f0[1].f6, &buf[2], 2);
    func_00453F30(out->f0[2].f6, &buf[4], 2);
    func_00453F30(out->f0[3].f6, &buf[6], 2);
    bits = buf + 8;
    prev = 0xFFFF;
    pos = 0;
    val = prev;
    for (i = 0; i < 4; i++) {
        slot = i;
        if (slot > 0) {
            last = slot - 1;
            rec = &out->f0[last];
            prev = rec->f2[0] | (rec->f2[1] << 8);
        } else {
            pos = 0;
        }
        val = prev;
        if ((mask >> slot) & 1) {
            saved = pos;
            j = 0;
            do {
                j++;
                val ^= 1 << func_L00_006F7110(bits, &pos, 4);
                ok = func_L00_006F7110(bits, &pos, 1) != 0;
            } while (!ok && j < 3);
            if (j == 3 && !ok) {
                pos = saved;
                val = 0;
                val |= func_L00_006F7110(bits, &pos, 4) << 12;
                func_L00_006F7110(bits, &pos, 1);
                val |= func_L00_006F7110(bits, &pos, 4) << 8;
                func_L00_006F7110(bits, &pos, 1);
                val |= func_L00_006F7110(bits, &pos, 4) << 4;
                func_L00_006F7110(bits, &pos, 1);
                val |= func_L00_006F7110(bits, &pos, 4);
            }
        }
        func_00453F30(out->f0[slot].f2, &val, 2);
    }
    n = (s32)func_00135770(pos * 0.125f) + 8;
    func_00453F30(out->f50, buf + n, 0x11);
    return n;
}
