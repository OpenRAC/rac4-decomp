#include "common.h"
/* PAL donor: src/pal/core/0015A780.c at 34af0c02. */

extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0011A518(void *, s32, s32);
extern s32 func_01E9E898(void *arg0);
extern s32 func_01E9E8C8(s32 arg0);
extern s32 func_01E9E798(void);
extern void func_0015A050(void);
extern void func_0015B2A0(void);

extern s32 D_0021DE10;
/* Keep the retail gp-relative access. No src/ file defines this flag; func_0015B2A0 sets it. */
u8 D_0021DF98 __attribute__((weak)) = 0;

struct S {
    s32 f0;
    u8 p0[4];
    s32 f8;
    u8 p1[0x1675];
    u8 f1681;
};
extern struct S D_00172160;

typedef struct {
    s32 f0;
    s32 f4;
    void (*f8)(void);
    s32 fC;
} Request;

/* Unless D_0021DE10 is <= 0, in 0x29..0x50, 0x1A0A or 0x25EC, clears D_00172160.f8 and returns 0; else sends a request with callback func_0015B2A0 and polls until it sets the flag: returns 1 with f0 = 8 on an error code or after 15000 time units. */
s32 func_0015A750(void) {
    Request req;
    s32 v;
    s32 start;
    s32 r;

    v = D_0021DE10;
    if (v > 0 && (u32)(v - 0x29) >= 0x28 && v != 0x1A0A && v != 0x25EC) {
        D_00172160.f8 = 0;
        return 0;
    }
    start = func_0012FEB0(func_0012E370(), 0x24000);
    func_0011A518(&req, 0, 0x10);
    func_01E9E898(&req);
    req.f8 = func_0015B2A0;
    req.f0 = D_00172160.f8;
    req.f4 = 1;
    D_0021DF98 = 0;
    func_01E9E8C8((s32)&req);
    while (D_0021DF98 == 0) {
        func_0015A050();
        r = func_01E9E798();
        if (r != 12 && r != 0) {
            D_00172160.f0 = 8;
            D_00172160.f8 = 0;
            return 1;
        }
        if ((s32)func_0012FEB0(func_0012E370(), 0x24000) - start > 15000) {
            D_00172160.f0 = 8;
            D_00172160.f8 = 0;
            return 1;
        }
    }
    D_00172160.f1681 = 0;
    D_00172160.f8 = 0;
    return 0;
}
