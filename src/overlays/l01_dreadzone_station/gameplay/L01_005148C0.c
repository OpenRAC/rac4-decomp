#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

extern void func_L01_00514BD8(u8 *, s32, u8 *);
extern void func_L00_00629EA0(u8 *, s32, s32);
extern s32 func_L00_005A00F8(void);
extern void moby_delete(void *);
extern s32 func_0047B7F8(s32, s32, s32);
extern s32 func_0053F550(void *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 game_state, game_frame_count;
s32 D_0021E814 = 0, D_0021E824 = 0, D_0021E828 = 0;
extern u8 D_003B6F78[];
extern u8 *hero_pointers[];
typedef struct { u8 pad[0x4C]; s32 (*f4C)(u8 *); } Type1;

/* Update of an object a hero can use: once a hero stands on or at it and is in a usable state,
   claims prompt 0x856 and, on button 0x10, calls func_L01_00514BD8. Deletes itself at start in
   some game modes. */
void func_L01_005148C0(u8 *moby) {
    s32 i, id, type, seen;
    u8 *hero, *near_hero;
    if (func_L00_005A00F8() != 0 || game_state == 2 || D_0021E814 == 2) return;
    if (moby[0x20] != 0)
        func_L00_00629EA0(moby, 14, -1);
    switch (moby[0x20]) {
    case 0:
        if ((D_0021E824 == 0 && D_0021E828 == 1) || D_0021E824 == 1) {
            moby_delete(moby);
            return;
        }
        moby[0x30] = 0xFF;
        *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if ((game_frame_count & 3) == (((s32)moby >> 8) & 3)) {
            for (i = 0, near_hero = hero_pointers[0]; i < 10; i++, near_hero = hero_pointers[i]) {
                if (near_hero != 0 && *(u8 **)(near_hero + 0x2EC) == moby)
                    moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2: {
        s32 c0, c1, c2;
        f32 zero;
        seen = 0;
        i = 0;
        hero = hero_pointers[0];
        zero = 0.0f;
        c0 = 0x39; c1 = 0x68; c2 = 0x6A;
        for (; i < 10; i++, hero = hero_pointers[i]) {
            if (hero == 0 || *(f32 *)(hero + 0x2E20) <= zero) continue;
            type = *(s32 *)(hero + 0x25CC);
            if (type == c0 || type == c1 || type == c2 || type == 0x76 ||
                type == 0x7A || type == 0x7B || type == 0x7E || type == 0x7F ||
                type == 0x94 || type == 0x99) continue;
            if (func_0053F550(hero) != 0 || *(u8 **)(hero + 0x2EC) != moby) continue;
            seen = 1;
            func_0047B7F8((*(Type1 **)(hero + 0x14))->f4C(hero), 15, 0x856);
            id = (*(Type1 **)(hero + 0x14))->f4C(hero);
            if (*(s32 *)(D_003B6F78 + id * 0x1C) != 15) continue;
            if (*(s32 *)(*(u8 **)(hero + 0x2F00) + 0x1A4) & 0x10) {
                func_L01_00514BD8(moby, i, hero);
                moby_set_state(moby, 1, -1);
            }
        }
        if (!seen) moby_set_state(moby, 1, -1);
        break;
    }
    }
    ++*(u16 *)(moby + 0x6A);
}