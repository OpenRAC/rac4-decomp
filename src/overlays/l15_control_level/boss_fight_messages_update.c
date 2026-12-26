#include "common.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x50];
    f32 health;
    s32 max_health;
} BossPvar;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x48];
    u8 form;
    u8 pad6A[0x42];
    void *pvars;
} Moby4EC;

typedef struct {
    Moby4EC *boss;
    s32 last_health[10];
} Pvar4EC;

typedef struct {
    u8 pad0[0x2E20];
    f32 health;
    u8 pad2E24[0x100];
    f32 max_health;
} Player4EC;

typedef struct {
    u8 pad0[0x1C38];
    s16 f1C38;
    u8 pad1C3A[0xA];
    s16 f1C44;
    u8 pad1C46[0xA];
    s16 f1C50;
    u8 pad1C52[0xA];
    s16 f1C5C;
    u8 pad1C5E[0xA];
    s16 f1C68;
    u8 pad1C6A[0x16];
    s16 f1C80;
    u8 pad1C82[0xA];
    s16 f1C8C;
    u8 pad1C8E[0xA];
    s16 f1C98;
    u8 pad1C9A[0xA];
    s16 f1CA4;
    u8 pad1CA6[0xA];
    s16 f1CB0;
    u8 pad1CB2[0xA];
    s16 f1CBC;
    u8 pad1CBE[0xA];
    s16 f1CC8;
    u8 pad1CCA[0x1CE4A];
    u32 f1EB14;
} MessageRecordTable;

extern MessageRecordTable message_records;
extern u32 play_time_frames;
extern Player4EC *hero_list[10];
extern s32 game_frame_count;

extern Moby4EC *func_L00_005DB7B0(void);
extern void moby_set_state(Moby4EC *, s32, s32);
extern void help_message_show_with_cooldown(s32, s32, s32, s32);
extern s32 message_request_once(s32, s32, s32);

/* Updates the messages of a boss fight: asks for lines according to the boss's state and
   remaining health, and when a player is below half health after losing over a fifth of it
   (probably health values). */
void boss_fight_messages_update(Moby4EC *moby) {
    Pvar4EC *pvars = (Pvar4EC *)moby->pvars;
    Moby4EC *boss;
    BossPvar *boss_pvars;
    s32 i;

    if (pvars->boss == NULL) {
        pvars->boss = func_L00_005DB7B0();
        return;
    }

    if (moby->state == 0) {
        message_records.f1CB0 = 0;
        message_records.f1CBC = 0;
        message_records.f1CC8 = 0;
        message_records.f1C68 = 0;
        message_records.f1C38 = 0;
        message_records.f1C44 = 0;
        message_records.f1C8C = 0;
        message_records.f1C98 = 0;
        message_records.f1CA4 = 0;
        message_records.f1C50 = 0;
        message_records.f1C5C = 0;
        message_records.f1C80 = 0;
        moby_set_state(moby, 1, -1);
    }

    boss = pvars->boss;
    boss_pvars = (BossPvar *)boss->pvars;
    if (boss->form == 2) {
        help_message_show_with_cooldown(0x28E9, 0x261, 0x8CA0, 2);
        help_message_show_with_cooldown(0x28EA, 0x262, 0x8EF8, 2);
        help_message_show_with_cooldown(0x28EB, 0x263, 0x9150, 2);
    }

    switch (pvars->boss->state) {
        case 2:
            if (message_request_once(0x28EC, 0x264, 2) != 0) {
                message_request_once(0x28ED, 0x265, 2);
                message_request_once(0x28EE, 0x266, 2);
            } else if (play_time_frames - message_records.f1EB14 >= 0x1771U) {
                help_message_show_with_cooldown(0x28E6, 0x25E, 0x8CA0, 2);
            }
            break;
        case 8:
        case 9:
        case 10:
            message_request_once(0x28E2, 0x25A, 2);
            message_request_once(0x28E3, 0x25B, 2);
            break;
        case 5:
            help_message_show_with_cooldown(0x28E9, 0x261, 0x8CA0, 2);
            help_message_show_with_cooldown(0x28EA, 0x262, 0x8EF8, 2);
            help_message_show_with_cooldown(0x28EB, 0x263, 0x9150, 2);
            break;
    }

    if (boss_pvars->health / (f32)boss_pvars->max_health < 0.25f) {
        help_message_show_with_cooldown(0x28E4, 0x25C, 0x1A5E0, 2);
        help_message_show_with_cooldown(0x28E5, 0x25D, 0x1A838, 2);
    }

    {
        Player4EC *player = hero_list[0];
        Player4EC **player_slot = hero_list;
        i = 0;
        do {
            if (player != NULL) {
                if ((f32)pvars->last_health[i] - player->health > player->max_health / 5.0f && player->health < player->max_health * 0.5f) {
                    help_message_show_with_cooldown(0x28E8, 0x260, 0x8CA0, 2);
                }
                if (game_frame_count % 300 != 0) {
                    pvars->last_health[i] = (s32)player->health;
                }
            }
            i++;
            player = *++player_slot;
        } while (i < 10);
    }
}
