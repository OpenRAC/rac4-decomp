/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BC8B0. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct ERR_STATE {
    unsigned long pid;
    unsigned long err_buffer[16];
    char *err_data[16];
    s32 err_data_flags[16];
    const char *err_file[16];
    s32 err_line[16];
    s32 top;
    s32 bottom;
} ERR_STATE;

typedef struct G {
    u8 pad0[8];
    void *thread_hash;
} G;

extern G *crypto_lib_state_get(void);
extern s64 crypto_thread_id(void);
extern s32 crypto_lock(s32, s32, char *, s32);
extern void *lh_new_ntsc(void *, void *);
extern void *lh_retrieve(void *, void *);
extern void *crypto_malloc_ntsc(s32);
extern void *lh_insert_ntsc(void *, void *);
extern void err_state_free(void *);
extern s64 func_L00_004F8680(s64 *);
extern s32 func_L00_004F8698(s64 *, s64 *);
extern char str_err_c[];
extern ERR_STATE ssl_error_state;

void *ERR_get_state(void) {
    ERR_STATE *ret = 0;
    ERR_STATE tmp;
    ERR_STATE *tmpp;
    G *g;
    s32 i;
    unsigned long pid;

    g = crypto_lib_state_get();
    pid = crypto_thread_id();

    crypto_lock(5, 1, str_err_c, 0x2AE);
    if (g->thread_hash == 0) {
        crypto_lock(6, 1, str_err_c, 0x2B5);
        crypto_lock(9, 1, str_err_c, 0x2B6);
        if (g->thread_hash == 0) {
            g->thread_hash = lh_new_ntsc(func_L00_004F8680, func_L00_004F8698);
            crypto_lock(10, 1, str_err_c, 0x2BC);
            if (g->thread_hash == 0) {
                return &ssl_error_state;
            }
        } else {
            crypto_lock(10, 1, str_err_c, 0x2C9);
        }
    } else {
        tmp.pid = pid;
        ret = lh_retrieve(g->thread_hash, &tmp);
        crypto_lock(6, 1, str_err_c, 0x2D4);
    }

    if (ret == 0) {
        ret = crypto_malloc_ntsc(sizeof(ERR_STATE));
        if (ret == 0) {
            return &ssl_error_state;
        }
        ret->pid = pid;
        ret->top = 0;
        ret->bottom = 0;
        for (i = 0; i < 16; i++) {
            ret->err_data[i] = 0;
            ret->err_data_flags[i] = 0;
        }
        crypto_lock(9, 1, str_err_c, 0x2EA);
        tmpp = lh_insert_ntsc(g->thread_hash, ret);
        crypto_lock(10, 1, str_err_c, 0x2F1);
        if (tmpp != 0) {
            err_state_free(tmpp);
        }
    }
    return ret;
}
