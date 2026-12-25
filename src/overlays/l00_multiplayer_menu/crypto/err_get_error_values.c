/* cflags: @ee29 -O2 -G0 -mno-split-addresses -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[8];
    s64 codes[16];
    s32 data[16];
    s32 data_flags[16];
    void *files[16];
    s32 lines[16];
    s32 top;
    s32 bottom;
} ErrState;

extern ErrState *func_L00_004F86B0();
extern u8 D_004AD230[];
extern u8 D_004AD238[];

/* Reads the next entry of the 16-slot error ring, removing it when remove is set, and reports its
   file and line and its data text and flags. Returns the error code, or 0 if empty. */
s64 err_get_error_values(s32 remove, void **file, s32 *line, void **data, s32 *flags) {
    ErrState *state;
    s32 slot;
    s64 code;
    void *file_name;

    state = func_L00_004F86B0();
    if (state->bottom == state->top) {
        return 0;
    }
    slot = (state->bottom + 1) % 16;
    code = state->codes[slot];
    if (remove != 0) {
        state->bottom = slot;
        state->codes[slot] = 0;
    }
    if (file != NULL) {
        if (line != NULL) {
            file_name = state->files[slot];
            if (file_name == NULL) {
                *file = D_004AD230;
                *line = 0;
            } else {
                *file = file_name;
                *line = state->lines[slot];
            }
        }
    }
    if (data != NULL) {
        if (state->data[slot] == 0) {
            *data = D_004AD238;
            if (flags != NULL) {
                *flags = 0;
            }
        } else {
            *data = (void *)state->data[slot];
            if (flags != NULL) {
                *flags = state->data_flags[slot];
            }
        }
    }
    return code;
}
