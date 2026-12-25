/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct { s32 f0; s32 f4; s32 pad8[6]; s32 f20; s32 f24; s32 pad28[6]; s32 f40; s32 pad44[5]; s32 f58; s32 pad5C[5]; s32 f70; } LevelMode;
typedef struct { u8 pad0[0x12]; s16 f12; u8 pad14[0x20]; s16 f34; } Save;
typedef struct { u32 pad0 : 2; u32 f2 : 1; } Options;
typedef struct { u8 pad0[0xAC]; s32 fAC; s32 fB0; s32 fB4; s32 fB8; } Memory;
typedef struct { u8 pad0[0x10]; u32 f10; } Flags;
typedef struct { u8 pad0[0x90]; s32 f90[0x84]; } Handles;
typedef struct { s16 f0; s16 f2; u8 pad4[8]; s16 fC; s16 fE; u8 pad10[4]; s32 f14; } Current;
typedef struct { s16 from; s16 to; s32 type; s32 a; s32 b; } Rule;
typedef struct { s32 id; void (*f4)(s32, s32); s32 f8; s32 fC; void (*f10)(void); s32 f14; } Type;
typedef struct { u8 pad0[0x228]; f32 f228; f32 f22C; u8 pad230[8]; f32 f238; f32 f23C; u8 pad240[0x10]; s32 f250; s32 f254; s32 f258; } View;

extern LevelMode D_001DFC60;
extern Save D_00171B40;
extern s32 D_00171C08[];
static __inline__ long bit_of(unsigned long x, int n) { return (x >> n) & 1; }

extern u8 D_00171BA4[];
extern Memory D_0023AB00;
extern Flags D_00239740;
extern Handles D_001D2200;
extern Current D_001DFC40;
extern Rule D_003DB8B0[];
extern s32 D_003DB820[][6];
extern View D_00237240;
extern vu0_q D_00229E50;
extern s32 D_0023A880[];
extern u8 D_0023AC00[];
extern char D_003DB7E0[];
extern u8 D_0020694F[];
extern s32 D_0021EDD4;
extern s32 D_0021EDC4;
extern s32 D_0021DDB4;
extern s32 D_0021DE10;
extern s32 D_002212E0;
extern s8 D_002209B4;
extern s32 D_0021DD60;
extern s32 D_0021DD5C;
extern s32 D_0021DA20;
extern s32 D_0022130C;
extern u8 D_0022122C;
extern u8 D_0022122D;
extern u8 D_0022122E;
extern f32 D_00221230;
extern f32 D_00221234;
extern f32 D_00221238;
extern f32 D_0022123C;

extern void func_00453608(void *, s32, s32);
extern void func_0047F568(s32, s32, s32, s32, s32);
extern void func_0047EFA8(void);
extern s32 func_004F2520(void);
extern s32 func_0054AAD8(s32);
extern s32 *func_0054A980(s32);
extern char *func_0045E038(s32);
extern char *func_0011AFC8(char *, char *, s32);
extern void func_004F53C0(void);
extern void func_0045F700(void);
extern void func_00461990(s32, s32);
extern void func_00462080(u8);
extern s32 func_004F24A8(s32);
extern void func_00462160(s32);
extern s32 func_004F2430(s32);
extern void func_00462240(s32);
extern void func_0046F0D0(void);
extern void func_00126E20(s32);
extern void func_001595F8(s32, s32, s32, s32, s32);
extern void func_00159128(void);
extern void func_00157F98(void);
extern void func_004E23A0(void);
extern void func_00161CF0(void);
extern void func_0015ADA8(void);
extern void func_00489368(void);
extern void func_00158598(s32);
extern void func_00158568(void);
extern void func_004593D8(s32, s32, s32);
extern void func_00159AB0(s32, void *);
extern void func_004F5180(void);
extern void func_004F3898(void);

s32 D_00220980 = 0;
s32 D_00220968 = 1;
s32 D_0022096C = 1;
s32 D_00220948 = 0;
s32 D_0022094C = 0;
void (*D_00220934)(s32, s32) = 0;
s32 D_00220938 = 0;
s32 D_0022093C = 0;
void (*D_00220940)(void) = 0;
s32 D_00220944 = 0;

// Starts a level change: picks the transition type for the level pair and installs its callbacks.
/* Changes from the level in D_0021DE10 to the one in D_002212E0: loads the new one's settings, frees the open handles and picks
 * the routines of the change by the first rule in D_003DB8B0 that fits both. */
s32 func_004F3DA8(void) {
    s32 i;
    s32 old;
    s32 from;
    s32 to;
    s32 index;
    s32 size;
    s32 t;
    s32 id;
    Rule *rule;
    s32 *type;

    func_00453608(D_0023A880, -1, 0x80);
    if (D_0021EDD4 == 1) {
        func_0047F568(6, 2, 0, 0, 0);
        func_0047EFA8();
    } else {
        D_0021DDB4 = 6;
        D_002209B4 = 0;
        if (D_002212E0 == 1 || D_002212E0 == 0x15) {
            if (!bit_of(D_00171C08[0], 2)) {
                { s32 *e = func_0054A980(func_0054AAD8(func_004F2520())); func_0011AFC8(D_003DB7E0, func_0045E038(e[1]), 0x40); }
                D_0021EDC4 = 6;
                D_00220980 = 2;
                func_004F53C0();
                D_002209B4 = 1;
                D_0021EDC4 = -2;
                D_00220980 = 0;
            }
        }
        if ((u32)(D_002212E0 - 1) < 0x27) {
            old = D_0021DE10;
            D_0021DE10 = D_002212E0;
            func_0045F700();
            D_0021DE10 = old;
            D_001DFC60.f4 = D_0023AB00.fB0;
            if (D_001DFC60.f0 != D_00171B40.f12) {
                func_00461990(D_00171B40.f12, 0);
            }
            if (D_002212E0 >= 0x14) {
                D_001DFC60.f24 = D_0023AB00.fB4;
                if (D_001DFC60.f20 != 5) {
                    func_00461990(D_00171B40.f34, 1);
                }
            } else {
                D_001DFC60.f20 = -1;
                D_0023AB00.fAC = D_0023AB00.fB0;
                D_001DFC60.f24 = 0;
            }
            if (D_001DFC60.f40 != D_00171BA4[0]) {
                func_00462080(D_00171BA4[0]);
            }
            t = func_004F24A8(D_002212E0);
            D_0021DD60 = t;
            if (D_001DFC60.f58 != t) {
                func_00462160(t);
            }
            t = func_004F2430(D_002212E0);
            D_0021DD5C = t;
            if (D_001DFC60.f70 != t) {
                func_00462240(t);
            }
        } else {
            D_001DFC60.f0 = -1;
            D_001DFC60.f20 = -1;
            D_001DFC60.f4 = 0;
            D_001DFC60.f24 = 0;
        }
    }
    D_00239740.f10 |= 0x80000000;
    if (D_0021EDD4 == 0) {
        func_0046F0D0();
    }
    func_00126E20(0);
    func_001595F8(2, 0, 0, 0, 0);
    func_00159128();
    func_00157F98();
    func_004E23A0();
    if (D_0021EDD4 == 1) {
        func_00161CF0();
        func_0015ADA8();
    }
    func_00489368();
    D_0020694F[0] = 1;
    {
        Handles *h = &D_001D2200;
        s32 *p = h->f90;
        for (i = 0; i < 0x84; i++, p++) {
            if (*p != 0) {
                func_00158598(*p);
                func_00158568();
                D_0022130C = 0;
                *p = 0;
            }
        }
    }
    from = D_0021DE10;
    to = D_002212E0;
    D_001DFC40.fE = -1;
    D_001DFC40.f2 = -1;
    D_001DFC40.f14 = -1;
    D_001DFC40.fC = 0;
    D_001DFC40.f0 = 0;
    rule = D_003DB8B0;
    D_00220980 = 0;
    D_00220968 = from;
    D_0022096C = to;
    rule = D_003DB8B0;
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
    D_0022094C = 0;
    D_00220948 = 0;
    if (i < 0x66) {
        D_0022094C = rule->b;
        D_00220948 = rule->a;
        index = rule->type;
    }
    type = D_003DB820[index];
    D_00220934 = 0;
    D_00220938 = 0;
    D_0022093C = 0;
    D_00220940 = func_004F3898;
    D_00220944 = 0;
    if (type[1]) D_00220934 = (void (*)(s32, s32))type[1];
    if (type[2]) D_00220938 = type[2];
    if (type[3]) D_0022093C = type[3];
    if (type[4]) D_00220940 = (void (*)(void))type[4];
    if (type[5]) D_00220944 = type[5];
    D_00237240.f258 = 0x10;
    D_00237240.f250 = 0;
    D_00237240.f254 = 0;
    D_00237240.f228 = 0.0f;
    D_00237240.f22C = 524288.0f;
    D_00237240.f238 = 255.0f;
    D_00237240.f23C = 128.0f;
    id = type[0];
    D_001DFC40.fE = id;
    D_0022122C = D_00237240.f250;
    D_0022122D = D_00237240.f254;
    D_0022122E = D_00237240.f258;
    D_00221230 = D_00237240.f228;
    D_00221234 = 524288.0f;
    D_00221238 = 255.0f;
    D_0022123C = 128.0f;
    func_004593D8(0, 0, 0);
    D_00229E50 = 0;
    D_00229E50 = vu0_set_z(D_00229E50, vu0_const_x(0xBF800000));
    size = 0;
    if (D_002212E0 == 0 || (D_0021EDD4 == 1 && D_002212E0 != -1)) {
        size = 0x200000;
    }
    D_0023AB00.fAC = D_0023AB00.fB8 = (D_0023AB00.fAC - size) & ~0x3F;
    D_00239740.f10 |= 0x80000000;
    D_0021DE10 = D_002212E0;
    D_0021DA20 = 0;
    func_00159AB0(D_002212E0, D_0023AC00);
    if (D_0021EDD4 == 1) {
        func_00161CF0();
        func_0015ADA8();
    }
    func_004F5180();
    if (D_00220934 != 0) {
        D_00220934(D_00220948, D_0022094C);
    }
    return 1;
}
