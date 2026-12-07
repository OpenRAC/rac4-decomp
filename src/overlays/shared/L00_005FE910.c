#include "common.h"

extern u8 *D_00222454;
extern u8 *D_00222474;
extern s32 D_0026A7E0[];
extern char D_1170D0[];
extern void func_L00_005E0158(void *);
extern void func_L00_005E0808(void *);
extern void func_L00_005E4118(void *);
extern void func_L00_00678CD0(void *);

/* Walk records, link qualifying ones, then dispatch callbacks */
void func_L00_005FE910(void) {
    u8 *p;
    u8 *prev;
    u8 *q;
    u8 b20;
    u16 u34;
    u64 u50;
    void (*fn)(void *);

    func_L00_00678CD0(D_1170D0);
    D_00222474 = 0;
    D_0026A7E0[0] = 0;
    p = D_00222454;
    b20 = p[0x20];
    prev = 0;
    if (b20 != 0xFF) {
        for (;;) {
            if ((b20 & 0x80) == 0 && (*(u16 *)(p + 0x34) & 0x2) == 0) {
                if (prev != 0) {
                    *(u8 **)(prev + 0x28) = p;
                } else {
                    D_00222474 = p;
                }
                prev = p;
            }
            p += 0x100;
            b20 = p[0x20];
            if (b20 == 0xFF) {
                break;
            }
        }
    }
    if (prev != 0) {
        *(u8 **)(prev + 0x28) = 0;
    }
    q = D_00222474;
    if (q != 0) {
        for (;;) {
            u34 = *(u16 *)(q + 0x34);
            if ((u34 & 0x40) == 0) {
                func_L00_005E0158(q);
                u50 = *(u64 *)(q + 0x50);
                if ((u50 & 0x0000A00000000000LL) == 0x0000200000000000LL) {
                    if (q[0x31] != 0 || (q[0x55] & 0x40) == 0) {
                        func_L00_005E0808(q);
                    }
                }
            }
            q = *(u8 **)(q + 0x28);
            if (q == 0) {
                break;
            }
        }
        q = D_00222474;
        if (q != 0) {
            for (;;) {
                if ((s8)q[0x20] >= 0) {
                    fn = *(void (**)(void *))(q + 0xA8);
                    if (fn != 0 && (*(u16 *)(q + 0x34) & 0x2) == 0) {
                        fn(q);
                    }
                    if ((*(u16 *)(q + 0x34) & 0x4) == 0) {
                        func_L00_005E4118(q);
                    }
                }
                q = *(u8 **)(q + 0x28);
                if (q == 0) {
                    break;
                }
            }
        }
    }
}
