/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_state.h"
#include "pal/menu_dispatch.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void *libc_memset(void *, s32, u32);

void func_L00_004FE038(MenuState *state);

// Allocates and resets the state block.
s32 func_L00_004FDF60(MenuState *state)
{
    MenuStateBlock *block = func_L00_004FB1D8(sizeof(*block));
    if (block != NULL) {
        libc_memset(block, 0, sizeof(*block));
        block->f30 = NULL;
        block->f34 = NULL;
        state->f50 = block;
        func_L00_004FE038(state);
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
void func_L00_004FE038(MenuState *state)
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
s64 func_L00_004FE0B8(void *object, s32 command, u64 value, s32 selector)
{
    return 0;
}

s64 func_L00_004FE0C0(void *object, s32 command, u64 value, s32 selector)
{
    return 0;
}

s32 func_L00_004FDF50(MenuState *state)
{
    return state->f50->f48;
}

extern PalMenuConnectionMethods D_00498EC0;
extern PalMenuConnectionMethods D_00499068;
extern void *func_L00_00508260(void);

static inline void initializeMethodStorage(PalMenuConnectionMethods *table, u8 *base)
{
    if (table->f54 == NULL) {
        table->f54 = base + 0x10;
    }
}

void func_L00_004FDEA8(void)
{
    u8 *base = func_L00_00508260();
    initializeMethodStorage(&D_00499068, base);
}

/* Sets the negotiating method's timeout from a base value plus 16 the first time it runs. */
void func_L00_004FBDD0(void)
{
    u8 *base = func_L00_00508260();
    initializeMethodStorage(&D_00498EC0, base);
}

s32 func_L00_004FBE08(PalMenuConnection *connection)
{
    return 0;
}

s64 func_L00_004FBE10(void)
{
    return 0x12C;
}

PalMenuConnectionMethods *func_L00_004FBE18(void)
{
    func_L00_004FBDD0();
    return &D_00498EC0;
}

s64 func_L00_004FDEE0(void)
{
    return 0x12C;
}

extern PalMenuDispatchRecord D_00498F28[];

PalMenuDispatchRecord *func_L00_004FDF18__pal(u32 index)
{
    if (index < 8) {
        return &D_00498F28[7 - index];
    }
    return NULL;
}

extern s32 D_00498F1C[];
extern PalMenuConnectionMethods D_00466AD0;
extern PalMenuConnectionMethods *func_L00_004FDEE8(void);
extern s32 func_L00_004FC3E8(void *object);
extern void *ssl2_client_method_for_version(s32 type);

PalMenuConnectionMethods *func_L00_004FC290(void)
{
    if (D_00498F1C[0] != 0) {
        D_00498F1C[0] = 0;
        D_00466AD0 = *func_L00_004FDEE8();
        D_00466AD0.f14 = func_L00_004FC3E8;
        D_00466AD0.f4C = ssl2_client_method_for_version;
    }
    return &D_00466AD0;
}

void *func_L00_004FB258(s32 type)
{
    if (type == 2) {
        return func_L00_004FC290();
    }
    if (type == 0x300) {
        return func_L00_00502550();
    }
    if (type == 0x301) {
        return func_L00_005088B8();
    }
    return NULL;
}

extern s32 D_00498EB0;
extern PalMenuConnectionMethods D_00466A70;
extern s32 func_L00_004FB410(void *object);

PalMenuConnectionMethods *func_L00_004FB2B8(void)
{
    if (D_00498EB0 != 0) {
        D_00498EB0 = 0;
        D_00466A70 = *func_L00_004FBE18();
        D_00466A70.f14 = func_L00_004FB410;
        D_00466A70.f4C = func_L00_004FB258;
    }
    return &D_00466A70;
}

extern s32 func_L00_005015B0(MenuState *state, void *buffer, s32 length);

/* Reads SSLv2 data with ssl2_read and then rewinds the record buffer, so the same bytes stay
   available. */
s32 ssl2_peek(MenuState *ssl, void *buffer, s32 len)
{
    s32 count = func_L00_005015B0(ssl, buffer, len);

    if (count > 0) {
        ssl->f50->f48 += count;
        ssl->f50->f54 -= count;
    }
    return count;
}
