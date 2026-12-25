/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/client_request.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef s32 (*Alloc)(s32);
typedef void (*Release)(s32);
extern s32 func_0011EF60(s32);
extern void func_0011EFB0(s32);
extern void func_00129D90(s32);
extern s32 func_0012A538(void *, s32, s32);
extern void *libc_memset(void *, s32, u32);
extern s32 func_00126BA0(void *);
extern void func_00127568(void *, void *);

extern u32 D_0016F950;
extern s32 headset_max_transfer[];
extern s32 D_0016F958[];
extern s32 *D_0016F960;
extern Alloc D_0016F968;
extern Release D_0016F96C;
extern char *D_0016F970;
extern Request D_001B93C0[];
extern s32 D_001B9538;
extern u8 D_001B9540__pal[];
extern char D_001A3BF0[];
extern char D_001A3C20[];
extern char D_001A3C68[];
extern char D_001A3C88[];
extern char D_001A3CA8[];
extern char D_001A3CC0[];
extern char D_001A3CE8[];
extern char D_001A3D30[];
extern char D_001A3D48[];
extern char D_001A3D78[];
extern char D_001A3DA0[];

/* Binds the headset RPC service, checks the module version, sets up the transfer buffer and
   semaphore and registers the shared status word. Uses alloc and release, or the default heap;
   fatal errors spin. Returns 0. */
s32 mp_headset_init(Alloc alloc_fn, Release release_fn)
{
    s32 delay;
    s32 *slot;
    s32 version;
    struct { s32 status, initial, maximum, wait, attribute, option; } sem;
    u32 bytes;

    func_00129D90(0);
    D_0016F960 = (s32 *)((u32)D_001B9540__pal | 0x20000000);
    *D_0016F960 = 0;
    D_001B9538 = 0;
    while (1) {
        delay = 0x10000;
        if (func_0012A538(D_1B9300, 0x50494C42, 0) < 0) {
            libc_printf(D_001A3C68);
            libc_printf(D_001A3C88);
            while (1) {}
        }
        if (D_1B9300[9])
            break;
        while (delay--) {}
    }
    D_001B93C0->pad04[1] = 0;
    if (sce_sif_call_rpc(D_1B9300, 16, 0, D_001B93C0, 32, D_001B93C0, 48, 0, 0)) {
        libc_printf(D_001A3CA8);
        libc_printf(D_001A3C88);
        while (1) {}
    }
    if (D_001B93C0->pad04[1] != 0x01090600) {
        if ((D_001B93C0->pad04[1] & 0xFFFF0000) != 0x01090000) {
            libc_printf(D_001A3CC0);
            version = D_001B93C0->pad04[1];
            libc_printf(D_001A3BF0, 1, 9, 6);
            libc_printf(D_001A3C20, version >> 24, (version >> 16) & 255, (version >> 8) & 255);
            libc_printf(D_001A3C88);
            while (1) {}
        }
        libc_printf(D_001A3CE8);
        version = D_001B93C0->pad04[1];
        libc_printf(D_001A3BF0, 1, 9, 6);
        libc_printf(D_001A3C20, version >> 24, (version >> 16) & 255, (version >> 8) & 255);
        libc_printf(D_001A3D30);
    }
    if (!alloc_fn)
        alloc_fn = func_0011EF60;
    if (!release_fn)
        release_fn = func_0011EFB0;
    D_0016F968 = alloc_fn;
    D_0016F96C = release_fn;
    if (D_0016F958[0] && D_0016F950 != D_001B93C0->size) {
        release_fn(D_0016F958[0]);
        D_0016F958[0] = 0;
    }
    if (!D_0016F958[0]) {
        if ((u32)D_001B93C0->size <= 0x170) {
            D_0016F95C = D_001B93C0;
            D_0016F950 = 0x170;
            headset_max_transfer[0] = 0x140;
        } else {
            bytes = (D_001B93C0->size + 63) & ~63;
            bytes += 64;
            slot = D_0016F958;
            *slot = alloc_fn(bytes);
            if (!*slot) {
                libc_printf(D_001A3D48, bytes);
                libc_printf(D_001A3C88);
                while (1) {}
            }
            D_0016F95C = (Request *)((D_0016F958[0] + 63) & ~63);
            D_0016F950 = D_001B93C0->size;
            headset_max_transfer[0] = D_001B93C0->size - 48;
        }
    }
    if (D_0016F964[0] == -1) {
        void *info = &sem;
        libc_memset(info, 0, sizeof(sem));
        sem.maximum = 1;
        sem.initial = 1;
        sem.option = 0;
        D_0016F964[0] = func_00126BA0(info);
        if (D_0016F964[0] == -1) {
            libc_printf(D_001A3D78);
            libc_printf(D_001A3C88);
            while (1) {}
        }
    }
    func_00127568(D_001B9540__pal, D_001B9540__pal + 63);
    D_001B93C0->size = (s32)D_001B9540__pal;
    sce_sif_call_rpc(D_1B9300, 23, 0, D_001B93C0, 48, D_001B93C0, 0, 0, 0);
    libc_printf(D_001A3DA0, D_0016F970, headset_max_transfer[0]);
    return 0;
}
