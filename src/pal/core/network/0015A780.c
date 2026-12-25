#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void libc_memset(void *, s32, s32);
extern s32 func_01E9E898(void *arg0);
extern s32 dme_disconnect(s32 arg0);
extern s32 dme_update(void);
extern void func_0015A050(void);
extern void func_0015B2A0(void);

extern s32 D_0021E298;
/* Keep the retail gp-relative access. No src/ file defines this flag; func_0015B2A0 sets it. */
u8 D_0021E020__pal __attribute__((weak)) = 0;

struct S {
    s32 f0;
    u8 p0[4];
    s32 f8;
    u8 p1[0x1675];
    u8 f1681;
};
extern struct S D_001721E0;

typedef struct {
    s32 f0;
    s32 f4;
    void (*f8)(void);
    s32 fC;
} Request;

/* Unless D_0021E298 is <= 0, in 0x29..0x50, 0x1A0A or 0x25EC, clears D_001721E0.f8 and returns 0; else sends a request with callback func_0015B2A0 and polls until it sets the flag: returns 1 with f0 = 8 on an error code or after 15000 time units. */
s32 func_0015A780(void) {
    Request req;
    s32 v;
    s32 start;
    s32 r;

    v = D_0021E298;
    if (v > 0 && (u32)(v - 0x29) >= 0x28 && v != 0x1A0A && v != 0x25EC) {
        D_001721E0.f8 = 0;
        return 0;
    }
    start = func_0012FEB0(timer_get_ticks(), 0x24000);
    libc_memset(&req, 0, 0x10);
    func_01E9E898(&req);
    req.f8 = func_0015B2A0;
    req.f0 = D_001721E0.f8;
    req.f4 = 1;
    D_0021E020__pal = 0;
    dme_disconnect((s32)&req);
    while (D_0021E020__pal == 0) {
        func_0015A050();
        r = dme_update();
        if (r != 12 && r != 0) {
            D_001721E0.f0 = 8;
            D_001721E0.f8 = 0;
            return 1;
        }
        if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - start > 15000) {
            D_001721E0.f0 = 8;
            D_001721E0.f8 = 0;
            return 1;
        }
    }
    D_001721E0.f1681 = 0;
    D_001721E0.f8 = 0;
    return 0;
}
