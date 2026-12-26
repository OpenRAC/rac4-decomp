#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 name_tag_draw_callbacks;
extern void hero_draw_player_name_tags();
extern void func_005B0038(void *a, void (*b)(), s32 c);

/* Sets the +0x25CA flag once and notifies func_005B0038 when the +0x266D flag is set. */
void hero_queue_name_tag_draw(u8 *player) {
    if (player[0x266D] != 0 && player[0x25CA] == 0) {
        player[0x25CA] = 1;
        func_005B0038(&name_tag_draw_callbacks, hero_draw_player_name_tags, *(s32 *)(player + 0x2EF0));
    }
}
