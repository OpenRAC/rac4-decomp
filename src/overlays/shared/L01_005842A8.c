#include "common.h"

typedef struct E12 {
    u8 pad0[8];
    u8 x8;
    u8 pad9[3];
} E12;

typedef struct Row {
    E12 e[64];
    u8 pad300[4];
} Row;

typedef struct E_001F1480 {
    u16 count;
    u16 pad2;
    u32 unk4;
    u32 unk8;
} E_001F1480;

typedef struct Slot {
    u8 pad0[0x1B];
    u8 x1B;
} Slot;

extern s32 D_0021DE10;
s32 D_0021EBD8 = 0;
s32 D_0021EBE4 = 0;
u8 D_0021EBF1 = 0;
extern s32 D_0021DF64;
extern u32 D_0021DA70;
extern s32 D_00269940[];
extern u8 *D_003660F8[10];
extern Row D_001F87F0[];
extern E_001F1480 D_001F1400[];

extern void func_L01_00586138(void);
extern void func_L01_00586160(void);
extern void func_L01_00585DB0(void);
extern void func_L01_00585788(void);
extern void func_005271E8(u8 *);
extern void func_00527310(u8 *);
extern void *func_00510BE8(s32);
extern void func_L01_00690CF8(void *);
extern Slot *func_L01_00584068(s32);
extern void func_L01_00666830(void);
extern void func_L01_00666908(void);
extern s32 func_L01_00586540(void);
extern void func_L01_0064F6C8(void);
extern void func_0045DEF0(void);
extern s32 func_004692C8(s32, s32);
extern void func_L00_006586F0();
extern s32 func_0045D7B0(s16, s16, s16, s32, f32, f32, f32, f32);
extern void func_0045C598(s32, s32, void (*)());
extern void func_L01_005868E0();
extern void func_L00_0066D810(s32, s32, s32, s32, s32);

s32 func_L01_005842A8(void)
{
    u8 *p;
    s32 i;
    s32 r;
    E12 *e;
    E_001F1480 *f;
    u32 v;
    s32 n;

    func_L01_00586138();
    func_L01_00586160();
    func_L01_00585DB0();
    func_L01_00585788();
    if (D_0021DE10 == 1 || D_0021DE10 == 0x15) {
        for (i = 0, p = D_003660F8[0]; i < 10; p = D_003660F8[++i]) {
            if (p != NULL) {
                func_005271E8(p);
                func_00527310(p);
                *(f32 *)(p + 0x2E20) = *(f32 *)(p + 0x2F24);
            }
        }
        func_L01_00690CF8(func_00510BE8(0));
    }
    if (func_L01_00584068(D_0021EBD8)->x1B != 0) {
        func_L01_00666830();
    }
    func_L01_00666908();
    r = func_L01_00586540();
    e = (E12 *)((u8 *)D_001F87F0 + (D_0021EBD8 * 12 + (D_0021DE10 - 1) % 20 * 0x304));
    n = 2;
    if (!((e->x8 >> n) & 1)) {
        D_0021EBF1 = 1;
    }
    e->x8 |= 4;
    func_L01_0064F6C8();
    func_0045DEF0();
    func_004692C8(0, -1);
    func_L00_006586F0(D_0021DE10, D_00269940[0]);
    if (D_0021EBE4 > 0 && D_0021EBE4 % 6 == 0 && D_0021DF64 > 0) {
        if (!(D_001F1400[1583].unk8 & (1 << ((D_0021DE10 - 1) % 20)))) {
            func_0045D7B0(0x2F4D, 0x62F, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        } else if (!(D_001F1400[714].unk8 & (1 << ((D_0021DE10 - 1) % 20)))) {
            func_0045C598(0x329E, 3, func_L01_005868E0);
            f = &D_001F1400[714];
            if (f->count <= 0xFFFE) {
                f->count++;
            }
            v = D_0021DA70;
            if (f->unk4 < v) {
                f->unk4 = v;
            }
            f->unk8 = f->unk8 | (1 << ((D_0021DE10 - 1) % 20)) | 0x80000000;
        }
    }
    func_L00_0066D810(0, 0, 0, 0, 0);
    return r;
}
