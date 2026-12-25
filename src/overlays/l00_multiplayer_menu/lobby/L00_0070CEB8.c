#include "common.h"
#include "pal/global_002234A4.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/net.h"
extern void *mp_session;

typedef struct Ctx {
    u8 pad0[0x44];
    s32 x44;
    u8 pad48[0x1C];
    char *x64;
} Ctx;

typedef struct Slot {
    u8 used;
    u8 pending;
    u8 pad2[0x2];
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
} Slot;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    u8 pad28[0x8];
} Req;

extern Slot D_003F3F78[16];
extern u8 D_0022323C;
extern u16 D_00220AD8[];
extern u8 D_0015D7F0[];
extern s32 func_L00_007705C0(s32, s32);
extern s32 func_L00_00770428(s32, s32, s32, s32, s32, s32 *);
extern char *libc_strcpy(char *, char *);
extern s32 net_send_request_1_52(void *, void *, s32);
extern void func_0015A050(void);

// slot sync
s32 func_L00_0070CEB8(void) {
    Req r;
    s32 id;
    s32 ok;
    s32 i;
    s32 j;
    s32 k;

    ok = 1;
    id = ((Ctx *)mp_session)->x44;
    for (j = 1; j < 16 && ok != 0; j++) {
        if (D_003F3F78[j].pending != 0) {
            ok = func_L00_007705C0(id, D_003F3F78[j].x4);
            if (ok != 0) {
                D_003F3F78[j].pending = 0;
            }
        }
    }
    i = 1;
    if (ok != 0) {
        for (; i < 16 && ok != 0; i++) {
            if (D_003F3F78[i].used != 0) {
                D_003F3F78[i].pending = func_L00_00770428(id, i, D_003F3F78[i].xC, D_003F3F78[i].x10, D_003F3F78[i].x8, &D_003F3F78[i].x4);
                ok = D_003F3F78[i].pending;
            }
        }
    }
    D_0022323C = 0;
    r.x0 = D_00220AD8[0];
    libc_strcpy(r.x15, ((Ctx *)mp_session)->x64);
    net_send_request_1_52(&r, D_0015D7F0, 0);
    for (k = 0; D_0022323C == 0 && k < 200; k++) {
        func_0015A050();
    }
    return ok;
}
