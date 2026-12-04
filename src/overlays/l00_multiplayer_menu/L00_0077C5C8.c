#include "common.h"

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    char f15[0x11];
    u8 f26[16];
    u8 pad36[10];
} Type1;

extern void *D_002233A4;
extern u16 D_00221928[];
extern char *func_0011A9EC(char *, char *);
extern void func_0015B548(s32);
extern void func_0015D498(void);
extern s32 func_01ED7AF0(Type1 *, void (*)(void), s32);

/* Send the enable mask when the local state is disabled. */
s32 func_L00_0077C5C8(u8 *arg0)
{
    s32 result = 0;
    if (arg0[0x2F5C] == 0) {
        Type1 packet;
        s32 i;
        u8 *p;
        char *name = *(char **)((u8 *)D_002233A4 + 0x64);
        packet.f0 = D_00221928[0];
        func_0011A9EC(packet.f15, name);
        i = 15;
        p = &packet.f26[15];
        do {
            *p-- = 255;
        } while (--i >= 0);
        func_0015B548(func_01ED7AF0(&packet, func_0015D498, 0));
        arg0[0x2F5C] = 1;
        result = 1;
    }
    return result;
}
