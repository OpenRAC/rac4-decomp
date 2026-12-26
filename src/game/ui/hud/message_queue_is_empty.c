#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s16 message_queue_count_short_view[];
#define D_23F2AC (D_23F2AC_[0])

/* Returns 1 when no message is queued. */
s32 message_queue_is_empty(void) {
    return message_queue_count_short < 1;
}
