/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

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

extern void web_copy_string(char *, char *, s32);
extern char D_0019E178[];

/* Sets a list widget's default sizes, colors and counters, then calls its virtual method at
   +0x58. */
void func_01F04EC4(Type1 *list)
{
    web_copy_string(list->f38, D_0019E178, 0x40);
    list->fB4 = 0xE;
    list->fB8 = 1;
    list->f30 = -1;
    list->f2C = 0xFF00FF00;
    list->f26C = 0xFF000000;
    list->f268 = 0xFFFFFF00;
    list->f270 = 20.0f;
    list->f274 = 20.0f;
    list->fBC = 0;
    list->f280 = 0;
    list->f284 = 0;
    list->f278 = 0;
    list->f250 = 0;
    list->f254 = 0;
    list->fB0->f58(list);
}
