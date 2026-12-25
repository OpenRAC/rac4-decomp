/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void *func_00517808(void);
extern void *crypto_malloc(s32);
extern void crypto_new_ex_data(void *arg0, s32 arg1, s32 *arg2);

/* Clears a stream object, binds it to method, sets up its extra data and runs the method's
   create hook. Returns 1 on success, 0 if the allocation or the hook fails. */
s32 bio_init(void *bio, void *method) {
    s32 globals;
    void *ex_data;
    s32 created;
    s32 (*create_hook)(void *);

    globals = *(s32 *)func_00517808();
    *(void **)((u8 *)bio + 0x0) = method;
    *(s32 *)((u8 *)bio + 0x4) = 0;
    *(s32 *)((u8 *)bio + 0x8) = 0;
    *(s32 *)((u8 *)bio + 0xC) = 0;
    *(s32 *)((u8 *)bio + 0x14) = 0;
    *(s32 *)((u8 *)bio + 0x18) = 0;
    *(s32 *)((u8 *)bio + 0x1C) = 0;
    *(s32 *)((u8 *)bio + 0x20) = 0;
    *(s32 *)((u8 *)bio + 0x28) = 0;
    *(s32 *)((u8 *)bio + 0x24) = 0;
    *(s64 *)((u8 *)bio + 0x30) = 0;
    *(s64 *)((u8 *)bio + 0x38) = 0;
    *(s32 *)((u8 *)bio + 0x10) = 1;
    *(s32 *)((u8 *)bio + 0x2C) = 1;
    ex_data = crypto_malloc(8);
    *(void **)((u8 *)bio + 0x40) = ex_data;
    if (ex_data == 0) {
        return 0;
    }
    crypto_new_ex_data((void *)globals, (s32)bio, ex_data);
    create_hook = *(s32 (**)(void *))((u8 *)method + 0x1C);
    if (create_hook != 0) {
        created = create_hook(bio);
        if (created == 0) {
            return 0;
        }
    }
    return 1;
}
