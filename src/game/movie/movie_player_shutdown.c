#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0xB0];
    s32 fB0;
} Obj4EF608;

extern s32 D_00221EBC;
extern s32 D_00221EA8;
extern s32 D_00221EE8;
extern Obj4EF608 *video_decoder;
extern s32 D_00221ED8;
extern s32 D_00221ED0;
extern u8 D_001599A8[];

extern void func_004F0990(s32);
extern void func_004F22C0(s32);
extern void func_001269F0(s32);
extern void func_001269B0(s32);
extern s32 func_001276D0(s32);
extern void func_001268D0(s32, s32);
extern void sceGsSyncVCallback(u8 *);
extern void video_dec_delete(Obj4EF608 *);
extern void func_004EF768(s32);
extern void func_004F0A88(s32);

/* Shuts the movie player down: stops the streams, ends the decode thread, removes the handlers
   and destroys the decoders. */
void movie_player_shutdown(void) {
    func_004F0990(D_00221EBC);
    func_004F22C0(D_00221EA8);
    func_001269F0(D_00221EE8);
    func_001269B0(D_00221EE8);
    func_001276D0(2);
    func_001268D0(2, video_decoder->fB0);
    sceGsSyncVCallback(D_001599A8);
    video_dec_delete(video_decoder);
    func_004EF768(D_00221ED8);
    func_004F0A88(D_00221ED0);
    *(u32 *)0x1000E000u &= ~2;
}
