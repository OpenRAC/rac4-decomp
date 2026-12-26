#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 rand_below(s32);

typedef struct {
    u8 pad0[0xD];
    u8 fD;
    u8 padE[3];
    u8 f11;
    u8 pad12[0xE];
    s8 f20;
    u8 pad21[2];
    s8 f23;
} Type1;

extern Type1 *match_rules;
extern s32 current_level;


/* Returns a random number from 1 for one of the three kinds of team upgrade choice, leaving out
   the numbers that the current match settings or level rule out. */
s32 team_upgrade_random_choice(s32 kind) {
    s32 count = 0;
    s32 choice;
    s32 v;

    switch (kind) {
    case 1:
        count = 2;
        break;
    case 2:
        count = 3;
        if (match_rules->fD == 0 || match_rules->f23 != 0 || (v = current_level, v == 0x29) || v == 0x3D || v == 0x30 || v == 0x44) {
            count = 2;
        }
        if (match_rules->f11 == 0) count = count - 1;
        break;
    case 3:
        count = 3;
        if (match_rules->f20) count--;
        break;
    }
    choice = rand_below(count) + 1;
    if (kind == 2) {
        if (match_rules->fD == 0 || match_rules->f23 != 0 || (v = current_level, v == 0x29) || v == 0x3D || v == 0x30 || v == 0x44) {
            choice++;
        }
        if (match_rules->f11 == 0) {
            if (choice == 2) choice++;
        }
    }
    if (kind == 3 && match_rules->f20 != 0) {
        if (choice == 2) choice++;
    }
    return choice;
}
