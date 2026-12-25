#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct {
    s32 flags;
    s16 pending[2];
    u8 pad8[0xC];
    struct {
        s32 state;
        u8 rest[0xC];
    } slots[3];
} Type1;

typedef struct {
    u8 pad0[0x64C];
    s32 f64C;
    u8 pad650[0x40];
    s32 f690;
    s32 f694;
} Type2;

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    s32 f10;
    u8 pad14[0x4C];
    s32 f60;
    s32 f64;
    s32 f68;
    void *f6C;
    s32 f70;
    u8 pad74[0xC];
} Type3;

extern Type1 D_0020B9C0;
extern u8 D_0020BA10[];
extern Type2 D_001C2040;
extern void fill_words(void *, s32, s32);
extern s32 func_00163958(void);
extern void func_00126E20(s32);
extern s32 snd_send_sync_command_68(u32, s32, s32, void *);
extern void func_00127568(void *, void *);

/* Resets the streaming state at D_0020B9C0 and asks the sound driver to set it up with a
   0xC000-byte buffer. Returns 1 on success and marks the state ready, else 0. */
s32 func_00439810(void)
{
    Type3 request;
    s32 i;
    Type1 *state = &D_0020B9C0;

    fill_words(&D_0020B9C0, 0, 0x44);
    D_0020B9C0.pending[0] = -1;
    D_0020B9C0.pending[1] = -1;
    /* Put the slot index in bits 8-11 of its control word. */
    for (i = 0; i < 3; i++) {
        s32 *word = (s32 *)((u8 *)state + i * sizeof(state->slots[0]) + 0x14);
        *word = (*word & ~0xF00) | ((i & 0xF) << 8);
    }

    request.f64 = func_00163958();
    request.f60 = D_001C2040.f694 << 11;
    request.f10 = D_001C2040.f690 + D_001C2040.f64C;
    request.f68 = 0xC000;
    request.f70 = 3;
    request.f0 = 0;
    request.f6C = D_0020BA10;
    func_00126E20(0);
    if (snd_send_sync_command_68(0xBFE87362, 10, sizeof(request), &request) != 1)
        return 0;

    func_00127568(D_0020BA10, D_0020BA10 + 0x247);
    D_0020B9C0.flags |= 1;
    return 1;
}
