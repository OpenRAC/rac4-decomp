#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x18];
    s16 f28;
    s16 f2A;
    s16 f2C;
    s16 f2E;
    char f30[0x20];
    char f50[4];
    s8 f54;
} Message;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[8];
    s32 f14;
    u8 pad18[0xC];
    s32 f24;
    u8 pad28[0x121];
    char f149[0x4F];
    s32 f198;
    u8 pad19C[0x8C];
    s32 f228;
    u8 pad22C[0x2C];
    s32 f258;
    s32 f25C;
    u8 pad260[0x3D4];
    u8 f634;
    u8 pad635[0x94];
    u8 f6C9;
    u8 pad6CA[0x12E];
    u8 f7F8;
} Session;

s32 D_L00_00220F6C = 0;
extern s32 D_0021DBC0;
extern s32 D_0021DBC4;
extern s32 D_0021DBC8[2];
extern s32 D_0021DBE0;
extern s32 *D_0021DDA4;
extern s32 D_0021DE10;
extern void *D_0021DDD8;
extern u8 D_001737E8[];
extern Session D_00172160;
extern u8 D_001EE600[];
extern char D_L00_00220F70[];
extern void func_001608D0(s32);
extern s32 func_0015A538(void *);
extern s32 func_0015A8B0(void);
extern s32 func_00472560(s32);
extern char *func_0011A9EC(char *, char *);
extern s32 func_01E9E270(s32, s32, s32, s32, s32, void *);

/* Starts a session as its host: resets the session's state, then sends the others the first message. */
void func_L00_00730780(u8 *menu) {
    Message message;

    D_0021DBC0 = D_L00_00220F6C;
    D_0021DBC4 = 0;
    D_0021DBC8[0] = 0;
    D_0021DBC8[1] = 1;
    func_001608D0(D_0021DBC0);
    if (D_0021DBC0 == 2) {
        D_001737E8[0x2F] = 1;
        D_001737E8[0x1F] = 1;
        D_001737E8[0x21] = 1;
    }
    *D_0021DDA4 = 1;
    D_00172160.f24 = 10;
    D_00172160.f198 = D_0021DE10;
    D_00172160.f258 = 0;
    D_00172160.f25C = 0;
    D_00172160.f228 = 0;
    D_00172160.f6C9 = 0;
    func_0015A538(*(void **)(menu + 0x278));
    func_0015A8B0();
    message.f0 = D_00172160.f14;
    message.f4 = 0;
    message.f28 = 0;
    message.f2A = 0;
    message.f2C = func_00472560(0x16);
    message.f2E = func_00472560(0x16);
    func_0011A9EC(message.f30, D_00172160.f149);
    message.f50[0] = D_L00_00220F70[0];
    message.f8 = -1;
    D_0021DDD8 = D_001EE600;
    D_00172160.f634 = 1;
    message.f54 = 0;
    message.fC = 0;
    if (D_00172160.f258 == 0) {
        func_01E9E270(D_00172160.f7F8 | 0x50, D_00172160.f8, -1, D_0021DBE0, sizeof(message), &message);
    }
}
