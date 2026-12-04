/* Not matching yet. BYTES 6/140 (2 words differ).
 * Differing instruction offsets include 0x4C, 0x50.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_00596E68 nonmatching/pal/shared/func_L00_00596E68.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x2F00];
    u8 *entry;
} ObjectEntry;

extern s32 D_0021E7B0;
extern ObjectEntry *D_00343E78[];
extern void func_00491360(void);
extern void func_L00_00609FA8(u8 *);
extern void func_L00_00679700(void);
extern void func_L00_0059ACB0(void);

void func_L00_00596E68(void)
{
    if (D_0021E7B0 != 0) {
        func_00491360();
    } else {
        s32 count = 9;
        ObjectEntry *object = D_00343E78[0];
        ObjectEntry **cursor = D_00343E78;
        do {
            cursor++;
            if (object != NULL && object->entry != NULL)
                func_L00_00609FA8(object->entry);
            count--;
            object = *cursor;
        } while (count >= 0);
    }
    func_L00_00679700();
    func_L00_0059ACB0();
}
