#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern void moby_delete(void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern s32 sound_play_class_at(s32, s32, s32, s32, s32);
extern void target_rings_draw(void *);
extern s32 draw_callbacks;
extern s32 current_level;
extern s32 game_frame_count;
/* Updates a ring marker tied to a target moby: frees itself when the target is gone or finished,
   otherwise queues its draw, playing a sound once a second on levels 10 and 30. */
void target_rings_update(u8 *moby) {
    u8 *target = *(u8 **)(moby + 0xB8);
    s32 level;
    if (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD || (moby[0x20] == 1 && !(target[0xBE] & 4))) {
        moby_delete(moby);
        return;
    }
    callback_list_append(&draw_callbacks, target_rings_draw, moby);
    level = current_level;
    if ((level == 10 || level == 30) && game_frame_count % 60 == 41) {
        sound_play_class_at(1, 0, (s32)moby, (s32)(moby + 0x10), 0x24EC);
    }
    if ((*(u8 **)(moby + 0xB8))[0xBE] & 4) moby[0x20] = 1;
}
