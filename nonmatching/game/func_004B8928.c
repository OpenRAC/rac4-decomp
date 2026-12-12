/* Not matching yet: BYTES 2/184 (tools/try_func.py func_004B8928 --diff). Not part of the build. */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } Type1;

extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_00505328(s32 handle, u32 value);
extern s32 func_00505B20(void);
extern u8 D_003D9370[];
extern s32 D_221790;
extern Type1 D_30A160[];

/* Picks the current entry's record and sets both of its labels, bright when the record's flag is set, dim otherwise. */
void func_004B8928(void) {
    Type1 *e;
    s32 k;
    u32 color;

    e = D_30A160;
    color = 0x80404040;
    e += func_00505B20();
    k = e->f4;
    if (*((k * 0x14) + D_003D9370) != 0) {
        color = 0x80808080;
    }
    func_00505328(func_004A1A60(&D_221790, *(s32 *)(D_003D9370 + k * 0x14 + 8)), color);
    func_00505328(func_004A1A60(&D_221790, *(s32 *)(D_003D9370 + k * 0x14 + 0xC)), color);
}
