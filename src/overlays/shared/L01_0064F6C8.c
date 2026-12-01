#include "common.h"

extern void func_L00_005BCAE0(void *, s32, s32);
extern s32 func_L00_005DC7F8(s32, s32);
extern s32 func_L00_005DC880(s32, s32);
extern void *func_L00_005DEBD0(s32, s32, s32);
extern s32 func_L00_00693348(void *, s32, s32, s32);
extern s32 D_0021DE10;
extern s32 D_0021EBD8;
extern u8 D_20B480[];

typedef struct Type1 {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 f28[0x4C];
} Type1;

extern Type1 D_359440;

// Sets up the record at D_359440: a callback pass, then timing fields from the frame count.
void func_L01_0064F6C8(void) {
    Type1 *rec;
    void (**cb)(void *, void *);

    func_L00_005BCAE0(&D_359440, 0, 0x74);
    cb = func_L00_005DEBD0(0x2682, 0, 0x28);
    if (cb != 0 && *cb != 0) {
        (*cb)(D_20B480, D_20B480 + 0x2A0);
    }
    rec = &D_359440;
    rec->f20 = (D_0021DE10 % 20 == 0xF) ? 0xA : 0xF;
    rec->f18 = func_L00_005DC7F8(D_0021DE10, D_0021EBD8);
    rec->f14 = func_L00_005DC880(D_0021DE10, D_0021EBD8);
    rec->f24 = func_L00_00693348(rec->f28, -1, -1, 0);
}
