/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

s32 func_0054AB08(s32, s32);
extern s32 D_0021DE10_[];
extern s32 D_0021F198_[];
#define D_0021DE10 (D_0021DE10_[0])
#define D_0021F198 (D_0021F198_[0])

/* Looks up the id of the current challenge of the current level: the set's first id plus
   `current_challenge_index`. */
void func_0054AA00(void) {
    func_0054AB08(current_level, current_challenge_index);
}
