#include "common.h"
#include "names/pal/levels.h"

void mp_clan_member_recycle_queues(s32 object, u8 *arg1);
void mp_clan_message_recycle_queue(void *object, void *queue);
void mp_clan_sent_invite_recycle_queue(void *object, void *queue);
void mp_clan_invitation_recycle_queue(void *object, void *queue);
void mp_clan_ladder_recycle_queue(void *object, void *queue);
void mp_clan_challenge_recycle_queue(void *object, void *queue);
void mp_clan_history_recycle_queue(void *object, void *queue);

/* Clears the clan service's wait flags, sets its cached ids to -1 and empties the two pages of
   each of its record lists. */
void mp_clan_reset(void *clan) {
    (*(s32 *)((s8 *)(clan) + (0x3D4))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x3DC))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x3E0))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x40C))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x414))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x418))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x444))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x44C))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x450))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x47C))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x484))) = -1;
    (*(s8 *)((s8 *)(clan) + (0x30))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x58))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x60))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x68))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x78))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x80))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x88))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x90))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x98))) = 0;
    (*(s8 *)((s8 *)(clan) + (0xA0))) = 0;
    (*(s8 *)((s8 *)(clan) + (0xA8))) = 0;
    (*(s8 *)((s8 *)(clan) + (0xB0))) = 0;
    (*(s8 *)((s8 *)(clan) + (0xB8))) = 0;
    (*(s8 *)((s8 *)(clan) + (0xC0))) = 0;
    (*(s8 *)((s8 *)(clan) + (0xC8))) = 0;
    (*(s8 *)((s8 *)(clan) + (0xF0))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x23C))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x3A8))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x3D8))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x410))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x448))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x480))) = 0;
    (*(s32 *)((s8 *)(clan) + (0x488))) = -1;
    (*(s8 *)((s8 *)(clan) + (0x4C0))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x500))) = 0;
    (*(s8 *)((s8 *)(clan) + (0x538))) = 0;
    (*(s32 *)((s8 *)(clan) + (0x4BC))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x4C4))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x4C8))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x4FC))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x504))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x508))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x534))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x53C))) = -1;
    (*(s32 *)((s8 *)(clan) + (0x540))) = -1;
    (*(s32 *)((s8 *)(clan) + (0))) = -1;
    mp_clan_member_recycle_queues((*(s32 *)((s8 *)(clan) + (0x400))), (u8 *)clan + 0x3E8);
    mp_clan_message_recycle_queue((*(void **)((s8 *)(clan) + (0x438))), (u8 *)clan + 0x420);
    mp_clan_message_recycle_queue((*(void **)((s8 *)(clan) + (0x438))), (u8 *)clan + 0x42C);
    mp_clan_sent_invite_recycle_queue((*(void **)((s8 *)(clan) + (0x470))), (u8 *)clan + 0x458);
    mp_clan_sent_invite_recycle_queue((*(void **)((s8 *)(clan) + (0x470))), (u8 *)clan + 0x464);
    mp_clan_invitation_recycle_queue((*(void **)((s8 *)(clan) + (0x4A8))), (u8 *)clan + 0x490);
    mp_clan_invitation_recycle_queue((*(void **)((s8 *)(clan) + (0x4A8))), (u8 *)clan + 0x49C);
    mp_clan_ladder_recycle_queue((*(void **)((s8 *)(clan) + (0x4E8))), (u8 *)clan + 0x4D0);
    mp_clan_ladder_recycle_queue((*(void **)((s8 *)(clan) + (0x4E8))), (u8 *)clan + 0x4DC);
    mp_clan_challenge_recycle_queue((*(void **)((s8 *)(clan) + (0x528))), (u8 *)clan + 0x510);
    mp_clan_challenge_recycle_queue((*(void **)((s8 *)(clan) + (0x528))), (u8 *)clan + 0x51C);
    mp_clan_history_recycle_queue((*(void **)((s8 *)(clan) + (0x560))), (u8 *)clan + 0x548);
    mp_clan_history_recycle_queue((*(void **)((s8 *)(clan) + (0x560))), (u8 *)clan + 0x554);
}
