#include "common.h"

typedef struct Menu {
    u8 _p0[0x118];
    s32 state;
} Menu;

typedef struct Ctx {
    u8 _p0[0x34];
    s32 *x34;
    void *x38;
    u8 _p3C[0x48 - 0x3C];
    void *x48;
    void *x4C;
} Ctx;

typedef struct State {
    u8 _p0[0x258];
    s32 x258;
} State;

extern Ctx *D_002233A4;
extern Menu *D_00220D14;
extern s32 D_0021DE80;
extern s32 D_0021DE10;
u8 D_002209A2 = 0;
extern State D_00172160;

extern void func_L00_00708228(void);
extern void func_004593D8(s32, s32, s32);
extern void func_L00_00707FD0(void);
extern s32 func_00159FF8(void *);
extern s32 func_0015A010(void *);
extern void func_L00_00702CA0(void);
extern void func_0015E718(void);
extern void func_L00_00718508(void);
extern void func_L00_007647B0(s32);
extern void func_L00_00718568(void);
extern void func_L00_0070D440(void);
extern s32 func_L00_007665A0(void *);
extern s32 func_L00_00771028(void *);
extern void func_L00_0076F280(void *);

/* Leaves the current menu screen: resets its flags, moves the menu to the state that follows the */
/* screen just left, and refreshes the connection. */
/* Handles the choice made on a menu screen: sets the state of the menu that follows, then updates and draws the parts of the screen. */
void func_L00_00707C28(void)
{
    Ctx *ctx;
    Menu *menu;
    void *object;
    s32 screen;

    ctx = D_002233A4;
    menu = D_00220D14;
    object = ctx->x48;
    func_L00_00708228();
    func_004593D8(0, 0, 0);
    screen = D_0021DE80;
    D_0021DE80 = -1;
    D_002209A2 = 1;
    func_00159FF8(func_L00_00707FD0);
    func_0015A010(func_L00_00707FD0);
    switch (screen) {
    case 1:
        if (D_0021DE10 != 0) {
            func_L00_00702CA0();
        }
        func_0015E718();
        menu->state = 0x1B;
        break;
    case 0:
        func_L00_00718508();
        func_L00_007647B0(0xD);
        menu->state = 0x1A;
        break;
    case 2:
        func_L00_00718508();
        menu->state = 0xE;
        break;
    case 3:
        if (D_0021DE10 != 0) {
            func_L00_00702CA0();
        }
        menu->state = 0x1B;
        break;
    case 4:
        if (D_0021DE10 != 0) {
            func_L00_00702CA0();
        }
        menu->state = 0x12;
        break;
    case 5:
        if (D_0021DE10 != 0) {
            func_L00_00702CA0();
        }
        func_L00_00718508();
        menu->state = 0x18;
        break;
    case 6:
        menu->state = 0x1F;
        break;
    case 7:
        menu->state = 0x1E;
        break;
    case 8:
        menu->state = 0;
        break;
    }
    func_L00_00718568();
    if (screen == 1) {
        func_L00_0070D440();
    }
    if (~*ctx->x34 != 0) {
        func_L00_007665A0(ctx->x38);
        func_L00_00771028(ctx->x4C);
    }
    if (screen == 1 || (screen == 0 && D_00172160.x258 != 0)) {
        func_L00_0076F280(object);
    }
}
