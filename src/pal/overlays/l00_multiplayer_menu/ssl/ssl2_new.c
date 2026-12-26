/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_state.h"
#include "pal/menu_dispatch.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern void *libc_memset(void *, s32, u32);

void ssl2_clear(MenuState *state);

// Allocates and resets the state block.
s32 ssl2_new(MenuState *state)
{
    MenuStateBlock *block = crypto_malloc(sizeof(*block));
    if (block != NULL) {
        libc_memset(block, 0, sizeof(*block));
        block->f30 = NULL;
        block->f34 = NULL;
        state->f50 = block;
        ssl2_clear(state);
        return 1;
    }
    return 0;
}

/* Frees the SSLv2 state and its two buffers, clearing the block first, and nulls the pointer. */
void ssl2_free(MenuState *state)
{
    MenuStateBlock *block = state->f50;
    if (block->f30 != NULL) {
        crypto_free(block->f30);
    }
    if (block->f34 != NULL) {
        crypto_free(block->f34);
    }
    libc_memset(block, 0, sizeof(*block));
    crypto_free(block);
    state->f50 = NULL;
}

// Resets the state block while retaining its allocated buffers.
void ssl2_clear(MenuState *state)
{
    MenuStateBlock *block = state->f50;
    char *buffer = block->f30;
    void *auxiliaryBuffer = block->f34;
    libc_memset(block, 0, sizeof(*block));
    block->f30 = buffer;
    block->f34 = auxiliaryBuffer;
    block->f4 = 1;
    state->f48 = buffer;
    state->f0 = 2;
    state->f4C = 0;
    state->f50->f48 = 0;
}

/* Fallbacks for commands outside the two dispatch tables. */
s64 ssl2_ctrl(void *object, s32 command, u64 value, s32 selector)
{
    return 0;
}

s64 ssl2_ctx_ctrl(void *object, s32 command, u64 value, s32 selector)
{
    return 0;
}

s32 ssl2_pending(MenuState *state)
{
    return state->f50->f48;
}

extern PalMenuConnectionMethods ssl23_client_method_data;
extern PalMenuConnectionMethods ssl2_base_method_data;
extern void *func_L00_00508260(void);

static inline void initializeMethodStorage(PalMenuConnectionMethods *table, u8 *base)
{
    if (table->f54 == NULL) {
        table->f54 = base + 0x10;
    }
}

void ssl2_init_base_method(void)
{
    u8 *base = func_L00_00508260();
    initializeMethodStorage(&ssl2_base_method_data, base);
}

/* Sets the negotiating method's timeout from a base value plus 16 the first time it runs. */
void ssl23_init_method(void)
{
    u8 *base = func_L00_00508260();
    initializeMethodStorage(&ssl23_client_method_data, base);
}

s32 func_L00_004FBE08(PalMenuConnection *connection)
{
    return 0;
}

s64 ssl23_default_timeout(void)
{
    return 0x12C;
}

PalMenuConnectionMethods *ssl23_base_method(void)
{
    ssl23_init_method();
    return &ssl23_client_method_data;
}

s64 ssl2_default_timeout(void)
{
    return 0x12C;
}

extern PalMenuDispatchRecord ssl2_cipher_table[];

PalMenuDispatchRecord *ssl2_get_cipher(u32 index)
{
    if (index < 8) {
        return &ssl2_cipher_table[7 - index];
    }
    return NULL;
}

extern s32 sslv2_client_method_uninitialized[];
extern PalMenuConnectionMethods sslv2_client_method_data;
extern PalMenuConnectionMethods *ssl2_base_method(void);
extern s32 ssl2_connect(void *object);
extern void *ssl2_client_method_for_version(s32 type);

PalMenuConnectionMethods *sslv2_client_method(void)
{
    if (sslv2_client_method_uninitialized[0] != 0) {
        sslv2_client_method_uninitialized[0] = 0;
        sslv2_client_method_data = *ssl2_base_method();
        sslv2_client_method_data.f14 = ssl2_connect;
        sslv2_client_method_data.f4C = ssl2_client_method_for_version;
    }
    return &sslv2_client_method_data;
}

void *sslv23_get_client_method(s32 type)
{
    if (type == 2) {
        return sslv2_client_method();
    }
    if (type == 0x300) {
        return sslv3_client_method();
    }
    if (type == 0x301) {
        return tlsv1_client_method();
    }
    return NULL;
}

extern s32 ssl23_client_method_uninitialized;
extern PalMenuConnectionMethods ssl23_client_method_table;
extern s32 ssl23_connect(void *object);

PalMenuConnectionMethods *ssl23_get_client_method(void)
{
    if (ssl23_client_method_uninitialized != 0) {
        ssl23_client_method_uninitialized = 0;
        ssl23_client_method_table = *ssl23_base_method();
        ssl23_client_method_table.f14 = ssl23_connect;
        ssl23_client_method_table.f4C = sslv23_get_client_method;
    }
    return &ssl23_client_method_table;
}

extern s32 ssl2_read_pal(MenuState *state, void *buffer, s32 length);

/* Reads SSLv2 data with ssl2_read and then rewinds the record buffer, so the same bytes stay
   available. */
s32 ssl2_peek(MenuState *ssl, void *buffer, s32 len)
{
    s32 count = ssl2_read_pal(ssl, buffer, len);

    if (count > 0) {
        ssl->f50->f48 += count;
        ssl->f50->f54 -= count;
    }
    return count;
}
