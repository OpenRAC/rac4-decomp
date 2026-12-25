#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct PalMenuRequestText {
    char text[0x40];
    char detail[0x20];
    s32 f60;
    s32 kind;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} PalMenuRequestText;

typedef struct Ctx {
    u8 x0;
    u8 pad1[7];
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    u8 pad18[4];
    u8 x1C;
    u8 pad1D[0x47];
    char *x64;
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    s32 x2C;
    char x30[0x40];
    char x70[0x20];
    s32 x90;
    s32 x94;
    s32 x98;
    s32 x9C;
    s32 xA0;
} Req;

extern u16 D_00221970[];
extern u8 D_0015D368[];

void *libc_memset(void *, s32, unsigned int);
char *libc_strcpy(void *, void *);
s32 func_00146D10(void);
void func_L00_005C2930(char *dst, char *src, s32 n);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_4_14(void *, void *, s32);
void func_0015B558(s32);
s32 net_get_last_result(void);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);

/* Sends a request to create a channel from the given settings and waits for the reply, returning
   0 and recording a menu error on failure. Stores the new world id, or -1, in out; reply status
   -0x3CE still supplies an id. */
s32 func_L00_0077C8F8(u8 *channels, PalMenuRequestText *settings, s32 *world_out) {
    Req r;
    Ctx *c;
    char *name;
    u8 *g;
    s32 ok;
    s32 v;
    s32 e;

    c = D_002234A4;
    name = c->x64;
    libc_memset(&r, 0, 0xA4);
    r.x0 = D_00221970[0];
    libc_strcpy(r.x15, name);
    r.x28 = func_00146D10();
    r.x2C = settings->f60;
    r.x90 = settings->kind;
    r.x94 = settings->f68;
    r.x98 = settings->f6C;
    r.x9C = settings->f70;
    r.xA0 = settings->f74;
    func_L00_005C2930(r.x30, settings->text, 0x40);
    func_L00_005C2930(r.x70, settings->detail, 0x20);
    channels[0xC0] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    func_0015B558(net_send_request_4_14(&r, D_0015D368, 0));
    g = (u8 *)&D_001721E0;
    ok = 1;
    while (channels[0xC0] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x4A;
            if (c->x14 == 0) {
                c->x14 = 0x4A;
            }
            ok = 0;
            break;
        }
        c->x1C = 1;
        func_0015A080();
        c->x1C = 0;
        if (func_L00_00779A28(c, 1) == 0) {
            ok = 0;
            break;
        }
    }
    c->x0 = 0;
    channels[0xC0] = 0;
    if (ok != 0) {
        v = *(s32 *)(channels + 0xDC);
        if (v == -0x3DD) {
            e = 0x4B;
        } else if (v == 3 || v == 0) {
            goto skip;
        } else {
            if (settings->kind == 6 && v == -0x3CE) {
                goto skip;
            }
            e = 0x4A;
        }
        c->x10 = e;
        if (c->x14 == 0) {
            c->x14 = e;
        }
        ok = 0;
    }
skip:
    if (world_out != 0) {
        if (ok != 0 || *(s32 *)(channels + 0xDC) == -0x3CE) {
            *world_out = *(s32 *)(channels + 0xE0);
        } else {
            *world_out = -1;
        }
    }
    return ok;
}

extern u32 libc_snprintf(s8 *, u32, s8 *, ...);
extern s8 D_L00_00221978[];
extern s8 D_L00_00221988[];
extern s8 D_L00_00221998[];
extern s8 D_L00_002219A0[];

/* Format the request text and set its type-specific fields. Kind 1 uses an ID of at least 40. */
PalMenuRequestText *func_L00_0077D958(PalMenuRequestText *obj, s32 kind, s32 id, s32 extra) {
    obj->f60 = 0xE0;
    obj->detail[0] = 0;

    if (kind == 1) {
        id = (s32)((u32)id - 40U);
        obj->kind = kind;

        if (id < 32) {
            obj->f68 = (s32)(1UL << id);
            obj->f6C = 0;
            obj->f70 = 0;
        } else if (id < 64) {
            obj->f68 = 0;
            obj->f6C = (s32)(1UL << (id - 32));
            obj->f70 = 0;
        }

        libc_snprintf((s8 *)obj->text, 0x40, D_L00_00221978, (u32)id, (u32)extra);
    } else if (kind == 2) {
        obj->kind = kind;
        obj->f68 = id;
        obj->f6C = extra;
        obj->f70 = 0;
        libc_snprintf((s8 *)obj->text, 0x40, D_L00_00221988, (u32)id, (u32)extra);
    } else if (kind == 4) {
        obj->kind = kind;
        obj->f68 = id;
        obj->f6C = 0;
        obj->f70 = 0;
        libc_snprintf((s8 *)obj->text, 0x40, D_L00_00221998, (u32)id);
    } else if (kind == 6) {
        obj->kind = kind;
        obj->f68 = 0;
        obj->f6C = 0;
        obj->f70 = 0;
        libc_snprintf((s8 *)obj->text, 0x40, D_L00_002219A0, (u32)id);
    }

    obj->f74 = 0x20;
    return obj;
}
