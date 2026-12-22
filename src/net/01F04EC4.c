/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct {
    char pad0[0x58];
    void (*f58)(Type1 *);
} Type2;

struct Type1 {
    char pad0[0x2C];
    u32 f2C;
    s32 f30;
    char pad34[4];
    char f38[0x78];
    Type2 *fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    char padC0[0x190];
    s32 f250;
    s32 f254;
    char pad258[0x10];
    u32 f268;
    u32 f26C;
    f32 f270;
    f32 f274;
    s32 f278;
    char pad27C[4];
    s32 f280;
    s32 f284;
};

extern void func_01EEDCD0(char *, char *, s32);
extern char D_0019E178[];

void func_01F04EC4(Type1 *s0)
{
    func_01EEDCD0(s0->f38, D_0019E178, 0x40);
    s0->fB4 = 0xE;
    s0->fB8 = 1;
    s0->f30 = -1;
    s0->f2C = 0xFF00FF00;
    s0->f26C = 0xFF000000;
    s0->f268 = 0xFFFFFF00;
    s0->f270 = 20.0f;
    s0->f274 = 20.0f;
    s0->fBC = 0;
    s0->f280 = 0;
    s0->f284 = 0;
    s0->f278 = 0;
    s0->f250 = 0;
    s0->f254 = 0;
    s0->fB0->f58(s0);
}
