/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"

extern void func_L00_00508310(s32, void *);
extern s32 x509_store_ctx_ex_data_methods[];
extern s32 x509_store_ctx_ex_data_count[];
extern void func_L00_0051A9E0(void);

// When `x509_store_ctx_ex_data_methods` is set, passes it and the address of func_L00_0051A9E0 + 0x10 to func_L00_00508310, clears both globals, and returns 1.
s32 func_L00_0052DB30(void) {
    if (x509_store_ctx_ex_data_methods[0] != 0) {
        func_L00_00508310(x509_store_ctx_ex_data_methods[0], (u8 *)func_L00_0051A9E0 + 0x10);
        x509_store_ctx_ex_data_methods[0] = 0;
        x509_store_ctx_ex_data_count[0] = 0;
    }
    return 1;
}
