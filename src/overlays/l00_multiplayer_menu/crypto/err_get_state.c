/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s64 err_thread_state_hash(s64 *thread);
extern s32 err_thread_state_compare(s64 *left, s64 *right);
typedef struct ErrorState {
    unsigned long pid;
    unsigned long err_buffer[16];
    char *err_data[16];
    s32 err_data_flags[16];
    const char *err_file[16];
    s32 err_line[16];
    s32 top;
    s32 bottom;
} ErrorState;
typedef struct ErrorGlobals {
    u8 pad0[8];
    void *thread_hash;
} ErrorGlobals;
extern ErrorGlobals *crypto_lib_state_get(void);
extern s64 crypto_thread_id(void);
extern s32 crypto_lock(s32, s32, char *, s32);
extern void *lh_new(void *, void *);
extern void *lh_retrieve(void *, void *);
extern void *crypto_malloc(s32);
extern void *lh_insert(void *, void *);
extern void err_state_free(void *);
extern s64 err_thread_state_hash(s64 *);
extern s32 err_thread_state_compare(s64 *, s64 *);
extern char str_err_c[];
extern ErrorState ssl_error_state;

/* ERR_get_state: Find or allocate the current thread's error ring. Return the shared fallback if
 * allocation fails. */
void *ERR_get_state(void) {
    ErrorState *state = 0;
    ErrorState lookup;
    ErrorState *tmpp;
    ErrorGlobals *globals;
    s32 i;
    unsigned long pid;

    globals = crypto_lib_state_get();
    pid = crypto_thread_id();

    crypto_lock(5, 1, str_err_c, 0x2AE);
    if (globals->thread_hash == 0) {
        crypto_lock(6, 1, str_err_c, 0x2B5);
        crypto_lock(9, 1, str_err_c, 0x2B6);
        if (globals->thread_hash == 0) {
            globals->thread_hash = lh_new(err_thread_state_hash, err_thread_state_compare);
            crypto_lock(10, 1, str_err_c, 0x2BC);
            if (globals->thread_hash == 0) {
                return &ssl_error_state;
            }
        } else {
            crypto_lock(10, 1, str_err_c, 0x2C9);
        }
    } else {
        lookup.pid = pid;
        state = lh_retrieve(globals->thread_hash, &lookup);
        crypto_lock(6, 1, str_err_c, 0x2D4);
    }

    if (state == 0) {
        state = crypto_malloc(sizeof(ErrorState));
        if (state == 0) {
            return &ssl_error_state;
        }
        state->pid = pid;
        state->top = 0;
        state->bottom = 0;
        for (i = 0; i < 16; i++) {
            state->err_data[i] = 0;
            state->err_data_flags[i] = 0;
        }
        crypto_lock(9, 1, str_err_c, 0x2EA);
        tmpp = lh_insert(globals->thread_hash, state);
        crypto_lock(10, 1, str_err_c, 0x2F1);
        if (tmpp != 0) {
            err_state_free(tmpp);
        }
    }
    return state;
}
