/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004B3E10 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct {
    u8 pad0[0x418];
    s32 sock;             /* 0x418 */
    u8 pad41c[0x106C8 - 0x41C];
    s32 h106C8;           /* 0x106C8 */
    s32 pad106CC;
    s32 h106D0;           /* 0x106D0 */
    u8 pad106D4[0x106F4 - 0x106D4];
    s32 f106F4;           /* 0x106F4 */
    u8 pad106F8[0x10728 - 0x106F8];
    s32 (*cb)(void);      /* 0x10728 */
} S_004B3E10;
extern s32 D_004885AC;
extern S_004B3E10 D_004885B0;
extern s32 func_L00_005116E0(void);
extern s32 func_L00_005116F0(void);
extern s32 func_00126AA0(s32, s32 *);
extern s32 func_00126BE0(s32 a0);
extern void func_00126BC0(s32 a0);
extern s32 func_00126BF0(s32);

s32 func_L00_004EFC10(void) {
    s32 buf[12];
    s32 r;

    if (D_004885AC == 0) {
        return -8;
    }
    if (func_L00_005116E0() > 0 || func_L00_005116F0() > 0) {
        r = func_00126AA0(D_004885B0.sock, buf);
        if (r < 0) {
            return r;
        }
        if (buf[0] != 2) {
            return -6;
        }
        func_00126BE0(D_004885B0.h106C8);
        D_004885B0.f106F4 = 1;
        func_00126BC0(D_004885B0.h106C8);
        return 0;
    }
    func_00126BE0(D_004885B0.h106C8);
    D_004885B0.f106F4 = 1;
    func_00126BC0(D_004885B0.h106C8);
    if (func_00126BF0(D_004885B0.h106D0) >= 0 && D_004885B0.cb() < 0) {
        return -6;
    }
    return 0;
}
