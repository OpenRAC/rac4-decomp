#include "common.h"

/* What everybody has done in the match. */
typedef struct {
    u8 pad0[0x64];
    s32 f64;
    u8 pad68[0x40];
    u16 fA8[10][9];
    u16 f15C[10][9];
    u8 pad210[0x1B8];
    u16 f3C8[10];
    u16 f3DC[10];
    u8 pad3F0[0x28];
    u16 f418[10];
    u16 f42C[10];
    u16 f440[10];
    u16 f454[10];
    u16 f468[10];
    u16 f47C[10];
    u8 pad490[0xA];
    u8 f49A[10];
    u8 f4A4[10];
} Match;

/* The same counts for the round. */
typedef struct {
    u8 pad0[0x528];
    u16 f528[10][9];
    u16 f5DC[10][9];
    u16 f690[10];
    u16 f6A4[10];
    u16 f6B8[10];
    u16 f6CC[10];
    u16 f6E0[10];
    u16 f6F4[10];
    u16 f708[10];
    u8 pad71C[0xA];
    u8 f726[10];
    u8 f730[10];
} Round;

typedef struct {
    s8 f0;
    u8 pad1;
    s8 f2;
    s8 f3;
    s8 f4;
    u8 pad5[3];
    s32 f8;
    s32 fC;
    s16 f10;
    s16 f12;
    s32 f14;
} Kill;

typedef struct {
    u8 pad0[0x25CC];
    s32 f25CC;
    u8 pad25D0[0x9D];
    u8 f266D;
    u8 pad266E[0x76];
    void *f26E4;
    u8 pad26E8[0x738];
    f32 f2E20;
    u8 pad2E24[0xF0];
    s32 f2F14;
    u8 pad2F18[0xD2];
    u8 f2FEA;
} Player;

typedef struct {
    u8 pad0[0x1A6];
    u8 f1A6;
    u8 pad1A7[2];
    u8 f1A9;
} Setup;

typedef struct {
    u8 pad0[0x1E];
    s8 f1E;
    u8 pad1F[0x13];
    u8 f32;
    s8 f33;
    s8 f34;
} Rules;

typedef struct {
    u8 pad0[0x28];
    u8 f28;
    u8 pad29[0x87];
} __attribute__((aligned(16))) Item;

extern Setup *D_0021DFE8;
extern Rules *D_0021DFF0;
extern s32 D_0021EDD4;
extern s32 D_00220B98;
extern s32 D_00220BD8;
extern u8 D_001723B0[];
extern Player *D_003367B8[];
extern Match D_00354630;
extern Round D_001E0D78;

extern s32 func_0045D7B0(s16 id, s16 a, s16 b, s32 c, f32 x, f32 y, f32 z, f32 w);
extern s32 func_0045D950(s16 a, s16 b, s32 c);
extern void func_00496F50(s32, s32, s32);
extern Player *func_00510C30(Player *player);
extern void func_005128B0(void *, f32);
extern void func_005160D8(Player *);
extern void func_0051A998(Player *, Kill *);
extern s32 func_0053F550(Player *);
extern void func_00541B38(void);
extern void func_005431C8(s32, s32, s32);
extern s32 func_00546940(s32);
extern void func_00547DC8(void *, s32, s16);
extern s16 func_00547E00(void *, s32);
extern s16 func_00547E30(void *, s32);
extern Item *func_00548D28(s32, s32);
extern s32 func_00548DA0(void *, s32);

/* Tells whether a player is dead or in one of the states in which he takes no part. */
#define IS_OUT(player)                                                                                   \
    ((player)->f2E20 <= 0.0f || (player)->f25CC == 0x39 || (player)->f25CC == 0x68 ||                    \
     (player)->f25CC == 0x6A || (player)->f25CC == 0x76 || (player)->f25CC == 0x7A ||                    \
     (player)->f25CC == 0x7B || (player)->f25CC == 0x7E || (player)->f25CC == 0x7F ||                    \
     (player)->f25CC == 0x94 || (player)->f25CC == 0x99 || func_0053F550(player))

/* Counts a kill for the one who made it and the one who died, plays its sounds and gives the reward. */
void func_005433E0(Kill *kill) {
    s32 weapon;
    u8 quiet;

    if (kill->f3 >= 0) {
        weapon = func_00546940(kill->f3);
    } else {
        weapon = -1;
    }
    quiet = D_0021DFE8->f1A9;
    if (D_00354630.f64 != 0) {
        if (D_0021DFF0->f1E != 0) {
            if (kill->f0 >= 0) {
                D_00354630.f418[kill->f0]++;
                D_001E0D78.f6A4[kill->f0]++;
                if (kill->fC & 2) {
                    D_00354630.f49A[kill->f0]++;
                    D_001E0D78.f726[kill->f0]++;
                }
                if (kill->fC & 4) {
                    D_00354630.f3C8[kill->f0]++;
                    D_001E0D78.f690[kill->f0]++;
                }
                if (kill->fC & 1) {
                    D_00354630.f4A4[kill->f0]++;
                    D_001E0D78.f730[kill->f0]++;
                }
                if (kill->fC & 0x10) {
                    D_00354630.f468[kill->f0]++;
                    D_001E0D78.f6F4[kill->f0]++;
                }
                if (kill->fC & 8) {
                    D_00354630.f47C[kill->f0]++;
                    D_001E0D78.f708[kill->f0]++;
                }
                if (kill->fC & 0x20) {
                    D_00354630.f454[kill->f0]++;
                    D_001E0D78.f6E0[kill->f0]++;
                }
                if ((u32)weapon < 9) {
                    D_00354630.fA8[kill->f0][weapon]++;
                    D_001E0D78.f528[kill->f0][weapon]++;
                }
            }
            if (kill->f2 >= 0) {
                D_00354630.f42C[kill->f2]++;
                D_001E0D78.f6B8[kill->f2]++;
                if (kill->fC & 4) {
                    D_00354630.f3DC[kill->f2]++;
                }
                if ((u32)weapon < 9) {
                    D_00354630.f15C[kill->f2][weapon]++;
                    D_001E0D78.f5DC[kill->f2][weapon]++;
                }
                if (kill->f8 == D_00220B98) {
                    D_00354630.f440[kill->f2]++;
                    D_001E0D78.f6CC[kill->f2]++;
                }
            }
        }
        if (D_00354630.f64 != 0 && D_00354630.f64 < kill->f14) {
            return;
        }
    }
    if (kill->f0 >= 0) {
        Player *player;

        D_00354630.f418[kill->f0]++;
        player = D_003367B8[kill->f0];
        if (kill->fC & 2) {
            D_00354630.f49A[kill->f0]++;
            if (!quiet && player->f266D) {
                func_00496F50(func_00510C30(player)->f2FEA, 0x7596, 1);
            }
        }
        if (kill->fC & 4) {
            D_00354630.f3C8[kill->f0]++;
            if (!quiet && player->f266D) {
                func_00496F50(func_00510C30(player)->f2FEA, 0x7597, 1);
            }
        }
        if (kill->fC & 1) {
            D_00354630.f4A4[kill->f0]++;
            if (!quiet && player->f266D) {
                func_00496F50(func_00510C30(player)->f2FEA, 0x7592, 1);
            }
        }
        if (kill->fC & 0x10) {
            D_00354630.f468[kill->f0]++;
            if (!quiet && player->f266D) {
                func_00496F50(func_00510C30(player)->f2FEA, 0x7598, 1);
            }
        }
        if (kill->fC & 8) {
            D_00354630.f47C[kill->f0]++;
            if (!quiet && player->f266D) {
                func_00496F50(func_00510C30(player)->f2FEA, 0x7594, 1);
            }
        }
        if (kill->fC & 0x20) {
            D_00354630.f454[kill->f0]++;
            if (!quiet && player->f266D) {
                func_00496F50(func_00510C30(player)->f2FEA, 0x7595, 1);
            }
        }
        if (player != NULL) {
            func_0051A998(player, kill);
            if (D_0021EDD4 == 1) {
                if (!quiet && player->f266D && kill->f10 >= 0 && kill->f12 >= 0) {
                    func_0045D7B0(kill->f10, kill->f12, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    func_0045D950(0x2F61, 0x642, 2);
                }
                if (D_0021DFF0->f32) {
                    if (player->f2F14 != 1) {
                        if (D_001723B0[0]) {
                            if (!IS_OUT(player)) {
                                func_005160D8(player);
                            } else {
                                Player *leader = D_003367B8[D_00220BD8];

                                if (leader != NULL && IS_OUT(leader)) {
                                    func_00541B38();
                                }
                            }
                        }
                    } else {
                        s32 bonus = (D_0021DFE8->f1A6 + 3) * D_0021DFF0->f33;
                        s32 i;

                        func_005128B0(player, bonus);
                        for (i = 0; i < 20; i++) {
                            Item item = *func_00548D28(i, 0);

                            if (item.f28 && func_00548DA0(player->f26E4, i)) {
                                s32 most = func_00547E30(player->f26E4, i);
                                s16 count = func_00547E00(player->f26E4, i) + most / 2;

                                func_00547DC8(player->f26E4, i, most < count ? most : count);
                            }
                        }
                        if (player->f266D && bonus > 0) {
                            func_0045D950(0x2F6F, 0x650, 2);
                        }
                    }
                }
            }
        }
        if ((u32)weapon < 9) {
            D_00354630.fA8[kill->f0][weapon]++;
        }
    }
    if (D_0021EDD4 == 1) {
        Player *player = D_003367B8[kill->f2];

        if (player != NULL) {
            if (kill->f0 >= 0) {
                if (!quiet && player->f266D && kill->f10 >= 0 && kill->f12 >= 0) {
                    func_0045D7B0(kill->f10, kill->f12, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                }
            } else if (D_0021DFF0->f32 && player->f2F14 == 1 && D_001723B0[0]) {
                Player *leader = D_003367B8[D_00220BD8];

                if (leader != NULL && IS_OUT(leader)) {
                    func_00541B38();
                }
            }
            if (D_0021DFF0->f32 && player->f2F14 != 1 && D_0021DFF0->f34 && player->f266D) {
                func_0045D950(0x2F72, 0x653, 2);
            }
        }
    }
    if (kill->f2 >= 0) {
        D_00354630.f42C[kill->f2]++;
        if (kill->fC & 4) {
            D_00354630.f3DC[kill->f2]++;
        }
        if ((u32)weapon < 9) {
            D_00354630.f15C[kill->f2][weapon]++;
        }
        if (kill->f8 == D_00220B98) {
            D_00354630.f440[kill->f2]++;
        }
    }
    func_005431C8(kill->f0, kill->f2, kill->f4);
}
