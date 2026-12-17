/* cflags: -fno-thread-jumps */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
extern void *D_002233A4;
extern Type4 D_00172160;

typedef struct Ctx {
    u8 x0;
    u8 pad1[7];
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    u8 pad18[4];
    u8 x1C;
} Ctx;

typedef struct Bytes64 {
    u8 b[0x40];
} Bytes64;

typedef struct Req {
    u8 pad0[0x38];
    Bytes64 x38;
    u8 pad78[0x10C - 0x78];
    s32 x10C;
    void (*x110)(u32);
    s32 x114;
    s32 x118;
    u8 pad11C[4];
} Req;

char *func_0011A9EC(void *, void *);
void *func_0011A518(void *, s32, s32);
s32 func_0012E370(void);
long func_0012FEB0(s32, long);
void func_01ED7B80(void *, s32, void *, s32, s32);
void func_01EE325C(void *);
s32 func_01ED5E08(void *, void *, s32);
void func_0015B548(s32);
s32 func_0015B558(void);
void func_0015A050(void);
s32 func_L00_00774650(u8 *c, s32 a);
/* This PAL caller passes the state to the empty completion hook. */
void func_L00_00779DC0(u8 *);
void func_L00_00779DD0(u32);

/* Submit the named request and retry up to four times while pending. */
s32 func_L00_00779888(u8 *st, char *name, s32 id)
{
    Req r;
    Bytes64 buf;
    s32 out[4];
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 tries;

    if (name != 0) {
        func_0011A9EC(st + 0x98, name);
    }
    if (id != -1) {
        *(s32 *)(st + 0x118) = id;
    }
    c = (Ctx *)D_002233A4;
    func_01ED7B80(&r, 0, st + 0x98, *(s32 *)(st + 0x118), 1);
    r.x10C = 0xFF;
    r.x110 = func_L00_00779DD0;
    r.x114 = 0;
    r.x118 = 0;
    if (st[0x11C] != 0) {
        func_01EE325C(&buf);
    } else {
        func_0011A518(&buf, 0, 0x40);
    }
    r.x38 = buf;
    ok = 1;
    tries = 1;
    if (st[0x11E] == 0) {
        do {
            g = (u8 *)&D_00172160;
            c->x1C = 1;
            func_0015A050();
            c->x1C = 0;
            st[0x11D] = 1;
            func_0015B548(func_01ED5E08(&r, out, 0));
            c->x0 = 1;
            c->x8 = func_0012FEB0(func_0012E370(), 0x24000);
            while (st[0x11D] != 0) {
                if (func_0015B558() != 0 || *(s32 *)(g + 0x2C4) != 0) {
                    c->x10 = 0x58;
                    if (c->x14 == 0) {
                        c->x14 = 0x58;
                    }
                    ok = 0;
                    break;
                }
                c->x1C = 1;
                func_0015A050();
                c->x1C = 0;
                if (st[0x11D] == 0) {
                    goto out;
                }
                if (func_L00_00774650((u8 *)c, 1) == 0) {
                    ok = 0;
                    goto out;
                }
            }
        out:
            c->x0 = 0;
            st[0x11D] = 0;
        } while (tries++ < 4 && st[0x11E] == 0 && ok != 0);
    }
    if (st[0x11E] != 0) {
        c->x10 = 0;
        c->x14 = 0;
        func_L00_00779DC0(st);
        ok = 1;
    } else {
        c->x10 = 0x58;
        if (c->x14 == 0) {
            c->x14 = 0x58;
        }
        ok = 0;
    }
    return ok;
}
