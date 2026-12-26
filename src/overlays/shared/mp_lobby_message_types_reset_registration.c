#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s8 mp_lobby_message_types_registered;

/* Clears the byte at `mp_lobby_message_types_registered`. */
void mp_lobby_message_types_reset_registration(void) {
    mp_lobby_message_types_registered = 0;
}
