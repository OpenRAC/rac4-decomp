/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 skill_point_count(s32);
extern s32 current_level_view[];
#define D_0021DE10 (D_0021DE10_[0])

/* Counts the skill points reached of the current level with `skill_point_count`. */
s32 current_skill_point_count(void) {
    return skill_point_count(current_level);
}
