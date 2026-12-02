/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. SIZE 304/308. The final boolean result and the connection field store order still differ.
 * Compare with: python tools/check_func.py --version pal func_L00_004FF9A8 nonmatching/pal/l00_multiplayer_menu/func_L00_004FF9A8.c --diff
 */
/* The current stock PAL catalogue comparison reports SIZE ours 304 / disc 312. */
#include "pal/menu_session.h"
#include "pal/l00_hash_table.h"

typedef struct PalMenuConnection PalMenuConnection;
typedef struct {
    s32 type;
    s32 (*create)(PalMenuConnection *connection);
    void (*reset)(PalMenuConnection *connection);
    u8 pad0C[4];
    s32 (*f10)(PalMenuConnection *connection);
} ConnectionMethods;

typedef struct {
    u32 words[8];
} PacketData;

typedef struct {
    u8 pad00[0x6C];
    s32 f6C;
} MenuResources;

typedef struct {
    ConnectionMethods *methods;
    u8 pad04[4];
    u64 f08;
    u8 pad10[0x68];
    s32 f78;
    u8 pad7C[0x24];
    MenuResources *fA0;
    u32 fA4;
    u32 fA8;
    u32 fAC;
    u32 fB0;
    u32 fB4;
    PacketData fB8;
    u8 padD8[0x3C];
    u32 f114;
    u32 f118;
} PacketContext;

struct PalMenuConnection {
    s32 type;
    s32 f04;
    ConnectionMethods *methods;
    u8 pad0C[0x0C];
    u32 f18;
    u8 pad1C[4];
    s32 (*f20)(PalMenuConnection *connection);
    u32 f24;
    u8 pad28[4];
    u32 f2C;
    s32 f30;
    u8 pad34[4];
    u32 f38;
    void *f3C;
    u8 pad40[0x18];
    u32 f58;
    u32 f5C;
    u8 pad60[0x24];
    MenuResources *f84;
    u32 f88;
    u32 f8C;
    PacketData f90;
    PalMenuSession *fB0;
    u32 fB4;
    u32 fB8;
    u32 fBC;
    u8 padC0[0x14];
    u32 fD4;
    u8 padD8[4];
    PacketContext *fDC;
    u8 padE0[8];
    u64 fE8;
    s32 fF0;
    u8 padF4[8];
    u32 fFC;
    u64 f100;
    u32 f108;
    s32 f10C;
    u32 f110;
    u32 f114;
    u8 pad118[0x10];
    void *f128;
    u8 pad12C[4];
};

extern void func_L00_004F89C8(s32 group, s32 code, s32 reason, const char *file, s32 line);
extern s32 func_L00_005080C0(PalMenuConnection *connection);
extern void func_L00_00507E38(PalMenuSession *session);
extern void func_L00_00517468(void *object);
extern void func_L00_00500FA8(PalMenuConnection *connection);
extern s32 func_L00_00500C08(PalMenuConnection *connection, ConnectionMethods *methods);
extern s32 func_L00_004FFF60(PalMenuConnection *connection);

s32 func_L00_004FF9A8(PalMenuConnection *connection, s32 mode)
{
    s32 state;
    s32 type;

    if (connection->methods == NULL) {
        func_L00_004F89C8(0x14, 0xA5, 0xBC, NULL, 0);
        return 0;
    }
    if (func_L00_005080C0(connection) != 0) {
        func_L00_00507E38(connection->fB0);
        connection->fB0 = NULL;
    }
    state = connection->f24 ? 0x6000 : 0x5000;
    connection->fD4 = 0;
    connection->f5C = 0;
    connection->f30 = state;
    connection->f2C = 0;
    connection->f04 = 0;
    type = connection->methods->type;
    connection->f18 = 1;
    connection->f10C = type;
    connection->f38 = 0xF0;
    connection->type = type;
    connection->f58 = connection->fDC->fA4;
    if (connection->f3C != NULL) {
        func_L00_00517468(connection->f3C);
        connection->f3C = NULL;
    }
    func_L00_00500FA8(connection);
    connection->f108 = 0;
    if (mode == 0 && (connection->fB0 == NULL || connection->f20 == func_L00_004FFF60)) {
        return func_L00_00500C08(connection, connection->fDC->methods) != 0;
    }
    connection->methods->reset(connection);
    return 1;
}
