#include "common.h"
#include "names/resident_data.h"

s32 func_0011A1B0(s32);
extern s32 libc_impure_ptr_view[];

/* Calls the reentrant locale query with the library's reentrancy structure. */
void func_0011A1C8(void) {
    func_0011A1B0(libc_impure_ptr_view[0]);
}
