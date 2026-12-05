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

extern s32 D_0021DE98;
s32 D_0021EC58 = 0;
s32 D_0021EC64 = 0;
u8 D_0021EC71 = 0;
extern s32 D_0021DFEC;
extern u32 D_0021DAF0;
extern s32 D_00269A40[];
extern u8 *D_003660F8[10];
extern Row D_001F8878[];
extern E_001F1480 D_001F1480[];

extern void func_L01_0058A3F8(void);
extern void func_L01_0058A420(void);
extern void func_L01_0058A070(void);
extern void func_L01_00589A48(void);
extern void func_005283E0(u8 *);
extern void func_00528508(u8 *);
extern void *func_00511CC0(s32);
extern void func_L01_00696078(void *);
extern Slot *func_L01_00588328(s32);
extern void func_L01_0066B9C8(void);
extern void func_L01_0066BAA0(void);
extern s32 func_L01_0058A800(void);
extern void func_L01_006547F8(void);
extern void func_0045E708(void);
extern s32 func_00469B80(s32, s32);
extern void func_L00_00637818();
extern s32 func_0045DFC8(s16, s16, s16, s32, f32, f32, f32, f32);
extern void func_0045CD90(s32, s32, void (*)());
extern void func_L01_0058ABA0();
extern void func_L00_00670E18(s32, s32, s32, s32, s32);

s32 func_L01_00588568(void)
{
    u8 *p;
    s32 i;
    s32 r;
    E12 *e;
    E_001F1480 *f;
    u32 v;
    s32 n;

    func_L01_0058A3F8();
    func_L01_0058A420();
    func_L01_0058A070();
    func_L01_00589A48();
    if (D_0021DE98 == 1 || D_0021DE98 == 0x15) {
        for (i = 0, p = D_003660F8[0]; i < 10; p = D_003660F8[++i]) {
            if (p != NULL) {
                func_005283E0(p);
                func_00528508(p);
                *(f32 *)(p + 0x2E20) = *(f32 *)(p + 0x2F24);
            }
        }
        func_L01_00696078(func_00511CC0(0));
    }
    if (func_L01_00588328(D_0021EC58)->x1B != 0) {
        func_L01_0066B9C8();
    }
    func_L01_0066BAA0();
    r = func_L01_0058A800();
    e = (E12 *)((u8 *)D_001F8878 + (D_0021EC58 * 12 + (D_0021DE98 - 1) % 20 * 0x304));
    n = 2;
    if (!((e->x8 >> n) & 1)) {
        D_0021EC71 = 1;
    }
    e->x8 |= 4;
    func_L01_006547F8();
    func_0045E708();
    func_00469B80(0, -1);
    func_L00_00637818(D_0021DE98, D_00269A40[0]);
    if (D_0021EC64 > 0 && D_0021EC64 % 6 == 0 && D_0021DFEC > 0) {
        if (!(D_001F1480[1583].unk8 & (1 << ((D_0021DE98 - 1) % 20)))) {
            func_0045DFC8(0x2F4D, 0x62F, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        } else if (!(D_001F1480[714].unk8 & (1 << ((D_0021DE98 - 1) % 20)))) {
            func_0045CD90(0x329E, 3, func_L01_0058ABA0);
            f = &D_001F1480[714];
            if (f->count <= 0xFFFE) {
                f->count++;
            }
            v = D_0021DAF0;
            if (f->unk4 < v) {
                f->unk4 = v;
            }
            f->unk8 = f->unk8 | (1 << ((D_0021DE98 - 1) % 20)) | 0x80000000;
        }
    }
    func_L00_00670E18(0, 0, 0, 0, 0);
    return r;
}
