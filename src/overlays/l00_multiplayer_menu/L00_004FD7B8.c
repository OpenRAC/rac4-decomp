/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C19B8 (L39); names from relocations vs retail. */
#include "common.h"


extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

struct S_004C1318;



extern void func_L00_00501F00(struct S_004C1318 *, s32);

extern s32 func_L00_00519490(void *, void *);

typedef struct P_004C1318 {
    u8 pad0[0x6C];
    s32 len;
    u8 data[1];
} P_004C1318;

typedef struct B_004C1318 {
    s32 pad0;
    u8 *buf;
} B_004C1318;

typedef struct S_004C1318 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    B_004C1318 *b;
    s32 pos;
    u8 pad44[0x50 - 0x44];
    P_004C1318 *p;
} S_004C1318;



extern void func_L00_00501F00(S_004C1318 *, s32);

extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

typedef struct B_004C1478 {
    s32 pad0;
    u8 *buf;
} B_004C1478;

struct S_004C1478;

typedef void (*CB_004C1478)(struct S_004C1478 *, s32, s32);

typedef struct D_004C1478 {
    u8 pad0[0x7C];
    CB_004C1478 cb;
} D_004C1478;

typedef struct S_004C1478 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    B_004C1478 *b;
    s32 pos;
    u8 pad44[0x5C - 0x44];
    s32 x5C;
    u8 pad60[0xB0 - 0x60];
    s32 p;
    u8 padB4[0xC0 - 0xB4];
    CB_004C1478 cb;
    u8 padC4[0xDC - 0xC4];
    D_004C1478 *d;
    u8 padE0[0x100 - 0xE0];
    unsigned long flags;
} S_004C1478;

typedef struct X_004C19B8 { s32 f0; s32 f4; s32 f8; } X_004C19B8;
typedef struct K_004C19B8 { char pad[0x64]; u8 *read_key; u8 *write_key; char pad2[0x38]; s32 key_len; u8 key[1]; } K_004C19B8;
typedef struct E_004C19B8 { char pad[8]; u8 master[0xA4]; s32 cipher; } E_004C19B8;
typedef struct S_004C19B8 {
    char pad0[0x50]; u8 *s2;
    char pad1[0x14]; X_004C19B8 read; X_004C19B8 write;
    void *f80;
    char pad3[0x2C]; E_004C19B8 *session;
} S_004C19B8;
extern s32 func_L00_005061D0(s32, void **, void **);
extern s32 func_L00_0051A740(void);
extern s32 func_L00_0051A6E0(void *p);
extern s32 func_L00_0051A350(void);
extern s32 func_L00_0051A258(s32);
extern void func_L00_0051A7B8(void);
extern s32 func_L00_0051A6F8(void *);
extern void func_L00_004FDD40(S_004C19B8 *);
extern s32 func_L00_0051A3D0(void *, void *, u8 *, u8 *);
extern s32 func_L00_0051A450(void *, void *, u8 *, u8 *);
s32 func_L00_004FD7B8(S_004C19B8 *s, s32 client) {
    s32 ctx[2];
    void *c;
    void *md;
    s32 i;
    s32 num;
    s32 rs;
    s32 ws;

    if (!func_L00_005061D0(s->session->cipher, &c, &md)) {
        func_L00_00501F00((S_004C1318 *)s, 1);
        func_L00_004F84C8(0x14, 0x7C, 0xCE, 0, 0);
        return 0;
    }
    ctx[0] = (s32)&s->read;
    ctx[1] = (s32)&s->write;
    for (i = 0; i < 2; i++) {
        if (((X_004C19B8 *)ctx[i])->f4 == 0) {
            if ((((X_004C19B8 *)ctx[i])->f4 = func_L00_0051A740()) == 0) goto err;
        }
        if (!((s32 (*)(s32, void *))func_L00_00519490)(((X_004C19B8 *)ctx[i])->f4, md)) goto err;
        ((X_004C19B8 *)ctx[i])->f0 = func_L00_0051A6E0(md);
        if (((X_004C19B8 *)ctx[i])->f8 == 0) {
            if ((((X_004C19B8 *)ctx[i])->f8 = func_L00_0051A350()) == 0) goto err;
        }
        if (!func_L00_0051A258(((X_004C19B8 *)ctx[i])->f8)) goto err;
    }
    rs = s->write.f8;
    ws = s->read.f8;
    s->f80 = func_L00_0051A7B8;
    num = func_L00_0051A6F8(c);
    ((K_004C19B8 *)s->s2)->key_len = num * 2;
    func_L00_004FDD40(s);
    {
        u8 *k = ((K_004C19B8 *)s->s2)->key;
        if (!func_L00_0051A3D0((void *)rs, c, client ? k + num : k, s->session->master)) goto err;
    }
    {
        u8 *k = ((K_004C19B8 *)s->s2)->key;
        if (!func_L00_0051A450((void *)ws, c, client ? k : k + num, s->session->master)) goto err;
    }
    {
        u8 *k = ((K_004C19B8 *)s->s2)->key;
        ((K_004C19B8 *)s->s2)->read_key = client ? k : k + num;
    }
    {
        u8 *k = ((K_004C19B8 *)s->s2)->key;
        ((K_004C19B8 *)s->s2)->write_key = client ? k + num : k;
    }
    return 1;
err:
    func_L00_004F84C8(0x14, 0x7C, 0x21, 0, 0);
    return 0;
}
