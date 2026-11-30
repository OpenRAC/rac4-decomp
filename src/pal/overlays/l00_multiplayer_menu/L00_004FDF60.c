/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_connection.h"
#include "pal/menu_dispatch.h"

typedef struct {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x28];
    char *f30;
    void *f34;
    u8 pad38[0x10];
    s32 f48;
    u8 pad4C[8];
    s32 f54;
    u8 pad58[0xD8];
} MenuStateBlock;

typedef struct {
    s32 f0;
    u8 pad04[0x44];
    char *f48;
    s32 f4C;
    MenuStateBlock *f50;
} MenuState;

extern void *func_0011A518(void *, s32, u32);

void func_L00_004FE038(MenuState *state);

// Allocates and resets the state block.
s32 func_L00_004FDF60(MenuState *state)
{
    MenuStateBlock *block = func_L00_004FB1D8(sizeof(*block));
    if (block != NULL) {
        func_0011A518(block, 0, sizeof(*block));
        block->f30 = NULL;
        block->f34 = NULL;
        state->f50 = block;
        func_L00_004FE038(state);
        return 1;
    }
    return 0;
}

// Releases both buffers and the state block.
void func_L00_004FDFC8(MenuState *state)
{
    MenuStateBlock *block = state->f50;
    if (block->f30 != NULL) {
        func_L00_004FB228(block->f30);
    }
    if (block->f34 != NULL) {
        func_L00_004FB228(block->f34);
    }
    func_0011A518(block, 0, sizeof(*block));
    func_L00_004FB228(block);
    state->f50 = NULL;
}

// Resets the state block while retaining its allocated buffers.
void func_L00_004FE038(MenuState *state)
{
    MenuStateBlock *block = state->f50;
    char *buffer = block->f30;
    void *auxiliaryBuffer = block->f34;
    func_0011A518(block, 0, sizeof(*block));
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
extern void *func_L00_004FC260(s32 type);

PalMenuConnectionMethods *func_L00_004FC290(void)
{
    if (D_00498F1C[0] != 0) {
        D_00498F1C[0] = 0;
        D_00466AD0 = *func_L00_004FDEE8();
        D_00466AD0.f14 = func_L00_004FC3E8;
        D_00466AD0.f4C = func_L00_004FC260;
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

s32 func_L00_00501560(MenuState *state, void *buffer, s32 length)
{
    s32 count = func_L00_005015B0(state, buffer, length);

    if (count > 0) {
        state->f50->f48 += count;
        state->f50->f54 -= count;
    }
    return count;
}
