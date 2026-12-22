/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"

extern void *func_004033B0(u32 size);
extern s32 func_003FE6C0(u8 *object);
extern void func_003FD508(void *record);
extern const char D_003CCEC0[];

s32 func_003FF720(PalRecordObject **object)
{
    PalRecordObject *p = (PalRecordObject *)func_004033B0(sizeof(PalRecordObject));
    *object = p;
    if (p == NULL) {
        return 0x206;
    }
    func_003FE6C0((u8 *)p);
    func_003FD508(p->f14);
    p->f28 = D_003CCEC0;
    p->f2C = p;
    return 0;
}
