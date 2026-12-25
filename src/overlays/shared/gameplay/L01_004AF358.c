#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u16 saved_ammo[2][32];
    s32 saved_weapon[2];
    s32 loaned_weapon[2];
    u8 disabled;
} Type1;

extern void func_005D76A8(s32, s32, s32);
extern u8 *func_006658C0(s32);
extern s32 func_L00_006CB868(void *, s32);
extern s32 func_L01_00585360(void *a, void *b, s32 c, void *d, void *e);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_L01_004AF7E0(void);
extern s32 D_00221DC8;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 *hero_count_ptr;
extern s32 D_222CD0;
extern s32 D_222CE0;
extern s32 D_222CF0;
extern s32 D_222D00;

/* Starts the weapon loan: registers func_L01_004AF7E0 to restore the loadout, then, unless
   disabled, saves and zeroes each player's 32 weapon ammo counts and remembers the equipped
   weapon. */
/* Per-player setup: registers two tables, then copies and clears each slot's halfwords while the linked block is idle. */
void func_L01_004AF358(u8 *moby) {
    Type1 *vars;
    u8 *hero;
    u8 *saved_ammo;
    s32 i;
    s32 j;
    s32 k;
    s32 off;

    vars = *(Type1 **)(moby + 0xAC);
    D_00221DC8 = (s32)moby;
    func_L01_00591BD8(moby, 1, -1);
    func_L01_00585360(&D_222CD0, &D_222CE0, 4, (void *)func_L01_004AF7E0, moby);
    func_L01_00585360(&D_222CF0, &D_222D00, 4, (void *)func_L01_004AF7E0, moby);
    if (vars->disabled != 0) {
        return;
    }
    for (i = 0; i < *hero_count_ptr; i++) {
        hero = func_006658C0(i);
        saved_ammo = (u8 *)((i << 6) + (u32)vars);
        off = 0;
        k = 31;
        do {
            *(u16 *)saved_ammo = *(u16 *)(*(u8 **)(hero + 0x26E4) + off + 0xA32);
            saved_ammo += 2;
            *(u16 *)(*(u8 **)(hero + 0x26E4) + off + 0xA32) = 0;
            k--;
            off += 0x44;
        } while (k >= 0);
        func_L00_006CB868(hero, 1);
        *(s32 *)(hero + 0x24B0) = 0;
        vars->saved_weapon[i] = *(s32 *)(hero + 0x2318);
        vars->loaned_weapon[i] = -1;
    }
    if (D_0021E824 == 0 && D_0021E828 == 1) {
        for (j = 0; j < *hero_count_ptr; j++) {
            func_005D76A8(j, 8, 0);
        }
    }
}
