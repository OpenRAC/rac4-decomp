/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004B3B18 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct {
    u8 pad0[0x410];
    long unk410;           /* 0x410 */
    s32 unk418;            /* 0x418 */
    s32 unk41C;            /* 0x41C */
    s32 unk420;            /* 0x420 */
    u8 pad424[0x106BC - 0x424];
    s32 sema[8];           /* 0x106BC */
    u8 pad106DC[0x106F0 - 0x106DC];
    s32 unk106F0;          /* 0x106F0 */
} S_004B3B18;

extern s32 D_004885AC;
extern S_004B3B18 D_004885B0;
extern s32 func_L00_00508C58(void);
extern s32 func_L00_005116E0(void);
extern s32 func_L00_005116F0(void);
extern void func_L00_00511700(void);
extern void func_L00_00511728(void);
extern void func_L00_005662C8(s32);
extern void func_L00_004F3880(s32);
extern s32 func_L00_0050CA78(void);
extern void func_L00_004F34F8(void);
extern s32 func_00126BE0(s32);
extern void func_00126BC0(s32);
extern void func_001269F0(s32);
extern void func_001269B0(s32);
extern s32 func_00126BB0(s32);

s32 func_L00_004EF918(void) {
    u8 *b;
    u32 i;
    s32 r;

    func_L00_00508C58();
    if (D_004885AC != 0 && D_004885B0.unk106F0 <= 0) {
        func_00126BE0(D_004885B0.sema[6]);
        func_00126BC0(D_004885B0.sema[6]);
        if (func_L00_005116E0() == 0) {
            return -3;
        }
        D_004885B0.unk106F0 = 1;
        if (func_L00_005116E0() > 0) {
            func_L00_00511700();
        } else if (func_L00_005116F0() > 0) {
            func_L00_00511728();
        }
        func_00126BE0(D_004885B0.sema[4]);
        if (D_004885B0.unk410 != 0) {
            func_001269F0(D_004885B0.unk41C);
            func_L00_005662C8(D_004885B0.unk41C);
            func_001269B0(D_004885B0.unk41C);
            if (D_004885B0.sema[7] > 0) {
                func_00126BB0(D_004885B0.sema[7]);
            }
        }
        func_001269F0(D_004885B0.unk418);
        func_001269B0(D_004885B0.unk418);
        if ((r = func_00126BB0(D_004885B0.sema[0])) != D_004885B0.sema[0]) return r;
        if ((r = func_00126BB0(D_004885B0.sema[1])) != D_004885B0.sema[1]) return r;
        if ((r = func_00126BB0(D_004885B0.sema[2])) != D_004885B0.sema[2]) return r;
        if ((r = func_00126BB0(D_004885B0.sema[3])) != D_004885B0.sema[3]) return r;
        if ((r = func_00126BB0(D_004885B0.sema[4])) != D_004885B0.sema[4]) return r;
        if ((r = func_00126BB0(D_004885B0.sema[5])) != D_004885B0.sema[5]) return r;
        if ((r = func_00126BB0(D_004885B0.sema[6])) != D_004885B0.sema[6]) return r;
        if (D_004885B0.unk420 != 0) {
            func_L00_004F3880(D_004885B0.unk420);
        }
        b = (u8 *)&D_004885B0;
        for (i = 0; i <= 0x1073F; i++) {
            b[i] = (u32)((f32)func_L00_0050CA78() / 2147483647.0f * 256.0f);
        }
        func_L00_004F34F8();
        D_004885AC = 0;
    }
    return 0;
}
