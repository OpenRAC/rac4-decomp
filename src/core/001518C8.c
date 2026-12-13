/* cflags: @ee296 -O2 -G0 */
#include "common.h"
/* inlined pal/client_request.h with US global names */
extern s32 func_0011D5D8(const char *fmt, ...);
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_0012A718(void *client, s32 command, u32 mode, const void *send, s32 sendSize,
                       void *receive, s32 receiveSize, void (*complete)(void *), void *argument);
typedef struct {
    s32 result;
    s32 pad04[2];
    s32 value;
    u8 first;
    u8 second;
    u8 option;
    u8 pad13[0xD];
    s32 size;
    s32 pad24[3];
} Request;
extern Request *D_0016F8DC;
extern s32 D_0016F8E4[];
extern s32 D_1B9300[];

typedef s32 (*Alloc)(s32);
typedef void (*Release)(s32);
extern s32 func_0011EF60(s32);
extern void func_0011EFB0(s32);
extern void func_00129D90(s32);
extern s32 func_0012A538(void *, s32, s32);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_00126BA0(void *);
extern void func_00127568(void *, void *);

extern u32 D_0016F8D0;
extern s32 D_0016F8D4[];
extern s32 D_0016F8D8[];
extern s32 *D_0016F8E0;
extern Alloc D_0016F8E8;
extern Release D_0016F8EC;
extern char *D_0016F8F0;
extern Request D_001B9340[];
extern s32 D_001B94B8;
extern u8 D_001B94C0[];
extern char D_001A3B70[];
extern char D_001A3BA0[];
extern char D_001A3BE8[];
extern char D_001A3C08[];
extern char D_001A3C28[];
extern char D_001A3C40[];
extern char D_001A3C68[];
extern char D_001A3CB0[];
extern char D_001A3CC8[];
extern char D_001A3CF8[];
extern char D_001A3D20[];

s32 func_001518C8(Alloc alloc, Release release)
{
    s32 delay;
    s32 *slot;
    s32 version;
    struct { s32 status, initial, maximum, wait, attribute, option; } sem;
    u32 bytes;

    func_00129D90(0);
    D_0016F8E0 = (s32 *)((u32)D_001B94C0 | 0x20000000);
    *D_0016F8E0 = 0;
    D_001B94B8 = 0;
    while (1) {
        delay = 0x10000;
        if (func_0012A538(D_1B9300, 0x50494C42, 0) < 0) {
            func_0011D5D8(D_001A3BE8);
            func_0011D5D8(D_001A3C08);
            while (1) {}
        }
        if (D_1B9300[9])
            break;
        while (delay--) {}
    }
    D_001B9340->pad04[1] = 0;
    if (func_0012A718(D_1B9300, 16, 0, D_001B9340, 32, D_001B9340, 48, 0, 0)) {
        func_0011D5D8(D_001A3C28);
        func_0011D5D8(D_001A3C08);
        while (1) {}
    }
    if (D_001B9340->pad04[1] != 0x01090600) {
        if ((D_001B9340->pad04[1] & 0xFFFF0000) != 0x01090000) {
            func_0011D5D8(D_001A3C40);
            version = D_001B9340->pad04[1];
            func_0011D5D8(D_001A3B70, 1, 9, 6);
            func_0011D5D8(D_001A3BA0, version >> 24, (version >> 16) & 255, (version >> 8) & 255);
            func_0011D5D8(D_001A3C08);
            while (1) {}
        }
        func_0011D5D8(D_001A3C68);
        version = D_001B9340->pad04[1];
        func_0011D5D8(D_001A3B70, 1, 9, 6);
        func_0011D5D8(D_001A3BA0, version >> 24, (version >> 16) & 255, (version >> 8) & 255);
        func_0011D5D8(D_001A3CB0);
    }
    if (!alloc)
        alloc = func_0011EF60;
    if (!release)
        release = func_0011EFB0;
    D_0016F8E8 = alloc;
    D_0016F8EC = release;
    if (D_0016F8D8[0] && D_0016F8D0 != D_001B9340->size) {
        release(D_0016F8D8[0]);
        D_0016F8D8[0] = 0;
    }
    if (!D_0016F8D8[0]) {
        if ((u32)D_001B9340->size <= 0x170) {
            D_0016F8DC = D_001B9340;
            D_0016F8D0 = 0x170;
            D_0016F8D4[0] = 0x140;
        } else {
            bytes = (D_001B9340->size + 63) & ~63;
            bytes += 64;
            slot = D_0016F8D8;
            *slot = alloc(bytes);
            if (!*slot) {
                func_0011D5D8(D_001A3CC8, bytes);
                func_0011D5D8(D_001A3C08);
                while (1) {}
            }
            D_0016F8DC = (Request *)((D_0016F8D8[0] + 63) & ~63);
            D_0016F8D0 = D_001B9340->size;
            D_0016F8D4[0] = D_001B9340->size - 48;
        }
    }
    if (D_0016F8E4[0] == -1) {
        void *info = &sem;
        func_0011A518(info, 0, sizeof(sem));
        sem.maximum = 1;
        sem.initial = 1;
        sem.option = 0;
        D_0016F8E4[0] = func_00126BA0(info);
        if (D_0016F8E4[0] == -1) {
            func_0011D5D8(D_001A3CF8);
            func_0011D5D8(D_001A3C08);
            while (1) {}
        }
    }
    func_00127568(D_001B94C0, D_001B94C0 + 63);
    D_001B9340->size = (s32)D_001B94C0;
    func_0012A718(D_1B9300, 23, 0, D_001B9340, 48, D_001B9340, 0, 0, 0);
    func_0011D5D8(D_001A3D20, D_0016F8F0, D_0016F8D4[0]);
    return 0;
}
