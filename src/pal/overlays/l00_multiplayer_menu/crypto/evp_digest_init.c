/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/l00_hash_table.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    u8 f0[0xC];
    void (*initialize)(void *);
    u8 f10[0x28];
    s32 size;
    void (*prepare)(void *, void *);
    void *context;
} BufferConfig;

typedef struct {
    BufferConfig *config;
    u8 f4[4];
    s32 size;
    void *buffer;
} BufferState;

extern void *libc_memset(void *, s32, s32);
extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);

/* Configure the state buffer and run its initialization callbacks. */
s32 evp_digest_init(BufferState *state, BufferConfig *config) {
    if (config == NULL) {
        config = state->config;
    } else {
        state->config = config;
    }

    if (config == NULL) {
        ERR_put_error_pal(6, 0x71, 0x75, NULL, 0);
        return 0;
    }

    if (state->buffer == NULL || state->size < config->size) {
        if (state->buffer != NULL) {
            crypto_free(state->buffer);
        }
        state->buffer = crypto_malloc(config->size);
        if (state->buffer == NULL) {
            ERR_put_error_pal(6, 0x71, 0x21, NULL, 0);
            return 0;
        }
        libc_memset(state->buffer, 0, config->size);
    }
    state->size = config->size;

    if (config->prepare != NULL) {
        config->prepare(state->buffer, config->context);
    }
    config->initialize(state->buffer);
    return 1;
}
