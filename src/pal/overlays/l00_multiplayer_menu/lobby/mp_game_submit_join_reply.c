/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 bytes[0xB8];
    s32 fB8;
} PalMenuRecordCopy;

/* Copy the supplied block into the current menu record and clear its flag. */
void mp_game_submit_join_reply(const PalMenuRecordCopy *source) {
    u8 *record = *(u8 **)((u8 *)mp_session_pal + 0x48);

    *(PalMenuRecordCopy *)(record + 0x28) = *source;
    record[2] = 0;
}
