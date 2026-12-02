/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85. BYTES 4/224 (2 words). The final two loads at offsets 0xA4 and 0xAC are reversed.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_005463A8 nonmatching/pal/l00_multiplayer_menu/func_L00_005463A8.c --diff
 */
#include "common.h"

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} Type1;
extern s32 func_L00_00534888(Type1 *, u8 **);
extern s32 func_L00_00535FB0(s32, s32, s32);
extern void func_L00_00535E08(u8 **, s32, s32, s32, s32);
extern void *func_0011A370(void *, const void *, unsigned int);

s32 func_L00_005463A8(Type1 *value, u8 **out, s32 tag, s32 klass)
{
    s32 length;
    s32 size;
    u8 *p;

    if (value == NULL) {
        return 0;
    }
    if (tag == 3) {
        return func_L00_00534888(value, out);
    }
    length = value->length;
    size = func_L00_00535FB0(0, length, tag);
    if (out == NULL) return size;
    {
        p = *out;
        func_L00_00535E08(&p, (u32)(tag - 16) < 2, length, tag, klass);
        func_0011A370(p, value->data, value->length);
        p += value->length;
        *out = p;
    }
    return size;
}
