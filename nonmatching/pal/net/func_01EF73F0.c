/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 10/156 (6 words differ).
 *
 * The previous PAL draft had the same byte verdict. This draft uses the shared copy signature
 * and preserves the canonical template symbol.
 *
 * Best candidate p7.c, BYTES 10/156 (six words), main net.text only. It names a bounded label
 * field, uses network_string.h for the existing copy helper, and preserves canonical US data
 * identity D_0019CEE8. The PAL address is 0x0019CF68. The hypothesis was that separating the
 * four zero stores into a chain would place them ahead of the marker and color. Splitting and
 * reversing groups instead moved additional stores around. The retained order still fails at
 * 0x60 through 0x74, where the generated marker/color stores precede BC/C0/F0/D4 clears. The
 * budget is exhausted; a source grouping that reverses just those two groups would unblock
 * this function.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EF73F0__pal nonmatching/pal/net/func_01EF73F0.c --diff
 */

#include "network_string.h"
extern char D_0019CEE8[];
typedef struct NetworkDefaults73 {
 u8 prefix[0x2c];
 s32 marker;
 u32 color;
 u8 pad34[4];
 char label[0x40];
 u8 pad78[0x3c];
 s32 mode;
 s32 enabled;
 f32 fraction;
 s32 fieldC0;
 s32 fieldC4;
 s32 fieldC8;
 s32 fieldCC;
 s32 fieldD0;
 s32 flagD4;
 s32 markerD8;
 u32 colorDC;
 u32 colorE0;
 s32 colorE4;
 s32 flagE8;
 s32 flagEC;
 s32 fieldF0;
} NetworkDefaults73;
/* BC is a float parsed by EF3164. Only six stores differ from retail; the copy helper retains its destination-pointer return. Other suffix field names record offsets without claiming original member names. */
/* Initializes a network record. */
void func_01EF73F0__pal(NetworkDefaults73 *p)
{
    func_01EEDCD0(p->label,D_0019CEE8,0x40);
    p->mode=14;
    p->enabled=1;
    p->marker=p->markerD8=-1;
    p->color=0xff0000ff;
    p->colorE0=p->colorDC=0xff00ff00;
    p->colorE4=-256;
    p->flagEC=p->flagE8=p->fieldD0=p->fieldCC=p->fieldC8=p->fieldC4=p->flagD4=p->fieldF0=p->fieldC0=p->fraction=0;
}
