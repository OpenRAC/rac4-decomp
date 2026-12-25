/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* checks the record at arg0, starts its setup calls and returns a status code */
typedef struct Type1 {
    u8 pad0[0x1C];
    void *context;
} Type1;

extern s32 func_0051E240(void);
extern s32 crypto_method_init(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 crypto_attrs_set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern void *func_L00_00520E90(void);

/* Binds the random generator and the DH method to the parameter set. Returns 0, 0x2721 without
   parameters or 0x2722 without a context. */
s32 crypto_dh_begin(Type1 *operation, s32 params) {
    s32 ret;
    void *method;

    ret = 0;
    if (params == 0) {
        ret = 0x2721;
    } else if (operation->context == 0) {
        ret = 0x2722;
    } else {
        crypto_attrs_set(params, 1, 2, 0, func_L00_00520E90(), 0, 0);
        method = (void *) func_0051E240();
        crypto_method_init(operation->context, method, params, 0, 0);
    }
    return ret;
}
