/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct Sub Sub;
typedef struct {
    char _p0[0x34];
    void (*f34)(Sub *, s32);
} SubVt;
struct Sub { char _p0[8]; SubVt *vt; };

typedef struct Listener Listener;
typedef struct {
    char _p0[8];
    void (*f8)(Listener *, s32);
} ListenerVt;
struct Listener { ListenerVt *vt; };

typedef struct {
    char *f0;
    char *f4;
    s32 f8;
    char *fC;
    void *f10;
    s32 f14;
    char *f18;
} Config;

typedef struct {
    void *vt;
    char _p4[4];
    char f8[0x10];
    s32 f18;
    s32 f1C;
    Sub *f20;
    s32 f24;
    s32 f28;
    char _p2C[0x10C];
    s32 f138;
    char f13C[0x404];
    char f540[0x10];
    char f550[0x104];
    s32 f654;
    char f658[0x8040];
    s32 f8698;
    char _p869C[8];
    char f86A4[0x418];
    Listener *f8ABC;
    s32 f8AC0;
} Obj;

extern char D_0019B8F0[];
extern void assert_fail(char *, s32);
extern u32 libc_strlen(char *);
extern char *web_copy_string(char *dst, char *src, u32 size);
extern void libc_strcpy(char *, char *);
extern s32 func_01EEDFE0(char *);
extern void func_01EF2588(void *, void *, s32);
extern void func_01EF24D4(void *, s32);
extern s32 func_01EEBC54(s32);
extern void func_01EF0C54(void *);
extern void func_01EF0BA8(void *);

/* Checks the config, copies its names into obj, stops a pending sub-call and notifies the listener. */
s32 func_01EEA104__pal(Obj *obj, Config *cfg, Listener *l, s32 arg3)
{
    if (cfg->fC == 0 || libc_strlen(cfg->fC) > 0x100) {
        assert_fail(D_0019B8F0, 0xB8);
    }
    if (cfg->f4 == 0) {
        assert_fail(D_0019B8F0, 0xB9);
    }
    if (obj->f138 == 0) {
        assert_fail(D_0019B8F0, 0xBB);
    }
    if (libc_strlen(cfg->f0) >= 0xF) {
        assert_fail(D_0019B8F0, 0xBC);
    }
    web_copy_string(obj->f86A4, cfg->f18, 5);
    if (obj->f20 == 0) {
        return 0;
    }
    if (obj->f138 == 0) {
        assert_fail(D_0019B8F0, 0xC7);
    }
    if (libc_strlen(cfg->f0) >= 0xF) {
        assert_fail(D_0019B8F0, 0xC8);
    }
    if (l == 0) {
        assert_fail(D_0019B8F0, 0xC9);
    }
    obj->f8ABC = l;
    obj->f8AC0 = arg3;
    obj->f28 = 0;
    obj->f8698 = 0;
    if (obj->f1C != 0) {
        obj->f1C = 0;
        if (obj->f18 != 0) {
            obj->f20->vt->f34(obj->f20, 0);
            obj->f18 = 0;
        }
    }
    obj->f24 = cfg->f8;
    libc_strcpy(obj->f8, cfg->f0);
    web_copy_string(obj->f550, cfg->fC, func_01EEDFE0(cfg->fC));
    if (cfg->f10 != 0) {
        func_01EF2588(obj->f13C, cfg->f10, 0);
        func_01EF24D4(cfg->f10, 0);
    }
    obj->f654 = cfg->f14;
    web_copy_string(obj->f658, cfg->f4, func_01EEDFE0(cfg->f4));
    func_01EEBC54((s32)obj);
    func_01EF0C54(obj->f540);
    func_01EF0BA8(obj->f540);
    obj->f8ABC->vt->f8(obj->f8ABC, obj->f8AC0);
    return 1;
}
