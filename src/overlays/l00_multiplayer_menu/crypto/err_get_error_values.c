/* cflags: @ee29 -O2 -G0 -mno-split-addresses -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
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

extern ErrState *ERR_get_state();
extern u8 err_missing_file_text[];
extern u8 err_missing_data_text[];

/* Reads the next entry of the 16-slot error ring, removing it when remove is set, and reports its
   file and line and its data text and flags. Returns the error code, or 0 if empty. */
s64 err_get_error_values(s32 remove, void **file, s32 *line, void **data, s32 *flags) {
    ErrState *state;
    s32 slot;
    s64 code;
    void *file_name;

    state = ERR_get_state();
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
                *file = err_missing_file_text;
                *line = 0;
            } else {
                *file = file_name;
                *line = state->lines[slot];
            }
        }
    }
    if (data != NULL) {
        if (state->data[slot] == 0) {
            *data = err_missing_data_text;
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
