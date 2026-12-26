/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *match_rules;
extern void *moby_guber_event_new(void *, s32, s32, s32);
extern s32 pickup_is_variable_weapon(void *);
extern s32 match_rules_count_enabled_items(void);
extern s32 match_rules_allow_item(s32);
extern s32 random_next_int(void);
extern void guber_event_write(void *, void *, s32);

static __inline__ s32 bit_of(s32 i)
{
    return 1 << i;
}

/* Sends the pickup's type 0 event, delayed by 250 when no player is given or the player is 2
   units or more away. For the variable weapon pickup the event carries a random weapon id among
   those the match allows. */
void pickup_event_send_open(u8 *moby, u8 *player)
{
    s32 delay = 0;
    void *event;
    union {
        vu0_q distance;
        u8 slot[1];
    } u;

    if (player == 0) {
        delay = 250;
    } else {
                u.distance = vu0_sum_xyz(vu0_square(vu0_sub_xyz(*(vu0_q *)(player + 0xA0), *(vu0_q *)(moby + 0x10))), vu0_ones());
        if (!(vu0_read_x(u.distance) < 4.0f)) {
            delay = 250;
        }
    }
    event = moby_guber_event_new(moby, 0, 0, delay);
    if (pickup_is_variable_weapon(moby) != 0) {
        s32 allowed_weapons = *(s32 *)(match_rules + 0x3C);
        s32 pick = 0;
        s32 choices = match_rules_count_enabled_items();
        s32 weapon_id;
        s32 me;

        if (match_rules_allow_item(2) != 0) {
            choices--;
        }
        if (choices >= 2) {
            pick = random_next_int() % choices;
        }
        me = 2;
        for (weapon_id = 0; weapon_id < 20; weapon_id++) {
            if (weapon_id != me && (allowed_weapons & bit_of(weapon_id))) {
                if (pick == 0) {
                    break;
                }
                pick--;
            }
        }
        u.slot[0] = weapon_id;
        guber_event_write(event, u.slot, 1);
    }
}
