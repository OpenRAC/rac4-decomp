#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_005D7740(s32 a, s32 b);
extern void *func_003CF4E8();
extern s32 func_L00_005BC980(void *p);
extern void func_L00_005BCBF0(void *, void *, s32);
extern s32 func_L00_0066D220(s32, s32, void *);
extern s32 sound_voice_is_active(s32 arg0, s32 arg1);
extern s32 current_mission;
extern s32 current_level;
extern u8 D_003BBF90[];
extern u8 D_003BD1D0[];
extern void *hero_pointers_short[];

/* Updates an object that lowers a value of every hero on a timer, by a fixed amount or else by a
   percentage of a maximum, probably health. Its first run also sets up a display and a sound. */
void periodic_hero_damage_update(u8 *moby) {
    u8 *vars;
    u8 bits;
    s32 on;
    s32 i;
    void **q;
    void *hero;
    u8 *temp;
    u8 *base;
    s32 x;
    s32 c;
    s32 n;

    bits = moby[0xBE];
    vars = *(u8 **)(moby + 0xAC);
    if (((bits ^ 1) & 1) != 0) {
        on = 1;
        moby[0xBE] = bits | 1;
    } else {
        on = 0;
    }
    if (on != 0) {
        i = 0;
        hero = hero_pointers_short[0];
        q = &hero_pointers_short[0];
        do {
            if (hero != NULL) {
                func_005D7740(i, -1);
            }
            q += 1;
            i += 1;
            hero = *q;
        } while (i < 10);
    }
    if (sound_voice_is_active(0, (s32)moby) == 0) {
        func_L00_0066D220(0, 4, moby);
    }
    temp = func_003CF4E8();
    if (temp != NULL) {
        u8 *sub = *(u8 **)(temp + 0xAC);
        if (sub != NULL) {
            sub[8] = 0x11;
        }
        base = D_003BD1D0;
        func_L00_005BCBF0(base, base - 0x36C, 0x124);
        x = current_level;
        if ((x == 1 || x == 0x15) && current_mission == 0x24) {
            u8 *tp = base - 0x1240;
            tp[0x1294] = 0x80;
            tp[0x1295] = 0;
        } else {
            u8 *tq = D_003BBF90;
            s32 kc = 0x80;
            tq[0x1295] = kc;
            tq[0x1294] = 0;
        }
        D_003BBF90[0x1296] = 0;
        D_003BBF90[0x1297] = 0x30;
    }
    c = *(s32 *)(vars + 0xC);
    if (c == -1) {
        *(s32 *)(vars + 0xC) = *(s32 *)(vars + 0x0);
        return;
    }
    if (func_L00_005BC980(vars + 0xC) != 0) {
        *(s32 *)(vars + 0xC) = -1;
        {
            void **q2;
            n = 9;
            hero = hero_pointers_short[0];
            q2 = &hero_pointers_short[0];
            do {
                if (hero != NULL) {
                    if (*(s32 *)(vars + 0x4) > 0) {
                        *(f32 *)((u8 *)hero + 0x2E20) = *(f32 *)((u8 *)hero + 0x2E20) - (f32)*(s32 *)(vars + 0x4);
                    } else if (*(s32 *)(vars + 0x8) > 0) {
                        *(f32 *)((u8 *)hero + 0x2E20) = *(f32 *)((u8 *)hero + 0x2E20) - ((f32)*(s32 *)(vars + 0x8) * 0.01f * *(f32 *)((u8 *)hero + 0x2F24));
                    }
                }
                q2 += 1;
                n -= 1;
                hero = *q2;
            } while (n >= 0);
        }
    }
}
