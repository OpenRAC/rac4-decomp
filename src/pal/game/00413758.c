/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void *func_004033B0(s32);
extern void func_00403308(void *, s32, s32);

s32 func_00413758__pal(void **out)
{
    void *table = func_004033B0(0xC);

    *out = table;
    if (table == NULL) {
        return 0x258;
    }
    func_00403308(table, 0, 0xC);
    return 0;
}
