/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct TeleporterVars TeleporterVars;
struct TeleporterVars {
    char _p0[0x30];
    f32 camera_blend;
};
struct Type1 {
    char _p0[0xAC];
    TeleporterVars *fAC;
};

extern s32 multiplayer_match_mode_view[];
extern s32 coop_campaign_active_view[];
extern f32 camera_blend_weights_view[];
#define D_0021E824 (D_0021E824_[0])
#define D_0021E828 (D_0021E828_[0])
#define D_00222A50 (D_00222A50_[0])

/* Unless `multiplayer_match_mode` is 0 and `coop_campaign_active` is 1, sets `camera_blend_weights` to 1 minus the pvar float at +0x30
   clamped to 0 to 1. */
void teleporter_set_camera_blend(Type1 *moby) {
    f32 value;

    if ((multiplayer_match_mode != 0) || (coop_campaign_active != 1)) {
        value = moby->fAC->camera_blend;
        if (value > 1.0f) {
            value = 1.0f;
        } else if (value < 0.0f) {
            value = 0.0f;
        }
        camera_blend_weights = 1.0f - value;
    }
}
