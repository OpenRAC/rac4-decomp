#include "common.h"

extern s32 D_23F670[];
extern void func_0052F6D0(void);
extern void func_L01_0052E520(void);
extern void func_L01_0052E7E0(void);
extern void func_L01_0052EA28(void);
extern void func_L01_0052EF80(void);
extern void func_L01_0052F128(void);
extern void func_L01_0052F220(void);
extern void func_L01_0052F6D8(void);
extern void func_L01_0052FBE8(void);
extern void func_L01_0052FE20(void);
extern void func_L01_0052FF98(void);
extern void func_L01_00530040(void);
extern void func_L01_00530208(void);
extern void func_L01_00531478(void);
extern void func_L01_00531AD8(void);

/* Dispatch on the state in D_23F670 to its handler. */
void func_L01_0052CE98(void) {
    switch (D_23F670[0]) {
    case 4:
        func_L01_0052E520();
        break;
    case 8:
        func_L01_0052E7E0();
        break;
    case 13:
        func_L01_0052EA28();
        break;
    case 1000:
        func_L01_0052F128();
        break;
    case 5000:
        func_L01_0052EF80();
        break;
    case 3:
        func_L01_0052F220();
        break;
    case 14:
        func_0052F6D0();
        break;
    case 10:
        func_L01_0052F6D8();
        break;
    case 120:
        func_L01_0052FBE8();
        break;
    case 2:
        func_L01_0052FE20();
        break;
    case 17:
        func_L01_0052FF98();
        break;
    case 11:
        func_L01_00530040();
        break;
    case 22:
    case 23:
    case 24:
    case 25:
        func_L01_00530208();
        func_L01_00531478();
        break;
    case 20:
    case 21:
    case 26:
    case 27:
        func_L01_00531AD8();
        break;
    }
}
