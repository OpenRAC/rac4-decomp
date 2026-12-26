#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 value;
    u8 pad4[6];
    s16 count;
} Request;

extern s32 is_online_game;

/* The end of a request: stores its result and sets the number of steps that are left, none without a result. */
void music_restart_result_callback(s32 value, s64 user) {
    Request *request = (Request *)(s32)user;

    if (request != NULL) {
        request->value = value;
        if (value != 0) {
            if (request->count == 1) {
                if (is_online_game == 1) {
                    request->count = 4;
                } else {
                    request->count = 8;
                }
            }
        } else {
            request->count = 0;
        }
    }
}
