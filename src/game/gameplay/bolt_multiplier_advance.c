#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct {
    char p0[0x1E];
    u8 bolt_multiplier;
    u8 bolt_multiplier_count;
} PlayerProgress;
extern PlayerProgress player_progress[];
extern s32 game_is_challenge_mode(void);

/* In challenge mode, counts towards the next bolt multiplier step: the multiplier rises when the
   count reaches half of its next value, up to 19. */
void bolt_multiplier_advance(void)
{
    if (game_is_challenge_mode()) {
        PlayerProgress *p = player_progress;
        if (p->bolt_multiplier + 1 < 20) {
            s32 a;
            p->bolt_multiplier_count++;
            a = p->bolt_multiplier + 1;
            if (p->bolt_multiplier_count >= (a >> 1)) {
                p->bolt_multiplier = a;
                p->bolt_multiplier_count = 0;
            }
        }
    }
}
