/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* PAL donor: src/pal/game/crypto/ber_tokens_encoded_length.c at 3323b240. */

typedef struct {
    void *data;
    u32 length;
    u32 tag;
    u8 *fC;
} Desc;

extern s32 ber_constructed_marker;
extern s32 ber_write_header_resident(u8 *buf, u32 *len, s32 a2, u32 tag, u8 *tagBytes, s32 a5, u32 length);

/* Sums the encoded sizes of a descriptor list into *size and the number of entries used into *count;
   returns 0x802 on overflow. */
s32 ber_tokens_encoded_length(u32 *size, s32 *count, Desc **descs) {
    u32 sub;
    s32 n;
    s32 i;
    s32 ret;

    *size = 0;
    if (descs[0]->data == &ber_constructed_marker) {
        for (i = 1; descs[i]->tag != 0x103; i += n) {
            ret = ber_tokens_encoded_length(&sub, &n, &descs[i]);
            if (ret != 0) {
                return ret;
            }
            *size += sub;
            if (*size < sub) {
                return 0x802;
            }
        }
        *count = i + 1;
    } else {
        i = 0;
        while (descs[i]->tag & 0x800) {
            *size += descs[i]->length;
            if (*size < descs[i]->length) {
                return 0x802;
            }
            i++;
        }
        *size += descs[i]->length;
        if (*size < descs[i]->length) {
            return 0x802;
        }
        *count = i + 1;
        if ((descs[i]->tag & 0x1FF) == 0x100) {
            return 0;
        }
    }
    ber_write_header_resident(NULL, &sub, 0, descs[0]->tag, descs[0]->fC, 0, *size);
    *size += sub;
    if (*size < sub) {
        return 0x802;
    }
    return 0;
}
