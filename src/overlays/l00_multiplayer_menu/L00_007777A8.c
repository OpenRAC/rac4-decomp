#include "common.h"

extern char *func_0011A9EC(void *, char *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern s32 func_01ED6DB0(void *, void (*)(void), s32);
extern void func_0015D3A8(void);
extern void func_L00_005C1758(void *, void *, s32);
extern s32 func_L00_00774650(u8 *arg0, s32 arg1);
extern s32 func_L00_0077A178(char *);
extern s32 func_L00_00779E38(char *, void *, s32);
extern u16 D_00221880[];
extern s32 D_002233A4;
typedef struct { u8 pad0[0x128]; s32 channel; u8 pad12C[0x2C4 - 0x12C]; s32 dead; } NetState;
extern NetState D_00172160;

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    char f15[0x13];
    s32 f28;
    char f2C[0x20];
    u8 pad4C[4];
} Request;

typedef struct {
    s32 channel;
    u8 pending;
    u8 pad5[0x1B];
    s32 status;
    u8 info[4];
} Channel;

/* Asks to join a channel with an optional password and reconnects through the returned address. Returns 1 on success, else 0 with the channel id invalidated. */
s32 func_L00_007777A8(Channel *channel, s32 id, void *password, s32 extra) {
    Request request;
    u8 *ctx;
    char *name;
    s32 ok;

    ctx = (u8 *)D_002233A4;
    name = *(char **)(ctx + 0x64);
    request.f0 = D_00221880[0];
    func_0011A9EC(request.f15, name);
    request.f28 = id;
    if (password) {
        func_L00_005C1758(request.f2C, password, 0x20);
    } else {
        request.f2C[0] = 0;
    }
    channel->pending = 1;
    ctx[0] = 1;
    *(s32 *)(ctx + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED6DB0(&request, func_0015D3A8, 0));
    ok = 1;
    while (channel->pending != 0) {
        if (func_0015B558() != 0 || D_00172160.dead != 0) {
            *(s32 *)(ctx + 0x10) = 0x4C;
            if (*(s32 *)(ctx + 0x14) == 0) {
                *(s32 *)(ctx + 0x14) = 0x4C;
            }
            ok = 0;
            break;
        }
        ctx[0x1C] = 1;
        func_0015A050();
        ctx[0x1C] = 0;
        if (func_L00_00774650(ctx, 1) == 0) {
            ok = 0;
            break;
        }
    }
    ctx[0] = 0;
    channel->pending = 0;
    if (ok != 0) {
        if (channel->status == -0x3DD || channel->status == -0x3D9) {
            *(s32 *)(ctx + 0x10) = 0x4D;
            if (*(s32 *)(ctx + 0x14) == 0) {
                *(s32 *)(ctx + 0x14) = 0x4D;
            }
            ok = 0;
        } else if (channel->status != 0) {
            *(s32 *)(ctx + 0x10) = 0x4C;
            if (*(s32 *)(ctx + 0x14) == 0) {
                *(s32 *)(ctx + 0x14) = 0x4C;
            }
            ok = 0;
        }
    }
    if (ok != 0 && (ok = func_L00_0077A178(name)) != 0
        && (ok = func_L00_00779E38(name, channel->info, extra)) != 0) {
        channel->channel = id;
    } else {
        channel->channel = -1;
    }
    D_00172160.channel = channel->channel;
    return ok;
}
