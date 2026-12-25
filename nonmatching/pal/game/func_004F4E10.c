/* cflags: -mvu0-use-vf0-vf2 */
/* PAL near miss. SIZE ours 1548 / disc 1556.
 * Check: python3 tools/check_func.py --version pal func_004F4E10 nonmatching/pal/game/func_004F4E10.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct { void (*f0)(s32, s32); } Start;
typedef struct { void (*f0)(void); } Callback;
typedef struct { s32 f0; } Word;

typedef struct { s32 f0; s32 f4; s32 pad8[6]; s32 f20; s32 f24; s32 pad28[6]; s32 f40; s32 pad44[5]; s32 f58; s32 pad5C[5]; s32 f70; } LevelMode;
typedef struct { u8 pad0[0x12]; s16 f12; u8 pad14[0x20]; s16 f34; } Save;
typedef struct { u32 pad0 : 2; u32 f2 : 1; } Options;
typedef struct { u8 pad0[0xAC]; s32 fAC; s32 fB0; s32 fB4; s32 fB8; } Memory;
typedef struct { u8 pad0[0x10]; u32 f10; } Flags;
typedef struct { u8 pad0[0x90]; s32 f90[0x84]; } Handles;
typedef struct { s16 f0; s16 f2; u8 pad4[8]; s16 fC; s16 fE; u8 pad10[4]; s32 f14; } Current;
typedef struct { s16 from; s16 to; s32 type; s32 a; s32 b; } Rule;
typedef struct { s32 id; void (*f4)(s32, s32); void (*f8)(void); void (*fC)(void); void (*f10)(void); s32 f14; } Type;
typedef struct { u8 pad0[0x228]; f32 f228; f32 f22C; u8 pad230[8]; f32 f238; f32 f23C; u8 pad240[0x10]; s32 f250; s32 f254; s32 f258; } View;

extern LevelMode D_001DFCE0;
extern Save D_00171BC0;
extern s32 D_00171C88[];
static __inline__ long bit_of(unsigned long x, int n) { return (x >> n) & 1; }

extern u8 D_00171C24[];
extern Memory D_0023AC00;
extern Flags D_00239840;
extern Handles D_001D2280;
extern Current D_001DFCC0;
extern Rule D_003DB8F0[];
extern Type D_003DB860[];
extern View D_L01_0023FF40;
extern vu0_q D_00220A30;
extern vu0_q D_00229F50;
extern s32 D_L00_0023FD80[];
extern u8 D_L01_00243900[];
extern char D_003DB820[];
extern u8 D_002069D7[];
extern s32 D_0021EE54;
extern s32 D_0021EE44;
extern s32 D_0021DE3C;
extern s32 D_0021DE98;
extern s32 D_002213E0;
extern s8 D_00220A54;
extern s32 D_0021DDE8;
extern s32 D_0021DDE4;
extern s32 D_0021DAA0;
extern s32 D_L00_002223EC;
extern u8 D_0022132C;
extern u8 D_0022132D;
extern u8 D_0022132E;
extern f32 D_00221330;
extern f32 D_00221334;
extern f32 D_00221338;
extern f32 D_0022133C;

extern void func_00453E20(void *, s32, s32);
extern void func_0047FEB0(s32, s32, s32, s32, s32);
extern void func_0047F8D8(void);
extern s32 func_004F3588(void);
extern s32 func_0054C040(s32);
extern s32 *func_0054BEE8(s32);
extern const char *func_0045E850(s32);
extern char *func_0011AFC8(char *, const char *, s32);
extern void func_004F6440(void);
extern void func_0045FF18(void);
extern void func_004621D0(s32, s32);
extern void func_004628C0(u8);
extern s32 func_004F3510(s32);
extern void func_004629A0(s32);
extern s32 func_004F3498(s32);
extern void func_00462A80(s32);
extern void func_0046F9B0(void);
extern void func_00126E20(s32);
extern void func_00159608(s32, s32, s32, s32, s32);
extern void func_00159138(void);
extern void func_00157FA8(void);
extern void func_004E3300(void);
extern void func_00161D00(void);
extern void func_0015ADC8(void);
extern void func_00489E20(void);
extern void func_001585A8(s32);
extern void func_00158578(void);
extern void func_00459BF0(s32, s32, s32);
extern void func_00159AE0(s32, void *);
extern void func_004F6200(void);
extern void func_004F4900(void);

s32 D_00220A20 = 0;
s32 D_00220A08 = 0;
s32 D_00220A0C = 0;
s32 D_002209E8 = 0;
s32 D_002209EC = 0;
Start D_002209D4 = {0};
Callback D_002209D8 = {0};
Callback D_002209DC = {0};
Callback D_002209E0 = {0};
Word D_002209E4 = {0};

static __inline__ void set_backward(vu0_q *out, const vu0_q *in) {
    *out = (vu0_q)0;
    *out = vu0_set_z(*in, vu0_const_x(0xBF800000));
}

// Starts a level change: picks the transition type for the level pair and installs its callbacks.
s32 func_004F4E10(void) {
    s32 i;
    s32 old;
    s32 from;
    s32 to;
    s32 index;
    s32 size;
    s32 t;
    s32 id;
    Rule *rule;
    Type *type;

    func_00453E20(D_L00_0023FD80, -1, 0x80);
    if (D_0021EE54 == 1) {
        func_0047FEB0(6, 2, 0, 0, 0);
        func_0047F8D8();
    } else {
        D_0021DE3C = 6;
        D_00220A54 = 0;
        if (D_002213E0 == 1 || D_002213E0 == 0x15) {
            if (!bit_of(D_00171C88[0], 2)) {
                { s32 *e = func_0054BEE8(func_0054C040(func_004F3588())); func_0011AFC8(D_003DB820, func_0045E850(e[1]), 0x40); }
                D_0021EE44 = 6;
                D_00220A20 = 2;
                func_004F6440();
                D_00220A54 = 1;
                D_0021EE44 = -2;
                D_00220A20 = 0;
            }
        }
        if ((u32)(D_002213E0 - 1) < 0x27) {
            old = D_0021DE98;
            D_0021DE98 = D_002213E0;
            func_0045FF18();
            D_0021DE98 = old;
            D_001DFCE0.f4 = D_0023AC00.fB0;
            if (D_001DFCE0.f0 != D_00171BC0.f12) {
                func_004621D0(D_00171BC0.f12, 0);
            }
            if (D_002213E0 >= 0x14) {
                D_001DFCE0.f24 = D_0023AC00.fB4;
                if (D_001DFCE0.f20 != 5) {
                    func_004621D0(D_00171BC0.f34, 1);
                }
            } else {
                D_001DFCE0.f20 = -1;
                D_0023AC00.fAC = D_0023AC00.fB0;
                D_001DFCE0.f24 = 0;
            }
            if (D_001DFCE0.f40 != D_00171C24[0]) {
                func_004628C0(D_00171C24[0]);
            }
            t = func_004F3510(D_002213E0);
            D_0021DDE8 = t;
            if (D_001DFCE0.f58 != t) {
                func_004629A0(t);
            }
            t = func_004F3498(D_002213E0);
            D_0021DDE4 = t;
            if (D_001DFCE0.f70 != t) {
                func_00462A80(t);
            }
        } else {
            D_001DFCE0.f0 = -1;
            D_001DFCE0.f20 = -1;
            D_001DFCE0.f4 = 0;
            D_001DFCE0.f24 = 0;
        }
    }
    D_00239840.f10 |= 0x80000000;
    if (D_0021EE54 == 0) {
        func_0046F9B0();
    }
    func_00126E20(0);
    func_00159608(2, 0, 0, 0, 0);
    func_00159138();
    func_00157FA8();
    func_004E3300();
    if (D_0021EE54 == 1) {
        func_00161D00();
        func_0015ADC8();
    }
    func_00489E20();
    D_002069D7[0] = 1;
    {
        Handles *h = &D_001D2280;
        s32 *p = h->f90;
        for (i = 0; i < 0x84; i++, p++) {
            if (*p != 0) {
                func_001585A8(*p);
                func_00158578();
                D_L00_002223EC = 0;
                *p = 0;
            }
        }
    }
    from = D_0021DE98;
    to = D_002213E0;
    D_001DFCC0.fE = -1;
    D_001DFCC0.f2 = -1;
    D_001DFCC0.f14 = -1;
    D_001DFCC0.fC = 0;
    D_001DFCC0.f0 = 0;
    rule = D_003DB8F0;
    D_00220A20 = 0;
    D_00220A08 = from;
    D_00220A0C = to;
    rule = D_003DB8F0;
    i = 0;
    do {
        if (rule->from == -1 && rule->to == to) break;
        if (rule->from == from) {
            if (rule->to == -1) break;
            if (rule->to == to) break;
        }
        i++;
        rule++;
    } while (i < 0x66);
    index = 0;
    D_002209EC = 0;
    D_002209E8 = 0;
    if (i < 0x66) {
        D_002209EC = rule->b;
        D_002209E8 = rule->a;
        index = rule->type;
    }
    type = &D_003DB860[index];
    D_002209D4.f0 = 0;
    D_002209D8.f0 = 0;
    D_002209DC.f0 = 0;
    D_002209E0.f0 = func_004F4900;
    D_002209E4.f0 = 0;
    if (type->f4) D_002209D4.f0 = type->f4;
    if (type->f8) D_002209D8.f0 = type->f8;
    if (type->fC) D_002209DC.f0 = type->fC;
    if (type->f10) D_002209E0.f0 = type->f10;
    if (type->f14) D_002209E4.f0 = type->f14;
    D_L01_0023FF40.f258 = 0x10;
    D_L01_0023FF40.f250 = 0;
    D_L01_0023FF40.f254 = 0;
    D_L01_0023FF40.f228 = 0.0f;
    D_L01_0023FF40.f22C = 524288.0f;
    D_L01_0023FF40.f238 = 255.0f;
    D_L01_0023FF40.f23C = 128.0f;
    id = type->id;
    D_001DFCC0.fE = id;
    D_0022132C = D_L01_0023FF40.f250;
    D_0022132D = D_L01_0023FF40.f254;
    D_0022132E = D_L01_0023FF40.f258;
    D_00221330 = D_L01_0023FF40.f228;
    D_00221334 = 524288.0f;
    D_00221338 = 255.0f;
    D_0022133C = 128.0f;
    func_00459BF0(0, 0, 0);
    set_backward(&D_00229F50, &D_00220A30);
    size = 0;
    if (D_002213E0 == 0 || (D_0021EE54 == 1 && D_002213E0 != -1)) {
        size = 0x200000;
    }
    D_0023AC00.fAC = D_0023AC00.fB8 = (D_0023AC00.fAC - size) & ~0x3F;
    D_00239840.f10 |= 0x80000000;
    D_0021DE98 = D_002213E0;
    D_0021DAA0 = 0;
    func_00159AE0(D_002213E0, D_L01_00243900);
    if (D_0021EE54 == 1) {
        func_00161D00();
        func_0015ADC8();
    }
    func_004F6200();
    if (D_002209D4.f0 != 0) {
        D_002209D4.f0(D_002209E8, D_002209EC);
    }
    return 1;
}
