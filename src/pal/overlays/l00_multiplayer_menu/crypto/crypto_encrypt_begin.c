#include "common.h"
#include "names/pal/levels.h"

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

extern s32 evp_encrypt_init(CallbackData *, s32, const void *, s32);

/* Starts encryption with the operation's cipher and the given key and IV. Returns 0, 0x2727 for
   a wrong key length or 0x2711 if setup fails. */
s32 crypto_encrypt_begin(CallbackState *state, const CallbackInput *input, const CallbackOutput *output)
{
    const void *value = NULL;

    if (input != NULL) {
        value = input->value;
        if (value != NULL && input->kind != state->data->kind) {
            return 0x2727;
        }
    }
    return evp_encrypt_init(state->data, 0, value, output->length) ? 0 : 0x2711;
}
