/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* PAL donor: src/pal/game/crypto/ber_tokens_encode_backwards.c at 4df24763. */

typedef struct {
    void *data;
    u32 length;
    u32 tag;
    u8 *fC;
} Desc;

extern s32 ber_constructed_marker;
extern s32 der_find_set_insert_offset(s32 *, u8 *, u32, u8 *, u32);
extern void mem_copy_checked(void *, const void *, u32);
extern void mem_move_checked(void *, const void *, u32);
extern s32 ber_write_header_resident(u8 *buf, u32 *len, s32 a2, u32 tag, u8 *tagBytes, s32 a5, u32 length);

/* Encodes the descriptor list ending at descs[last] backwards into the end of buf (size bytes): values of a
 * primitive run, or each member of a constructed value by recursion, then the tag-length header in front.
 * *used gets the encoded size and *count the number of descriptors consumed. */
void ber_tokens_encode_backwards(u8 *buf, u32 *used, u32 size, s32 *count, Desc **descs, s32 last) {
    u32 hdr;
    s32 n;
    s32 moved;
    s32 i;

    *used = 0;
    moved = 0;
    if (descs[last]->tag == 0x103) {
        for (i = last - 1; descs[i]->data != &ber_constructed_marker; i -= n) {
            ber_tokens_encode_backwards(buf, &hdr, size - *used, &n, descs, i);
            if (descs[last]->data == (u8 *)&ber_constructed_marker + 1) {
                der_find_set_insert_offset(&moved, buf + size - (*used + hdr), hdr, buf + size - *used, *used);
                if (moved != 0) {
                    mem_move_checked(buf + size - (*used + hdr), buf + size - *used, moved);
                    ber_tokens_encode_backwards(buf + size - (*used + hdr) + moved, &hdr, hdr, &n, descs, i);
                }
            }
            *used += hdr;
        }
        *count = last - i + 1;
    } else {
        i = last;
        mem_copy_checked(buf + size - descs[last]->length, descs[last]->data, descs[last]->length);
        *used += descs[last]->length;
        while (i != 0 && (descs[i - 1]->tag & 0x800)) {
            i--;
            mem_copy_checked(buf + size - (*used + descs[i]->length), descs[i]->data, descs[i]->length);
            *used += descs[i]->length;
        }
        *count = last - i + 1;
        if ((descs[i]->tag & 0x1FF) == 0x100) {
            return;
        }
    }
    ber_write_header_resident(NULL, &hdr, 0, descs[i]->tag, descs[i]->fC, 0, *used);
    ber_write_header_resident(buf + size - (*used + hdr), &hdr, hdr, descs[i]->tag, descs[i]->fC, 0, *used);
    *used += hdr;
}
