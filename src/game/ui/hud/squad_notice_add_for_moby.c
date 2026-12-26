#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct NoticeType {
    s32 texture;
    s32 color;
    u8 f8;
    u8 shared;
    u8 fA[2];
    s32 duration;
    s32 sound_index;
    u8 f14[0xC];
} NoticeType;

typedef struct SquadNotice {
    s32 id;
    u8 *object;
    s32 param;
    s32 start;
    s32 held;
    s32 place;
} SquadNotice;

typedef struct ClassSoundData {
    u8 pad[0x28];
    s32 sound_records;
} ClassSoundData;

extern s32 squad_get(void);
extern void sound_voice_start(s32, s32, s32, s32, s32);
extern NoticeType notice_types[];
extern SquadNotice squad_notices[];
extern s32 game_frame_count[1];
extern ClassSoundData *extra_class_data[];
extern u8 squad_notice_sound_class_slot[];

typedef struct {
    u8 pad00[8];
    s16 id;
    s32 value;
} Request;

typedef struct Tint Tint;
extern Request *moby_get_command_request(u8 *);
extern void moby_set_tint(u8 *, s32, s32, Tint *);

/* Select a free or expired slot for an object, or replace the oldest entry. */
void squad_notice_add_for_moby(u8 *object, s32 arg)
{
    u8 *state = (u8 *)squad_get();
    Request *request;
    SquadNotice *found;
    s32 i, index;

    if (state[1])
        return;
    request = moby_get_command_request(object);
    if (!request)
        return;
    found = 0;
    for (i = 0; i < 8; i++) {
        SquadNotice *slot = &squad_notices[i];
        s32 duration = notice_types[squad_notices[i].id].duration;
        if ((squad_notices[i].held == 0 && duration > 0 &&
             game_frame_count[0] - squad_notices[i].start >= duration) ||
            game_frame_count[0] < squad_notices[i].start) {
            slot->object = 0;
            slot->id = 0;
            slot->param = -1;
            slot->held = 0;
            slot->start = 0;
            slot->place = -1;
        }
        if (squad_notices[i].id == 0) {
            found = &squad_notices[i];
        } else {
            if (squad_notices[i].id == request->id && notice_types[squad_notices[i].id].shared &&
                squad_notices[i].object == object) {
                return;
            }
            if (found == 0) {
                found = &squad_notices[i];
            } else if (found->id != 0 && squad_notices[i].start < found->start) {
                found = &squad_notices[i];
            }
        }
    }
    found->id = request->id;
    found->param = arg;
    found->object = object;
    found->start = game_frame_count[0];
    found->held = 0;
    found->place = request->value;
    moby_set_tint(object, 2, notice_types[found->id].color, 0);
    index = notice_types[found->id].sound_index;
    if (index >= 0)
        sound_voice_start(extra_class_data[squad_notice_sound_class_slot[0]]->sound_records + index * 32, 0, 0, 0, 0x400);
}
