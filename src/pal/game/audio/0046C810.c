#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[4];
    u8 unk10;
    u8 pad11[0xB];
    void *unk1C;
} Type1;

typedef struct {
    u8 pad0[0x34];
    u16 unk34;
    u16 unk36;
    u8 pad38[0x35];
    u8 unk6D;
    s16 unk6E;
    u8 pad70[4];
    u16 unk74;
} Type2;

extern s32 is_online_game;
s32 func_00510CA8(void *object);
void *sound_from_handle(s16 index);
void func_004E1AE8(s32 arg0);
s32 sound_play_moby(s32 arg0, s32 arg1, void *arg2);

/* Releases the object's sound handle +0x6E when it no longer matches, or starts sound +0x6D. */
void func_0046C810(Type2 *obj) {
    s32 muted;
    s32 playing;
    Type1 *entry;

    muted = 0;
    if (is_online_game != 1 || func_00510CA8(obj) == 0) {
        if (obj->unk34 & 0x40) {
            muted = 1;
        }
    }
    playing = 0;
    entry = sound_from_handle(obj->unk6E);
    if (entry != NULL && obj == entry->unk1C) {
        playing = entry->unk10 != 0;
    }
    if (playing) {
        entry = sound_from_handle(obj->unk6E);
        if (entry->unk1C != obj) {
            obj->unk6E = -1;
        } else if (entry->unkA != obj->unk6D || muted || (obj->unk74 & 0x8000)) {
            func_004E1AE8(obj->unk6E);
            obj->unk6E = -1;
        }
    } else if (obj->unk6D != 0xFF && !muted && !(obj->unk74 & 0x8000) && !(obj->unk36 & 4)) {
        obj->unk6E = sound_play_moby(obj->unk6D, 4, obj);
    }
}
