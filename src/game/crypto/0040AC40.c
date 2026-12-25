/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game_data.h"

/* PAL donor: src/pal/game/crypto/0040AC40.c at 4df24763. */

typedef struct {
    void *f0;
    u32 f4;
    u32 f8;
    u8 *fC;
} Desc;

extern s32 ber_constructed_marker;
extern s32 func_0040AF58(s32 *, u8 *, u32, u8 *, u32);
extern void func_00403330(void *, const void *, u32);
extern void func_00403358(void *, const void *, u32);
extern s32 func_0040E420(u8 *buf, u32 *len, s32 a2, u32 tag, u8 *tagBytes, s32 a5, u32 length);

/* Encodes the descriptor list ending at descs[last] backwards into the end of buf (size bytes): values of a
 * primitive run, or each member of a constructed value by recursion, then the tag-length header in front.
 * *used gets the encoded size and *count the number of descriptors consumed. */
void func_0040AC40(u8 *buf, u32 *used, u32 size, s32 *count, Desc **descs, s32 last) {
    u32 hdr;
    s32 n;
    s32 moved;
    s32 i;

    *used = 0;
    moved = 0;
    if (descs[last]->f8 == 0x103) {
        for (i = last - 1; descs[i]->f0 != &ber_constructed_marker; i -= n) {
            func_0040AC40(buf, &hdr, size - *used, &n, descs, i);
            if (descs[last]->f0 == (u8 *)&ber_constructed_marker + 1) {
                func_0040AF58(&moved, buf + size - (*used + hdr), hdr, buf + size - *used, *used);
                if (moved != 0) {
                    func_00403358(buf + size - (*used + hdr), buf + size - *used, moved);
                    func_0040AC40(buf + size - (*used + hdr) + moved, &hdr, hdr, &n, descs, i);
                }
            }
            *used += hdr;
        }
        *count = last - i + 1;
    } else {
        i = last;
        func_00403330(buf + size - descs[last]->f4, descs[last]->f0, descs[last]->f4);
        *used += descs[last]->f4;
        while (i != 0 && (descs[i - 1]->f8 & 0x800)) {
            i--;
            func_00403330(buf + size - (*used + descs[i]->f4), descs[i]->f0, descs[i]->f4);
            *used += descs[i]->f4;
        }
        *count = last - i + 1;
        if ((descs[i]->f8 & 0x1FF) == 0x100) {
            return;
        }
    }
    func_0040E420(NULL, &hdr, 0, descs[i]->f8, descs[i]->fC, 0, *used);
    func_0040E420(buf + size - (*used + hdr), &hdr, hdr, descs[i]->f8, descs[i]->fC, 0, *used);
    *used += hdr;
}
