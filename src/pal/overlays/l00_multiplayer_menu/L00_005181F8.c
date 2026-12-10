#include "common.h"

typedef struct {
    u8 pad00[0x80];
    s32 kind;
} CallbackData;

typedef struct {
    u8 pad00[0x1C];
    CallbackData *data;
} CallbackState;

typedef struct {
    s32 kind;
    const void *value;
} CallbackInput;

typedef struct {
    s32 f00;
    s32 length;
} CallbackOutput;

extern s32 func_L00_0051A8D0(CallbackData *, s32, const void *, s32);

s32 func_L00_005181F8(CallbackState *state, const CallbackInput *input, const CallbackOutput *output)
{
    const void *value = NULL;

    if (input != NULL) {
        value = input->value;
        if (value != NULL && input->kind != state->data->kind) {
            return 0x2727;
        }
    }
    return func_L00_0051A8D0(state->data, 0, value, output->length) ? 0 : 0x2711;
}
