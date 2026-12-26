#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[9];
    u8 shared;
    u8 padA[2];
    s32 duration;
    s32 sound_index;
    s32 text_id;
    u8 pad18[8];
} NoticeType;

typedef struct {
    s32 type;
    s32 f4;
    s32 param;
    s32 start_frame;
    s32 held;
    s32 place;
} SquadNotice;

typedef struct {
    u8 pad0[0x28];
    s32 sound_records;
} ClassSoundData;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} SquadState;

typedef struct {
    s32 count;
} FrameCounter;

extern s32 squad_get(void);
extern s32 sound_voice_start(s32, s32, void *, s32, s32);
extern FrameCounter game_frame_count;
extern NoticeType notice_types[];
extern SquadNotice squad_notices[];
extern ClassSoundData *extra_class_data_short[];
extern u8 squad_notice_sound_class_slot_short[];

/* Adds a notice of a type to the eight active squad notices and plays the type's sound: expired
   ones are cleared, a free slot is used, else the oldest. A unique type that is already active
   is not added again. */
void squad_notice_add(s32 arg0, s32 type, s32 param) {
    SquadState *squad;
    SquadNotice *slot;
    s32 i;
    s32 duration;
    s32 sound;

    squad = (SquadState *)squad_get();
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
        duration = notice_types[squad_notices[i].type].duration;
        if ((squad_notices[i].held == 0 && duration > 0 && game_frame_count.count - squad_notices[i].start_frame >= duration) ||
            squad_notices[i].start_frame > game_frame_count.count) {
            squad_notices[i].f4 = 0;
            squad_notices[i].type = 0;
            squad_notices[i].param = -1;
            squad_notices[i].held = 0;
            squad_notices[i].start_frame = 0;
            squad_notices[i].place = -1;
        }

        if (squad_notices[i].type == 0) {
            slot = &squad_notices[i];
        } else {
            if (squad_notices[i].type == type && notice_types[type].shared != 0) {
                return;
            }
            if (slot == NULL) {
                slot = &squad_notices[i];
            } else if (slot->type != 0 && squad_notices[i].start_frame < slot->start_frame) {
                slot = &squad_notices[i];
            }
        }
    }

    slot->type = type;
    slot->param = param;
    slot->f4 = 0;
    slot->start_frame = game_frame_count.count;
    slot->place = -1;
    sound = notice_types[type].sound_index;
    if (sound >= 0) {
        sound_voice_start(extra_class_data_short[squad_notice_sound_class_slot_short[0]]->sound_records + (sound << 5), 0, NULL, 0, 0x400);
    }
}
