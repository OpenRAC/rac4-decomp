#include "common.h"
#include "names/game_data.h"

typedef struct Ent {
    u8 pad0[0x10];
    u8 *x10;
    s16 x14;
    s16 x16;
    s16 x18;
    s16 x1A;
    s16 x1C;
    u8 pad1E[2];
} Ent;

typedef struct Hdr {
    s16 n;
    u8 pad2[0xE];
    Ent e[1];
} Hdr;

typedef struct Dat {
    s32 x0;
} Dat;

extern u32 *display_list_cursor;
extern u8 D_001716E0[];
typedef struct B { s32 x0; s32 x4; s32 x8; } B;
extern B D_001DFCF0[];

extern void func_004FE4A0(void);
extern void func_004FE4D8(void);
extern void func_004DFDD8(Ent *e, s32 n, u8 *flags);
extern void func_004DF848(void);
extern s32 func_004DF8F0(u8 *a, void *b, s32 c);
extern void func_004DF9E8(s32 a, u8 *b, u8 *c, void *d);
extern void func_004E7990(s32 a, u64 b, s32 c);

/* Culls the clusters of a sky shell and draws the visible ones, then restores two GS registers. */
void func_004DF2B8(Hdr *shell) {
    Ent *cluster;
    u8 *hidden;
    u8 *a;
    u8 *b;
    u8 *c;
    s32 i;

    if (shell->n == 0) {
        return;
    }
    func_004FE4A0();
    func_004DFDD8(shell->e, shell->n, (u8 *)0x70003F00);
    func_004DF848();
    cluster = shell->e;
    hidden = (u8 *)0x70003F00;
    display_list_cursor[0] = 0x30000007;
    display_list_cursor[1] = (u32)D_001716E0;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000007;
    display_list_cursor += 4;
    for (i = 0; i < *(s16 *)shell; i++, cluster++, hidden++) {
        if (*hidden == 0) {
            b = cluster->x10 + cluster->x1C;
            a = cluster->x10 + cluster->x18;
            c = cluster->x10 + cluster->x1A;
            if (func_004DF8F0(a, (void *)0x70000000, cluster->x14) == 0) {
                func_004DF9E8(shell->e[i].x16, b, c, (void *)0x70000000);
            }
        }
    }
    func_004FE4D8();
    func_004E7990(0x47, 0x3180B, 0);
    func_004E7990(0x4E, (u64)(D_001DFCF0[0].x8 >> 13) | 0x1000000 | ((u64)0x8000 << 17), 0);
}
