#include "common.h"

extern s32 func_00540020(s32);
extern void func_005C1A90(s32, u32);
extern s32 func_L00_005C9F50(s32);
extern void func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern s32 D_002212B4;
extern s32 D_002212B8;
extern s32 D_003814C0[];
extern s32 D_00381550[];
extern u8 *D_0021DFF0;
extern s32 D_0021DE10;

typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[8];
} Type1;

extern Type1 D_375B50[][4];

/* Fills the state entries of the arg0 slot for each case of arg1 (entries are 0x60 bytes apart). */
void func_L41_0040E680(s32 arg0, s32 arg1) {
    s32 sp0;
    s32 fp;

    sp0 = func_L00_0069DC90();
    func_L00_0069DC48(arg0);
    fp = func_00540020(arg0);
    switch (arg1) {
    case 1:
        D_375B50[arg0][1].f0 = arg1;
        D_375B50[arg0][1].f4 = arg1;
        D_375B50[arg0][1].f8 = func_L00_005C9F50(D_003814C0[0]);
        D_375B50[arg0][1].fC = 0x759C;
        D_375B50[arg0][3].f0 = arg1;
        D_375B50[arg0][3].f4 = 2;
        D_375B50[arg0][3].f8 = func_L00_005C9F50(D_003814C0[1]);
        D_375B50[arg0][3].fC = 0x7599;
        break;
    case 2:
        D_375B50[arg0][1].f0 = 1;
        D_375B50[arg0][1].f4 = 1;
        D_375B50[arg0][1].f8 = func_L00_005C9F50(D_003814C0[2]);
        D_375B50[arg0][1].fC = 0x759A;
        D_375B50[arg0][2].f0 = 1;
        D_375B50[arg0][2].f4 = arg1;
        D_375B50[arg0][2].f8 = func_L00_005C9F50(D_003814C0[3]);
        D_375B50[arg0][2].fC = 0x759B;
        D_375B50[arg0][3].f0 = 1;
        D_375B50[arg0][3].f4 = 3;
        D_375B50[arg0][3].f8 = func_L00_005C9F50(D_003814C0[4]);
        if (D_0021DFF0[0x2A] == 1) {
            D_375B50[arg0][3].fC = 0x758D;
        } else {
            D_375B50[arg0][3].fC = 0x758C;
        }
        D_375B50[arg0][0].f0 = 1;
        D_375B50[arg0][0].f4 = 4;
        D_375B50[arg0][0].f8 = func_L00_005C9F50(D_003814C0[5]);
        D_375B50[arg0][0].fC = 0x758E;
        if (D_0021DFF0[0xD] == 0 || *(s8 *)(D_0021DFF0 + 0x23) != 0 || D_0021DE10 == 0x29 ||
            D_0021DE10 == 0x3D || D_0021DE10 == 0x30 || D_0021DE10 == 0x44) {
            D_375B50[arg0][1].f0 = 0;
            func_005C1A90(D_00381550[fp] + D_002212B4, 0x80505050);
        }
        if (D_0021DFF0[0x11] == 0) {
            D_375B50[arg0][2].f0 = 0;
            func_005C1A90(D_00381550[fp] + D_002212B8, 0x80505050);
        }
        break;
    case 3:
        D_375B50[arg0][1].f0 = 1;
        D_375B50[arg0][1].f4 = 1;
        D_375B50[arg0][1].f8 = func_L00_005C9F50(D_003814C0[6]);
        D_375B50[arg0][1].fC = 0x7591;
        D_375B50[arg0][2].f0 = 1;
        D_375B50[arg0][2].f4 = 2;
        D_375B50[arg0][2].f8 = func_L00_005C9F50(D_003814C0[7]);
        D_375B50[arg0][2].fC = 0x758B;
        D_375B50[arg0][3].f0 = 1;
        D_375B50[arg0][3].f4 = arg1;
        D_375B50[arg0][3].f8 = func_L00_005C9F50(D_003814C0[8]);
        D_375B50[arg0][3].fC = 0x7590;
        D_375B50[arg0][0].f0 = 1;
        D_375B50[arg0][0].f4 = 4;
        D_375B50[arg0][0].f8 = func_L00_005C9F50(D_003814C0[9]);
        ((s32 *)D_375B50[arg0])[3] = 0x758F;
        if (*(s8 *)(D_0021DFF0 + 0x20) != 0) {
            D_375B50[arg0][2].f0 = 0;
            func_005C1A90(D_00381550[fp] + D_002212B8, 0x80505050);
        }
        break;
    }
    func_L00_0069DC48(sp0);
}
