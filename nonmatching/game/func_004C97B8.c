/* Not matching yet: BYTES 44/1128 (tools/try_func.py func_004C97B8 --diff). Not part of the build. */
typedef struct {
    s32 f0, f4, f8, fC;
    u8 f10[0x10];
} Rec;
typedef struct {
    u8 pad[0x34];
    Rec r[4];
} T171948;
typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C;
} Rec2;
typedef struct {
    u8 a[0x40];
    u8 b[0x40];
    u8 c[0x40];
    u8 d[0x40];
    s32 h;
} Slot;
typedef struct {
    u8 b[8];
} Desc;
typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
} Menu;

extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_0049C200(s32 kind, s32 index);
extern void func_0049C248(s32 a, s32 b);
extern void func_0049C328(s32 arg0, s32 arg1, s32 arg2);
extern void func_0049C400(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void func_0049D170(s32 param_a, s32 param_b, s32 source);
extern void func_0049D280(s32 player, s32 count);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern void func_004CA888(void);
extern void func_004CAEC8(s32 index);
extern s32 func_004CAF30(s32 arg0);
extern s32 func_004CAF90(s32 arg0);
extern void func_004CB440(void);
extern void func_004D21F8(void);
extern s32 func_00504F68(u32 id, s32 enabled);
extern s32 func_00505238(s32 handle, u32 value);
extern s32 func_005054F8(u32 id, s32 amount);
extern s32 func_00506120(u32 id, u32 value);

extern T171948 D_00171948;
extern Rec2 D_003D2618[];
extern Desc D_1CDB18[];
extern Desc D_1CDF50[];
extern Desc D_1CDFD0[];
extern s32 D_2218F8;
extern Slot D_30E5C8[];
extern Menu D_30E9D8;

s32 D_0021FA28 = -1;

/* Builds the four save-slot rows of the menu and selects the first used one. */
void func_004C97B8(void) {
    s32 i;

    func_004CB440();
    D_30E9D8.f4 = -1;
    if (!D_0021FA28)
        D_30E9D8.f0 = 0x14;
    else
        D_30E9D8.f0 = 4;
    for (i = 0; i < 4; i++) {
        if (func_004CAF90(i) && D_30E9D8.f4 == -1)
            D_30E9D8.f4 = i;
        func_00505238(func_004A1A60(&D_2218F8, D_003D2618[i].f0), (u32)D_30E5C8[i].a);
        func_00505238(func_004A1A60(&D_2218F8, D_003D2618[i].f4), (u32)D_30E5C8[i].b);
        func_00505238(func_004A1A60(&D_2218F8, D_003D2618[i].f8), (u32)D_30E5C8[i].c);
        func_00505238(func_004A1A60(&D_2218F8, D_003D2618[i].fC), (u32)D_30E5C8[i].d);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[i].f0), 0);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[i].f4), 0);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[i].f8), 0);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[i].fC), 0);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[i].f1C), 0);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[i].f18), 0);
        D_30E5C8[i].h = func_00499CA0(func_004CAF30(i) ? &D_1CDF50[D_00171948.r[i].f0 % 20] : &D_1CDFD0[i], -1);
        func_005054F8(func_004A1A60(&D_2218F8, D_003D2618[i].f10), 1);
        func_00506120(func_004A1A60(&D_2218F8, D_003D2618[i].f10), D_30E5C8[i].h);
    }
    func_0049D170(0, 0, func_004A1A60(&D_2218F8, 0xC));
    func_0049D280(0, 1);
    {
        s32 group = D_2218F8;
        func_0049C400(0, 0, group, func_004A1A60(&D_2218F8, 0xC), 0);
    }
    if (D_30E9D8.f4 == -1) {
        func_0049C248(0, 0);
    } else {
        func_0049C328(0, 0, 1);
        func_0049C200(0, 0);
    }
    func_004CAEC8(D_30E9D8.f4);
    D_30E9D8.f10 = func_00499CA0(D_1CDB18, -1);
    func_005054F8(func_004A1A60(&D_2218F8, 7), 1);
    func_00506120(func_004A1A60(&D_2218F8, 7), D_30E9D8.f10);
    D_30E9D8.f14 = func_00499CA0(D_1CDB18 - 12, -1);
    func_005054F8(func_004A1A60(&D_2218F8, 1), 1);
    func_00506120(func_004A1A60(&D_2218F8, 1), D_30E9D8.f14);
    func_004D21F8();
    func_004CA888();
}
