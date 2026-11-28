/* Not matching yet: SIZE ours 368 / retail 376 (tools/try_func.py func_004D7EE0 --diff). Not part of the build. */
extern s32 func_004D8260(void);
extern u8 D_0021DE1C;
extern u8 D_0021DE1D;
extern u8 D_1F87F0[];

typedef struct {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    u8 padC[0x28 - 0xC];
    s32 f28;
    s32 f2c;
    u8 pad30[0x4C - 0x30];
    s32 f4c;
    s32 f50;
    u8 pad54[0x58 - 0x54];
    s32 f58;
    u8 pad5c[0x68 - 0x5C];
    s32 f68;
    u8 pad6c[0x7C - 0x6C];
    s32 f7c;
    u8 pad80[0x88 - 0x80];
    s32 f88;
} S31;

extern S31 D_31FF90;

void func_004D7EE0(void) {
    s32 n = func_004D8260();

    D_31FF90.f58 += n * 0x6E;
    D_31FF90.f7c += n * 0x21C;
    D_31FF90.f88 += n * 0x3CA;
    if (D_1F87F0[0x11D] == 0) {
        D_31FF90.f4c += n * 0x12C;
    } else {
        D_31FF90.f50 = 1;
        D_31FF90.f4c += D_0021DE1C * 0x12C;
    }
    if (D_1F87F0[0x1D1] == 0) {
        D_31FF90.f28 += n * 0x190;
    } else {
        D_31FF90.f2c = 1;
        D_31FF90.f28 += D_0021DE1D * 0x190;
    }
    if (D_1F87F0[0x1DD] == 0) {
        D_31FF90.f4 += n * 0x1F4;
    } else {
        D_31FF90.f8 = 1;
        D_31FF90.f4 += D_0021DE1D * 0x1F4;
    }
    if (((*(s8 *)(D_1F87F0 + 0xF10)) >> 3) & 1) {
        D_31FF90.f68 = 1;
    }
}
