/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 asset_cache_release_handle(s32);
s32 mission_banner_release();
extern s32 mission_banner_image_asset_short;

/* Releases the banner layout and its loaded picture. */
void mission_banner_destroy(void) {
    mission_banner_release();
    if (mission_banner_image_asset_short != 0) {
        asset_cache_release_handle(mission_banner_image_asset_short);
        mission_banner_image_asset_short = 0;
    }
}
