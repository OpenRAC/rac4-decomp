/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern s64 D_004F8680(s64 *thread);
extern s32 D_004F8698(s64 *left, s64 *right);
typedef struct ErrorState_004F86B0 {
    unsigned long pid;
    unsigned long err_buffer[16];
    char *err_data[16];
    s32 err_data_flags[16];
    const char *err_file[16];
    s32 err_line[16];
    s32 top;
    s32 bottom;
} ErrorState_004F86B0;
typedef struct ErrorGlobals_004F86B0 {
    u8 pad0[8];
    void *thread_hash;
} ErrorGlobals_004F86B0;
extern ErrorGlobals_004F86B0 *func_L00_00517808(void);
extern s64 crypto_thread_id(void);
extern s32 crypto_lock(s32, s32, char *, s32);
extern void *func_L00_004F8888(void *, void *);
extern void *lh_retrieve(void *, void *);
extern void *crypto_malloc(s32);
extern void *func_L00_004F8A38(void *, void *);
extern void err_state_free(void *);
extern s64 D_004F8680(s64 *);
extern s32 D_004F8698(s64 *, s64 *);
extern char D_004AC340[];
extern ErrorState_004F86B0 D_004668E0;

/* ERR_get_state: Find or allocate the current thread's error ring. Return the shared fallback if
 * allocation fails. */
void *func_L00_004F86B0(void) {
    ErrorState_004F86B0 *state = 0;
    ErrorState_004F86B0 lookup;
    ErrorState_004F86B0 *tmpp;
    ErrorGlobals_004F86B0 *globals;
    s32 i;
    unsigned long pid;

    globals = func_L00_00517808();
    pid = crypto_thread_id();

    crypto_lock(5, 1, D_004AC340, 0x2AE);
    if (globals->thread_hash == 0) {
        crypto_lock(6, 1, D_004AC340, 0x2B5);
        crypto_lock(9, 1, D_004AC340, 0x2B6);
        if (globals->thread_hash == 0) {
            globals->thread_hash = func_L00_004F8888(D_004F8680, D_004F8698);
            crypto_lock(10, 1, D_004AC340, 0x2BC);
            if (globals->thread_hash == 0) {
                return &D_004668E0;
            }
        } else {
            crypto_lock(10, 1, D_004AC340, 0x2C9);
        }
    } else {
        lookup.pid = pid;
        state = lh_retrieve(globals->thread_hash, &lookup);
        crypto_lock(6, 1, D_004AC340, 0x2D4);
    }

    if (state == 0) {
        state = crypto_malloc(sizeof(ErrorState_004F86B0));
        if (state == 0) {
            return &D_004668E0;
        }
        state->pid = pid;
        state->top = 0;
        state->bottom = 0;
        for (i = 0; i < 16; i++) {
            state->err_data[i] = 0;
            state->err_data_flags[i] = 0;
        }
        crypto_lock(9, 1, D_004AC340, 0x2EA);
        tmpp = func_L00_004F8A38(globals->thread_hash, state);
        crypto_lock(10, 1, D_004AC340, 0x2F1);
        if (tmpp != 0) {
            err_state_free(tmpp);
        }
    }
    return state;
}
