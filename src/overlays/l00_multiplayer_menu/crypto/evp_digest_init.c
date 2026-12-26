/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void func_004FAD28(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);

typedef struct {
    u8 pad0[0xC];
    void (*init)(void *);
    u8 pad10[0x28];
    s32 context_size;
    void (*set_param)(void *, s32);
    s32 param;
} DigestMethod;

typedef struct {
    DigestMethod *digest;
    u8 pad4[4];
    s32 buffer_size;
    void *state;
} DigestContext;

/* Reuse or allocate the buffer for the selected record, then invoke its callbacks. */
s32 evp_digest_init(DigestContext *arg0, DigestMethod *arg1)
{
    if (arg1 == 0) {
        arg1 = arg0->digest;
    } else {
        arg0->digest = arg1;
    }

    if (arg1 == 0) {
        ERR_put_error(6, 0x71, 0x75, 0, 0);
        return 0;
    }

    if (arg0->state == 0 || arg0->buffer_size < arg1->context_size) {
        if (arg0->state != 0) {
            func_004FAD28(arg0->state);
        }

        arg0->state = crypto_malloc(arg1->context_size);
        if (arg0->state == 0) {
            ERR_put_error(6, 0x71, 0x21, 0, 0);
            return 0;
        }

        libc_memset(arg0->state, 0, arg1->context_size);
    }
    arg0->buffer_size = arg1->context_size;

    if (arg1->set_param != 0) {
        arg1->set_param(arg0->state, arg1->param);
    }
    arg1->init(arg0->state);
    return 1;
}
