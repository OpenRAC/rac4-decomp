#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct Type1 { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; s32 f44; s32 f48; s32 f4C; s32 f50; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; s32 f68; s32 f6C; s32 f70; s32 f74; s32 f78; s32 f7C; s32 f80; s32 f84; s32 f88; s32 f8C; s32 f90; s32 f94; s32 f98; } Type1;
extern Type1 D_0031FF90;
extern s32 player_bolts[];
extern s32 text_get(s32);
/* Fills the 13 leaderboard entries with their names, amounts and marker kinds; the last one is
   the player, with the current bolts. */
void func_004D7D40(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;

    D_0031FF90.f0 = text_get(0x31E3);
    D_0031FF90.f8 = 2;
    D_0031FF90.f4 = 0x43C2E;
    temp_v0 = text_get(0x31E4);
    D_0031FF90.f14 = 1;
    D_0031FF90.fC = temp_v0;
    D_0031FF90.f10 = 0x393A0;
    temp_v0_2 = text_get(0x31E5);
    D_0031FF90.f20 = 1;
    D_0031FF90.f18 = temp_v0_2;
    D_0031FF90.f1C = 0x313E4;
    temp_v0_3 = text_get(0x31E6);
    D_0031FF90.f2C = 2;
    D_0031FF90.f24 = temp_v0_3;
    D_0031FF90.f28 = 0x23988;
    temp_v0_4 = text_get(0x31E7);
    D_0031FF90.f38 = 1;
    D_0031FF90.f30 = temp_v0_4;
    D_0031FF90.f34 = 0x200E4;
    temp_v0_5 = text_get(0x31E8);
    D_0031FF90.f44 = 1;
    D_0031FF90.f3C = temp_v0_5;
    D_0031FF90.f40 = 0x1E7E4;
    temp_v0_6 = text_get(0x31E9);
    D_0031FF90.f50 = 2;
    D_0031FF90.f48 = temp_v0_6;
    D_0031FF90.f4C = 0x192BC;
    D_0031FF90.f54 = text_get(0x31EA);
    D_0031FF90.f58 = 0x17AE8;
    D_0031FF90.f5C = 0;
    temp_v0_7 = text_get(0x31EB);
    D_0031FF90.f68 = 2;
    D_0031FF90.f60 = temp_v0_7;
    D_0031FF90.f64 = 0x13240;
    temp_v0_8 = text_get(0x31EC);
    D_0031FF90.f74 = 1;
    D_0031FF90.f6C = temp_v0_8;
    D_0031FF90.f70 = 0x11620;
    D_0031FF90.f78 = text_get(0x31ED);
    D_0031FF90.f7C = 0xDEA8;
    D_0031FF90.f80 = 0;
    D_0031FF90.f84 = text_get(0x31EE);
    D_0031FF90.f88 = 0xAFC8;
    D_0031FF90.f8C = 0;
    D_0031FF90.f90 = text_get(0x2CF4);
    D_0031FF90.f98 = 0;
    D_0031FF90.f94 = (s32) player_bolts[0];
}
