/* cflags: -mvu0-use-vf0-vf14 */
#include "common.h"
#include "names/level_41.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} Slot;

typedef struct {
    u8 pad0[0x38];
    s32 f38[8];
    s32 f58[8];
    s32 f78;
    s32 f7C;
    s32 f80[8];
    s32 fA0[8];
    s32 fC0[8];
    s32 fE0[8];
    u8 pad100[0x60];
    s32 f160;
} Team;

typedef struct {
    s32 f0[64];
    u8 pad100[4];
    s32 f104;
    s32 f108;
} Spawns;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[4];
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
        struct {
        u8 pad0[0xC];
        s32 fC;
        u8 pad10[4];
    } f20[3];
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 f80[10];
    s16 fA8[10][9];
    s16 f15C[10][9];
    s16 f210[10][9];
    s16 f2C4[10][9];
    s32 f378[10];
    s16 f3A0[10];
    s16 f3B4[10];
    s16 f3C8[10];
    s16 f3DC[10];
    s16 f3F0[10];
    s16 f404[10];
    s16 f418[10];
    s16 f42C[10];
    s16 f440[10];
    s16 f454[10];
    s16 f468[10];
    s16 f47C[10];
    u8 f490[10];
    u8 f49A[10];
    u8 f4A4[10];
    u8 f4AE[10];
    u8 f4B8[10];
    u8 f4C2[10];
    s32 f4CC[10];
    s32 f4F4[10];
    s32 f51C[10];
    s16 f544[10];
    s16 f558[10];
    s16 f56C[10];
    s16 f580[10];
    u8 f594[10];
    u8 f59E[10];
    u8 f5A8[10];
    s32 f5B4[10];
    s16 f5DC[10];
    u8 f5F0[10];
    s32 f5FC[10];
    s32 f624[10];
    u8 f64C[10];
    u8 pad656[2];
    Team *f658;
    s32 f65C;
    Spawns *f660;
} Table;

typedef struct {
    u8 pad0[0x190];
    u8 f190;
} Net;

extern Table D_0036D600;
extern s32 D_002234B8;
extern u8 *moby_array_start;
extern u8 *moby_array_end;
extern Net online_session_state;
extern s32 current_level;

extern void func_L41_0061F7F0(void);
extern void func_L41_00625590(void);
extern void func_L41_00625818(void);
extern void func_L41_00625DE0(void);
extern void func_L41_00625FE0(void);

/* Sets up the multiplayer match state: clears the score table, counts the players and vehicles and picks the number of spawn points. */
void func_L41_0061E808(s32 time_limit, Team *team, s32 scores, Spawns *spawns) {
    s32 min_candidates, third;
    u8 *moby;

    D_0036D600.f0 = time_limit;
    D_0036D600.f4 = -1;
    D_0036D600.f1C = 0;
    D_0036D600.f5C = 0;
    D_0036D600.f60 = 0;
    D_0036D600.fC = 0;
    D_0036D600.f10 = -1;
    D_0036D600.f14 = -1;
    D_0036D600.f18 = 0;
    D_0036D600.f64 = 0;
    D_0036D600.f68 = 0;
    D_0036D600.f6C = 0;
    D_0036D600.f70 = 0;
    D_002234B8 = 0;
    {
        s32 i;

        for (i = 0; i < 3; i++)
            D_0036D600.f20[i].fC = 0;
    }
    {
        s32 i;

        for (i = 0; i < 8; i++) {
            if (team->f58[i] != -1)
                D_0036D600.f68++;
        }
    }
    if (D_0036D600.f68 <= 0) {
        D_0036D600.f68 = 0;
        for (moby = moby_array_start; moby != moby_array_end; moby += 0x100) {
            if (*(s16 *)(moby + 0xBC) == 0x2075)
                D_0036D600.f68++;
        }
    }
    {
        s32 i;

        for (i = 0; i < 10; i++) {
            D_0036D600.f80[i] = -1;
            D_0036D600.f580[i] = 0;
            D_0036D600.f594[i] = 0;
            D_0036D600.f59E[i] = 0;
            D_0036D600.f5A8[i] = 0;
            D_0036D600.f5B4[i] = 0;
            D_0036D600.f5DC[i] = 0;
            D_0036D600.f5F0[i] = 0;
            D_0036D600.f5FC[i] = 0;
            D_0036D600.f624[i] = 0;
            D_0036D600.f64C[i] = 0;
        }
    }
    {
        s32 i, j;

        for (i = 0; i < 10; i++) {
            for (j = 0; j < 9; j++) {
                D_0036D600.fA8[i][j] = 0;
                D_0036D600.f15C[i][j] = 0;
                D_0036D600.f210[i][j] = 0;
                D_0036D600.f2C4[i][j] = 0;
            }
            D_0036D600.f378[i] = 0;
            D_0036D600.f3A0[i] = 0;
            D_0036D600.f3B4[i] = 0;
            D_0036D600.f3C8[i] = 0;
            D_0036D600.f3DC[i] = 0;
            D_0036D600.f3F0[i] = 0;
            D_0036D600.f404[i] = 0;
            D_0036D600.f418[i] = 0;
            D_0036D600.f42C[i] = 0;
            D_0036D600.f440[i] = 0;
            D_0036D600.f454[i] = 0;
            D_0036D600.f468[i] = 0;
            D_0036D600.f47C[i] = 0;
            D_0036D600.f490[i] = 0;
            D_0036D600.f49A[i] = 0;
            D_0036D600.f4A4[i] = 0;
            D_0036D600.f4AE[i] = 0;
            D_0036D600.f4B8[i] = 0;
            D_0036D600.f4C2[i] = 0;
            D_0036D600.f4CC[i] = 0;
            D_0036D600.f4F4[i] = 0;
            D_0036D600.f51C[i] = 0;
            D_0036D600.f544[i] = 0;
            D_0036D600.f558[i] = 0;
            D_0036D600.f56C[i] = 0;
        }
    }
    online_session_state.f190 = 0;
    D_0036D600.f658 = team;
    D_0036D600.f65C = scores;
    D_0036D600.f74 = 0;
    D_0036D600.f660 = spawns;
    D_0036D600.f78 = 0;
    D_0036D600.f7C = 0;
    {
        s32 i;

        for (i = 0; i < 8; i++) {
            D_0036D600.f658->f80[i] = 6;
            D_0036D600.f658->fA0[i] = -1;
            D_0036D600.f658->fE0[i] = 100;
            if (D_0036D600.f658->f38[i] != -1)
                D_0036D600.f658->f160++;
        }
    }
    D_0036D600.f658->f80[D_0036D600.f658->f78] = 0;
    D_0036D600.f658->fC0[D_0036D600.f658->f78] = 0;
    D_0036D600.f658->fE0[D_0036D600.f658->f78] = 100;
    D_0036D600.f658->f80[D_0036D600.f658->f7C] = 1;
    D_0036D600.f658->fC0[D_0036D600.f658->f7C] = 1;
    D_0036D600.f658->fE0[D_0036D600.f658->f7C] = 100;
    D_0036D600.f660->f104 = 0;
    min_candidates = 8;
    if (D_0036D600.f660->f108 <= min_candidates) {
        s32 i, n = 0;

        for (i = 0; i < 64; i++) {
            if (D_0036D600.f660->f0[i] != -1)
                n++;
        }
        if ((u32)(current_level - 0x29) <= 0xE)
            min_candidates = 4;
        third = (s32)((f32)n * 0.33f);
        if (third >= min_candidates)
            min_candidates = third;
        D_0036D600.f660->f108 = min_candidates;
    }
    func_L41_0061F7F0();
    func_L41_00625590();
    func_L41_00625818();
    func_L41_00625DE0();
    func_L41_00625FE0();
}
