#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA[2];
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[8];
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type2;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
} Type3;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Type4;

typedef struct {
    s32 f0;
} Type5;

extern s32 func_0047D4E8(void);
extern s32 func_004E1C00(s32, s32, void *, s32, s32);
extern Type5 game_frame_count;
extern Type1 notice_types[];
extern Type2 squad_notices[];
extern Type3 *D_242C00[];
extern u8 D_245DDB[];

/* Adds a notice of a type to the eight active squad notices and plays the type's sound: expired
   ones are cleared, a free slot is used, else the oldest. A unique type that is already active
   is not added again. */
void func_0047CE78(s32 arg0, s32 type, s32 param) {
    Type4 *squad;
    Type2 *slot;
    s32 i;
    s32 duration;
    s32 sound;

    squad = (Type4 *)func_0047D4E8();
    if (squad->f1 != 0) {
        return;
    }
    if (squad->f0 == 0) {
        return;
    }
    if (squad->f3 == 0) {
        return;
    }

    slot = NULL;
    for (i = 0; i < 8; i++) {
        duration = notice_types[squad_notices[i].f0].fC;
        if ((squad_notices[i].f10 == 0 && duration > 0 && game_frame_count.f0 - squad_notices[i].fC >= duration) ||
            squad_notices[i].fC > game_frame_count.f0) {
            squad_notices[i].f4 = 0;
            squad_notices[i].f0 = 0;
            squad_notices[i].f8 = -1;
            squad_notices[i].f10 = 0;
            squad_notices[i].fC = 0;
            squad_notices[i].f14 = -1;
        }

        if (squad_notices[i].f0 == 0) {
            slot = &squad_notices[i];
        } else {
            if (squad_notices[i].f0 == type && notice_types[type].f9 != 0) {
                return;
            }
            if (slot == NULL) {
                slot = &squad_notices[i];
            } else if (slot->f0 != 0 && squad_notices[i].fC < slot->fC) {
                slot = &squad_notices[i];
            }
        }
    }

    slot->f0 = type;
    slot->f8 = param;
    slot->f4 = 0;
    slot->fC = game_frame_count.f0;
    slot->f14 = -1;
    sound = notice_types[type].f10;
    if (sound >= 0) {
        func_004E1C00(D_242C00[D_245DDB[0]]->f28 + (sound << 5), 0, NULL, 0, 0x400);
    }
}
