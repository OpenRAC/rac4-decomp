#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Info {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 shared;
    u8 fA[2];
    s32 duration;
    s32 f10;
    u8 f14[0xC];
} Info;

typedef struct Slot {
    s32 id;
    s32 f4;
    s32 f8;
    s32 start;
    s32 held;
    s32 f14;
} Slot;

typedef struct ClassSoundData {
    u8 pad[0x28];
    s32 sound_records;
} ClassSoundData;

extern s32 squad_get(void);
extern void sound_voice_start(s32, s32, s32, s32, s32);
extern Info notice_types[];
extern Slot squad_notices[];
extern s32 game_frame_count[1];
extern ClassSoundData *extra_class_data[];
extern u8 D_00245EDB[];

/* Adds a notice of a type to the eight active squad notices and plays the type's sound: expired
   ones are cleared, a free slot is used, else the oldest. A unique type that is already active
   is not added again. */
void func_0047D7B0(s32 arg0, s32 id, s32 param) {
    u8 *state;
    Slot *found;
    s32 i;
    s32 index;

    state = (u8 *)squad_get();
    if (state[1] != 0 || state[0] == 0 || state[3] == 0) {
        return;
    }
    found = 0;
    for (i = 0; i < 8; i++) {
        Slot *slot = &squad_notices[i];
        s32 duration = notice_types[squad_notices[i].id].duration;
        if ((squad_notices[i].held == 0 && duration > 0 && game_frame_count[0] - squad_notices[i].start >= duration) || game_frame_count[0] < squad_notices[i].start) {
            slot->f4 = 0;
            slot->id = 0;
            slot->f8 = -1;
            slot->held = 0;
            slot->start = 0;
            slot->f14 = -1;
        }
        if (squad_notices[i].id == 0) {
            found = &squad_notices[i];
        } else {
            if (squad_notices[i].id == id && notice_types[id].shared != 0) {
                return;
            }
            if (found == 0) {
                found = &squad_notices[i];
            } else if (found->id != 0 && squad_notices[i].start < found->start) {
                found = &squad_notices[i];
            }
        }
    }
    found->id = id;
    found->f8 = param;
    found->f4 = 0;
    found->start = game_frame_count[0];
    found->f14 = -1;
    index = notice_types[id].f10;
    if (index >= 0) {
        sound_voice_start(extra_class_data[D_00245EDB[0]]->sound_records + index * 32, 0, 0, 0, 0x400);
    }
}
