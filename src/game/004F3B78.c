/* cflags: -O2 -G8 -Wuninitialized */
/* PAL donor: src/pal/game/004F4BE0.c at 361872b7d6544fdf22c29ffb2dbf0175e834c990. */
#include "common.h"
/* Unknown record spans preserve the observed field offsets. */
typedef struct {
    unsigned char f00[0x18];
    short f18;
    unsigned char f1a[0x1aa];
    int f1c4;
    int f1c8;
    int f1cc;
    int f1d0[5];
    int f1e4;
} Type1;
typedef struct {
    unsigned char f00[7];
    unsigned char f07;
} Type2;
typedef struct {
    int f00[0x24];
    int f90[132];
} Type3;
typedef struct {
    int f00[4];
    unsigned int f10;
} Type4;
extern Type1 D_00171948[];
extern Type2 D_00206948[];
extern Type3 D_001D2200[];
extern Type4 D_00239740[];
extern unsigned char D_0023A880[];
extern int D_0021EDD4, D_0021DDB4, D_0022130C, D_002212E0, D_0021DE10;
void func_00453608(void *, int, int);
void func_0047F568(int, int, int, int, int);
void func_0047EFA8(void);
void func_0046F0D0(void);
void func_00126E20(int);
void func_001595F8(int, int, int, int, int);
void func_00159128(void);
int func_00157F98(void);
void func_004E23A0(void);
void func_00489368(void);
void func_00158598(int);
void func_00158568(void);
void func_00466310(void);
void func_00464B60(void);
void func_00465DF8(int);
int func_00489C28(int);
void func_00161CF0(void);
void func_0015ADA8(void);
void func_004494E8(int, int);
void func_004635C8(void);
void func_001634A8(int);
void func_004E80F8(void);
/* Drains pending resources and waits for active operations before teardown. */
void func_004F3B78(void) {
    int i;
    func_00453608(D_0023A880, -1, 128);
    if (D_0021EDD4 == 1) {
        func_0047F568(6, 2, 0, 0, 0);
        func_0047EFA8();
    } else
        D_0021DDB4 = 6;
    D_00239740[0].f10 |= 0x80000000;
    if (D_0021EDD4 == 0)
        func_0046F0D0();
    func_00126E20(0);
    func_001595F8(2, 0, 0, 0, 0);
    func_00159128();
    func_00157F98();
    func_004E23A0();
    func_00489368();
    D_00206948[0].f07 = 1;
    for (i = 0; i < 132; i++) {
        if (D_001D2200[0].f90[i]) {
            func_00158598(D_001D2200[0].f90[i]);
            func_00158568();
            D_0022130C = 0;
            D_001D2200[0].f90[i] = 0;
        }
    }
    while (D_00171948[0].f1c4 >= 3 || D_00171948[0].f1cc >= 0) {
        func_00466310();
        func_00464B60();
    }
    if (D_00171948[0].f1e4)
        D_00171948[0].f1e4 = 0;
    if (D_00171948[0].f18 >= 0)
        D_00171948[0].f18 = -1;
    func_00465DF8(0);
    D_00206948[0].f07 = 0;
    func_00489C28(1);
    while (func_00157F98()) {
        if (D_0021EDD4 == 1) {
            func_00161CF0();
            func_0015ADA8();
        }
    }
    D_00206948[0].f07 = 1;
    func_004494E8(6, 0);
    D_0021DE10 = D_002212E0;
    func_004635C8();
    func_001634A8(1);
    D_00206948[0].f07 = 0;
    func_004E80F8();
}
