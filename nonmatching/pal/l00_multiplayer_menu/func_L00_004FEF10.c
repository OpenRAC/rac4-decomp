/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. SIZE ours 252 / disc 264. Pointer-table setup and the key search are reconstructed. The base address and loop schedule still differ.
 * Compare from the PAL working checkout with tools/check_func.py --version pal.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_004FEF10
 * nonmatching/pal/l00_multiplayer_menu/func_L00_004FEF10.c --diff. */
#include "common.h"

typedef struct {
    s32 f0;
    u8 pad04[4];
    s64 f08;
    u8 pad10[0x18];
} PalMenuDispatchRecord;


extern s32 D_004996FC;
extern PalMenuDispatchRecord D_004990D0[];
extern PalMenuDispatchRecord *D_00466B50[];
extern s32 func_L00_00500430(const void *, const void *);
extern void func_001203C0(void *, u32, u32, s32 (*)(const void *, const void *));
extern void *func_L00_0051D060(const void *, const void *, u32, u32, s32 (*)(const void *, const void *));

PalMenuDispatchRecord *func_L00_004FEF10(u8 *bytes)
{
    PalMenuDispatchRecord query;
    PalMenuDispatchRecord *queryPointer = &query;
    PalMenuDispatchRecord **match;

    if (D_004996FC != 0) {
        s32 index;
        PalMenuDispatchRecord *record = &D_004990D0[34];
        PalMenuDispatchRecord **entry = &D_00466B50[34];

        D_004996FC = 0;
        for (index = 34; index >= 0; index--) {
            *entry-- = record--;
        }
        func_001203C0(D_00466B50, 35, sizeof(*entry), func_L00_00500430);
    }
    query.f08 = (s64)bytes[0] << 8 | (bytes[1] | 0x03000000);
    match = func_L00_0051D060(&queryPointer, D_00466B50, 35, sizeof(*match), func_L00_00500430);
    if (match != NULL && (*match)->f0 != 0) {
        return *match;
    }
    return NULL;
}
