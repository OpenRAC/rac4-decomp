/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85. BYTES 10/80 (5 words). Stores to object offset 0xA8 and data offset 0x44 are swapped. The epilogue save and restore order also differs.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_003EA5A0 nonmatching/pal/l01_dreadzone_station/func_L01_003EA5A0.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad[0x44];
    s32 f44;
} Type1;
typedef struct Type2 Type2;
struct Type2 {
    u8 pad[0xA8];
    void (*fA8)(Type2 *);
    Type1 *fAC;
};
extern Type2 *func_L01_003E7AA8(void *, void *, s32, s32, void *, s32, s32, s32, s32);
extern void func_L01_003EA5F0(Type2 *);

Type2 *func_L01_003EA5A0(void *a, void *b, s32 c, s32 d, void *e, s32 f, s32 g, s32 h, s32 i)
{
    Type2 *object = func_L01_003E7AA8(a, b, c, d, e, 1, g, h, i);
    if (object != NULL) {
        Type1 *data = object->fAC;
        object->fA8 = func_L01_003EA5F0;
        data->f44 = i;
        return object;
    }
    return NULL;
}
