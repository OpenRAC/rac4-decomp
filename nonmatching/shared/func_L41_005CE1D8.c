/* Not matching yet: BYTES 4/668 (tools/try_func.py func_L41_005CE1D8 --diff). Not part of the build. */
typedef struct {
    s32 f0;
    u8 pad4[0x2F14 - 4];
    s32 f2F14;
} Player;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x251 - 0xC];
    u8 f251;
    u8 pad252[0x258 - 0x252];
    s32 f258;
    u8 pad25C[0x7F9 - 0x25C];
    u8 slotState[10];
    char slotNames[10][16];
} Type1;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x80 - 0x10];
    s32 ids[10];
} Type2;

typedef struct {
    u8 pad0[0x1A6];
    u8 f1A6;
} Type3;

extern Player *D_00344C38[];
extern Type2 D_0036D600;
extern Type1 D_172160;
extern s32 D_0021DDB8;
extern Type3 *D_0021DFE8;
u8 D_00220490 = 0;

extern void func_005CE1B8(void);
extern void func_L00_006AA3D0(void);
extern void func_L00_006AAE40(void);
extern void func_L00_006EAB20(void);
extern void func_L00_006EBFE8(void);
extern void func_L00_006F4418(void);
extern void func_L00_006F6E68(void);
extern void func_L00_006F8E98(s32 arg0);
extern void func_L00_006F9558(void);
extern void func_L00_006FA728(void);
extern void func_L01_00495838(void);
extern s32 func_L01_0054D320(f32 step);
extern void func_L41_004B4210(void);
extern s32 func_L41_005CD438(const void *record);
extern void func_L41_00613ED0(void *);

static __inline__ s32 isZero(s32 v) {
    return v == 0;
}

static __inline__ s64 idle(void) {
    s64 r = 0;
    if (D_172160.f258 == 0) {
        r = isZero(D_172160.f8);
    }
    return r;
}

// Once-per-frame tower update: fills the slot id table and drops players without a record
void func_L41_005CE1D8(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 count;
    Player *player;

    if ((u8)idle()) {
        return;
    }
    if (D_0021DDB8 < 2000) {
        func_L01_0054D320(0.2f);
    }
    if (D_00220490 == 0) {
        count = 0;
        for (i = 0, player = D_00344C38[0]; i < 10; player = D_00344C38[++i]) {
            if (player) {
                if (D_00344C38[i]) {
                    count++;
                }
            }
        }
        if (count == D_0021DFE8->f1A6) {
            D_00220490 = 1;
            for (j = 0; j < 10; j++) {
                D_0036D600.ids[j] = -1;
            }
        }
    }
    func_L00_006FA728();
    if (D_172160.f251) {
        func_005CE1B8();
        D_172160.f251 = 0;
    }
    func_L01_00495838();
    func_L41_004B4210();
    func_L00_006EBFE8();
    func_L00_006F4418();
    func_L00_006EAB20();
    func_L00_006F6E68();
    func_L00_006AAE40();
    func_L00_006AA3D0();
    func_L00_006F9558();
    for (i = 0, player = D_00344C38[0]; i < 10; player = D_00344C38[++i]) {
        if (player) {
            if (D_172160.slotState[i] == 1) {
                D_172160.slotState[i] = 2;
                func_L00_006F8E98((s32)D_172160.slotNames[i]);
            }
            if (D_00344C38[i] && func_L41_005CD438(D_00344C38[i]) < 0) {
                func_L41_00613ED0(D_00344C38[i]);
            }
        }
    }
    for (k = 0; k < D_0036D600.fC; k++) {
        if (D_0036D600.ids[k] == -1) {
            for (i = 0, player = D_00344C38[0]; i < 10; player = D_00344C38[++i]) {
                if (player && D_00344C38[i] && D_00344C38[i]->f2F14 == k) {
                    D_0036D600.ids[k] = D_00344C38[i]->f0;
                    break;
                }
            }
        }
    }
}
