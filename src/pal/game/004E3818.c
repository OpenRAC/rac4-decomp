#include "common.h"

typedef struct S_001DFAF0 {
    u8 *base;
    s32 size;
    u8 pad08[0x28];
    u8 *cur;
    s32 used;
    u8 *end;
} S_001DFAF0;

typedef struct E_00323680 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} E_00323680;

extern u8 D_001E1680[];
extern s32 D_0021EE54;
extern u8 *D_0021DE04;
extern u8 *D_0021DE08;
extern S_001DFAF0 D_001DFAF0;
extern E_00323680 D_00323680[];
extern void func_00453E20(void *, s32, s32);

void func_004E3818(void) {
    s32 i;
    E_00323680 *p;

    func_00453E20(D_001E1680, 0, 0xD000);
    D_0021DE04 = D_001E1680;
    D_0021DE08 = D_001E1680 + 0xC800;
    if (D_0021EE54 == 1) {
        return;
    }
    D_001DFAF0.base = D_001E1680;
    D_001DFAF0.size = 0xC800;
    D_001DFAF0.cur = D_001E1680;
    D_001DFAF0.used = 0;
    D_001DFAF0.end = D_001E1680 + 0xC800;
    p = D_00323680;
    for (i = 63; i >= 0; i--) {
        p->a = 0;
        p->b = 0;
        p++;
    }
}
