#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 challenge_count;
    s32 challenge_ids[10];
    s32 f30;
} ChallengeGroup;

extern ChallengeGroup challenge_menu_groups_short[];

/* Initializes the five 0x34-byte table entries at `challenge_menu_groups_short`. */
void challenge_menu_init_groups(void) {
    ChallengeGroup *p;
    s32 n;

    p = &challenge_menu_groups_short[0];
    n = 0;
    p->f0 = 0x30F3;
    p->challenge_ids[n++] = 8;
    p->challenge_ids[n++] = 0x25;
    p->challenge_ids[n++] = 0xA;
    p->challenge_ids[n++] = 0xB;
    p->challenge_count = n;
    p->f30 = 0x25;

    p = &challenge_menu_groups_short[1];
    n = 0;
    p->f0 = 0x30F4;
    p->challenge_ids[n++] = 0xD;
    p->challenge_ids[n++] = 0x9;
    p->challenge_ids[n++] = 0xF;
    p->challenge_ids[n++] = 0xC;
    p->challenge_ids[n++] = 0xE;
    p->challenge_count = n;
    p->f30 = 0xF;

    p = &challenge_menu_groups_short[2];
    n = 0;
    p->f0 = 0x30F5;
    p->challenge_ids[n++] = 0x11;
    p->challenge_ids[n++] = 0x12;
    p->challenge_ids[n++] = 0x17;
    p->challenge_ids[n++] = 0x10;
    p->challenge_ids[n++] = 0x13;
    p->challenge_ids[n++] = 0x14;
    p->challenge_count = n;
    p->f30 = 0x17;

    p = &challenge_menu_groups_short[3];
    n = 0;
    p->f0 = 0x30F6;
    p->challenge_ids[n++] = 0x15;
    p->challenge_ids[n++] = 0x19;
    p->challenge_ids[n++] = 0x26;
    p->challenge_ids[n++] = 0x16;
    p->challenge_ids[n++] = 0x18;
    p->challenge_count = n;
    p->f30 = 0x26;

    p = &challenge_menu_groups_short[4];
    n = 0;
    p->f0 = 0x30F7;
    p->challenge_ids[n++] = 0x1C;
    p->challenge_ids[n++] = 0x22;
    p->challenge_ids[n++] = 0x27;
    p->challenge_ids[n++] = 0x1A;
    p->challenge_ids[n++] = 0x24;
    p->challenge_count = n;
    p->f30 = 0x27;
}
