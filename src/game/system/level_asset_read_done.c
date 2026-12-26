/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct AssetLoad AssetLoad;
struct AssetLoad {
    char _p0[0x8];
    s32 result;
    char _pC[0x18];
    s32 state;
};

s32 level_asset_load_update();

/* Disc read callback of the asset load: result 0 moves to state 2; results 1 and 2 record the
   result and move to state 7, and 2 also steps the state machine. */
void level_asset_read_done(AssetLoad *load, s32 result) {
    switch (result) {
    case 0:
        load->state = 2;
        return;
    case 1:
        load->result = result;
        load->state = 7;
        break;
    case 2:
        load->result = result;
        load->state = 7;
        level_asset_load_update();
        break;
    }
}
