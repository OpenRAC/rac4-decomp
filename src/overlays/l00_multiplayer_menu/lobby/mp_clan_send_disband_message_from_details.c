/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/lobby/mp_clan_send_disband_message_from_details.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { char c[8]; } B8;
extern s32 D_003F3D70[];
extern B8 str_disband[];
extern void mp_message_send();
/* Build a request on the stack and pass it on. */
void mp_clan_send_disband_message_from_details(s32 target_id) {
    struct { s32 f0; s32 f4; s32 f8; char pad[0xF]; B8 s; char rest[0x1A0 - 0x2B]; } request;
    request.f0 = D_003F3D70[0];
    request.f4 = 1;
    request.f8 = target_id;
    request.s = str_disband[0];
    mp_message_send(&request);
}
