#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[4];
    u8 unk10;
    u8 pad11[0xB];
    void *unk1C;
} Temp;

typedef struct {
    u8 pad0[0x34];
    u16 unk34;
    u16 unk36;
    u8 pad38[0x35];
    u8 unk6D;
    s16 unk6E;
    u8 pad70[4];
    u16 unk74;
} Obj;

extern s32 is_online_game;
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 func_00510CA8(void);
extern char *sound_from_handle(int);

/* Keeps a moby's animation loop sound playing: starts it when the sound at +0x6D is set and the
   moby is audible, and stops it when the sound changes or the moby is muted. The handle is kept
   at +0x6E, -1 when none. */
void func_0046BF30(Obj *moby) {
    s32 muted;
    s32 playing;
    Temp *sound;

    muted = 0;
    if (is_online_game != 1 || func_00510CA8() == 0) {
        if (moby->unk34 & 0x40) {
            muted = 1;
        } else {
            muted = 0;
        }
    }
    playing = 0;
    sound = (Temp *)sound_from_handle(moby->unk6E);
    if (sound != 0 && moby == sound->unk1C && sound->unk10 != 0) {
        playing = 1;
    }
    if (playing != 0) {
        sound = (Temp *)sound_from_handle(moby->unk6E);
        if (sound->unk1C != moby) {
            moby->unk6E = -1;
        } else if (sound->unkA != moby->unk6D || muted != 0 || (moby->unk74 & 0x8000)) {
            sound_stop_handle(moby->unk6E);
            moby->unk6E = -1;
        }
    } else {
        if (moby->unk6D != 0xFF && muted == 0 && !(moby->unk74 & 0x8000) && !(moby->unk36 & 4)) {
            moby->unk6E = sound_play_moby(moby->unk6D, 4, moby);
        }
    }
}
