/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BC6C8). */
/* OpenSSL's ERR_put_error (err.c), with the file name cut after its last '/' */
typedef struct ErrState {
    unsigned long pid;
    unsigned long err_buffer[16];
    char *err_data[16];
    s32 err_data_flags[16];
    const char *err_file[16];
    s32 err_line[16];
    s32 top;
    s32 bottom;
} ErrState;

extern void *func_L00_004F86B0(void);
extern void crypto_free(void *);

/* Pushes an error onto the calling thread's 16-entry ring: the packed library, function and
   reason code, the source file without its directory and the line, freeing old attached data. */
s32 ERR_put_error(s32 lib, s32 func, s32 reason, s32 file, s32 line) {
    ErrState *state;
    const char *base_name;
    s32 i;

    if (file != 0) {
        base_name = (const char *)file;
        i = 0;
        while (((const char *)file)[i] != 0) {
            if (((const char *)file)[i] == '/') {
                base_name = &((const char *)file)[i + 1];
            }
            i++;
        }
        file = (s32)base_name;
    }

    state = func_L00_004F86B0();
    state->top = (state->top + 1) % 16;
    if (state->top == state->bottom) {
        state->bottom = (state->bottom + 1) % 16;
    }
    state->err_buffer[state->top] = ((unsigned long)(lib & 0xFF) << 24) | ((unsigned long)(func & 0xFFF) << 12) | ((unsigned long)(reason & 0xFFF));
    state->err_file[state->top] = (const char *)file;
    state->err_line[state->top] = line;
    if (state->err_data[state->top] != 0 && (state->err_data_flags[state->top] & 1)) {
        crypto_free(state->err_data[state->top]);
        state->err_data[state->top] = 0;
    }
    state->err_data_flags[state->top] = 0;
}
