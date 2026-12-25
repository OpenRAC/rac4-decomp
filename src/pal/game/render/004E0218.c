#include "common.h"
#include "names/pal/game_data.h"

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
extern u8 D_00171760[];
typedef struct B { s32 x0; s32 x4; s32 x8; } B;
extern B D_001DFD70[];

extern void func_004FF510(void);
extern void func_004FF548(void);
extern void func_004E0D38(Ent *e, s32 n, u8 *flags);
extern void func_004E07A8(void);
extern s32 func_004E0850(u8 *a, void *b, s32 c);
extern void func_004E0948(s32 a, u8 *b, u8 *c, void *d);
extern void func_004E88B8(s32 a, u64 b, s32 c);

/* Culls the clusters of a sky shell and draws the visible ones, then restores two GS registers. */
void func_004E0218(Hdr *shell) {
    Ent *cluster;
    u8 *hidden;
    u8 *a;
    u8 *b;
    u8 *c;
    s32 i;

    if (shell->n == 0) {
        return;
    }
    func_004FF510();
    func_004E0D38(shell->e, shell->n, (u8 *)0x70003F00);
    func_004E07A8();
    cluster = shell->e;
    hidden = (u8 *)0x70003F00;
    display_list_cursor[0] = 0x30000007;
    display_list_cursor[1] = (u32)D_00171760;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000007;
    display_list_cursor += 4;
    for (i = 0; i < *(s16 *)shell; i++, cluster++, hidden++) {
        if (*hidden == 0) {
            b = cluster->x10 + cluster->x1C;
            a = cluster->x10 + cluster->x18;
            c = cluster->x10 + cluster->x1A;
            if (func_004E0850(a, (void *)0x70000000, cluster->x14) == 0) {
                func_004E0948(shell->e[i].x16, b, c, (void *)0x70000000);
            }
        }
    }
    func_004FF548();
    func_004E88B8(0x47, 0x3180B, 0);
    func_004E88B8(0x4E, (u64)(D_001DFD70[0].x8 >> 13) | 0x1000000 | ((u64)0x8000 << 17), 0);
}
