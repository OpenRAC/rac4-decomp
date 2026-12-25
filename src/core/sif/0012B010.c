/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

extern s32 fs_call_sema;
extern void func_00126BC0(s32);

/* from rac2-decomp's func_0011DDC8 */
void func_0012B010(void) {
    func_00126BC0(fs_call_sema);
}
