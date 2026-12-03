/* cflags: -O2 -G0 -fno-opt-stack */
/* PAL SCES_532.85. BYTES 4/80 (4 words). The save and restore slots for the last argument and return address are exchanged.
 * The same score holds across all 13 PAL placements, with both references checked against their catalogue locations.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_003EA5A0 nonmatching/pal/shared/func_L01_003EA5A0.c --diff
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
extern Type2 *func_L01_003E7AA8(const void *, const void *, s32, void *, const void *, s32, s32, s32, s32);
extern void func_L01_003EA5F0(Type2 *);

Type2 *func_L01_003EA5A0(const void *a, const void *b, s32 c, void *d, const void *e, s32 f, s32 g, s32 h, s32 i)
{
    Type2 *object = func_L01_003E7AA8(a, b, c, d, e, 1, g, h, i);
    if (object == NULL) {
        return NULL;
    }
    {
        Type1 *data = object->fAC;
        object->fA8 = func_L01_003EA5F0;
        data->f44 = i;
    }
    return object;
}
