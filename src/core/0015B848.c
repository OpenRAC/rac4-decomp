/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

typedef struct {
    s32 f0;
    s32 f4;
    char name[0x140];
    s32 f148;
    s32 f14C;
    s32 f150;
    s32 f154;
    s32 f158;
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
} Session;

typedef struct {
    u8 pad0[0x490];
    Session session;
} Work;

typedef struct {
    u8 pad0[0x1A6];
    u8 f1A6;
} Settings;

extern Work D_00172160;
typedef struct { Settings *f0; s32 f4; } Shared;
extern Shared D_0021DFE8;
extern void func_0011A518(void *, s32, u32);
extern s32 func_00161128(void);
extern s32 func_00161158(void);
extern void func_0011A9EC(char *, char *);

void func_0015B848(char *name, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13) STACK_ARGS;

/* Fills the block that describes a session: its name, the settings of the caller and the state of the interrupts around it. */
void func_0015B848(char *name, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13)
{
    func_0011A518(&D_00172160.session, 0, sizeof(Session));
    D_00172160.session.f0 = func_00161128();
    D_00172160.session.f4 = D_0021DFE8.f0->f1A6;
    func_0011A9EC(D_00172160.session.name, name);
    D_00172160.session.f148 = a1;
    D_00172160.session.f14C = a2;
    D_00172160.session.f150 = a3;
    D_00172160.session.f154 = a4;
    D_00172160.session.f158 = a5;
    D_00172160.session.f15C = a6;
    D_00172160.session.f160 = a7;
    D_00172160.session.f164 = a8;
    D_00172160.session.f168 = a9;
    D_00172160.session.f16C = a10;
    D_00172160.session.f170 = a11;
    D_00172160.session.f174 = a12;
    D_00172160.session.f178 = a13;
    D_00172160.session.f17C = func_00161158();
}
