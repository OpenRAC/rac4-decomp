/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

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
extern s64 func_L00_004FABB0(void);
extern s32 func_L00_004FAAC0(s32, s32, char *, s32);
extern void *func_L00_004F8888(void *, void *);
extern void *func_L00_004F8BE0(void *, void *);
extern void *func_L00_004FACD8(s32);
extern void *func_L00_004F8A38(void *, void *);
extern void func_L00_00519DC8(void *);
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
    pid = func_L00_004FABB0();

    func_L00_004FAAC0(5, 1, D_004AC340, 0x2AE);
    if (globals->thread_hash == 0) {
        func_L00_004FAAC0(6, 1, D_004AC340, 0x2B5);
        func_L00_004FAAC0(9, 1, D_004AC340, 0x2B6);
        if (globals->thread_hash == 0) {
            globals->thread_hash = func_L00_004F8888(D_004F8680, D_004F8698);
            func_L00_004FAAC0(10, 1, D_004AC340, 0x2BC);
            if (globals->thread_hash == 0) {
                return &D_004668E0;
            }
        } else {
            func_L00_004FAAC0(10, 1, D_004AC340, 0x2C9);
        }
    } else {
        lookup.pid = pid;
        state = func_L00_004F8BE0(globals->thread_hash, &lookup);
        func_L00_004FAAC0(6, 1, D_004AC340, 0x2D4);
    }

    if (state == 0) {
        state = func_L00_004FACD8(sizeof(ErrorState_004F86B0));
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
        func_L00_004FAAC0(9, 1, D_004AC340, 0x2EA);
        tmpp = func_L00_004F8A38(globals->thread_hash, state);
        func_L00_004FAAC0(10, 1, D_004AC340, 0x2F1);
        if (tmpp != 0) {
            func_L00_00519DC8(tmpp);
        }
    }
    return state;
}
