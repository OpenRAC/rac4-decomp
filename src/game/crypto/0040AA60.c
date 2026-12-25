/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game_data.h"

/* PAL donor: src/pal/game/crypto/0040AA60.c at 3323b240. */

typedef struct {
    void *f0;
    u32 f4;
    u32 f8;
    u8 *fC;
} Desc;

extern s32 ber_constructed_marker;
extern s32 func_0040E420(u8 *buf, u32 *len, s32 a2, u32 tag, u8 *tagBytes, s32 a5, u32 length);

/* Sums the encoded sizes of a descriptor list into *size and the number of entries used into *count;
   returns 0x802 on overflow. */
s32 func_0040AA60(u32 *size, s32 *count, Desc **descs) {
    u32 sub;
    s32 n;
    s32 i;
    s32 ret;

    *size = 0;
    if (descs[0]->f0 == &ber_constructed_marker) {
        for (i = 1; descs[i]->f8 != 0x103; i += n) {
            ret = func_0040AA60(&sub, &n, &descs[i]);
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
        while (descs[i]->f8 & 0x800) {
            *size += descs[i]->f4;
            if (*size < descs[i]->f4) {
                return 0x802;
            }
            i++;
        }
        *size += descs[i]->f4;
        if (*size < descs[i]->f4) {
            return 0x802;
        }
        *count = i + 1;
        if ((descs[i]->f8 & 0x1FF) == 0x100) {
            return 0;
        }
    }
    func_0040E420(NULL, &sub, 0, descs[0]->f8, descs[0]->fC, 0, *size);
    *size += sub;
    if (*size < sub) {
        return 0x802;
    }
    return 0;
}
