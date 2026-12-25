#include "common.h"
#include "names/core.h"
#include "names/game_data.h"
#include "names/resident_data.h"

s32 level_change_pending = 0;

/* Returns 1 when a level change has been requested. */
s32 func_0045CB20(void) {
    return level_change_pending != 0;
}

extern s32 current_level;
extern s32 D_0021DA78;
extern s32 D_0021DE7C;
extern s32 D_002212E0;
extern u8 memcard_state[];
extern void func_004FECA0(void);
extern void func_0045CA58(s32 *);
extern void func_00465DF8(s32);
extern void func_0045CB70(void);
extern void func_004692C8(s32, s32);

u32 is_online_game = 0;

/* Records a request to change level: saves the current level, the destination and a parameter. A
   destination of -1 also clears some state; offline, it can also start the follow-up for the
   destination. */
void func_0045CA60(s32 destination, s32 prepare, s32 param)
{
    u8 *pointer;
    s32 state;
    s32 value;

    func_004FECA0();
    func_0045CA58(&destination);
    value = destination;
    state = current_level;
    level_change_pending = 1;
    D_0021DA78 = state;
    D_0021DE7C = param;
    D_002212E0 = value;
    if (value == -1) {
        pointer = memcard_state;
        if (*(s32 *)(pointer + 0x1E4) != 0) {
            *(s32 *)(pointer + 0x1E4) = 0;
        }
        if (*(s16 *)(pointer + 0x18) >= 0) {
            *(s16 *)(pointer + 0x18) = value;
        }
        func_00465DF8(7);
    }
    if (is_online_game == 0 && prepare != 0) {
        func_0045CB70();
        func_004692C8(0, D_002212E0);
    }
}

/* The callback helpers share the mode and callback-count storage above. */

extern s32 D_003288D0[];
extern s32 D_00328910[];
extern s32 D_00328890[];
extern void func_00159120(void);
extern void func_00159128(void);
extern void func_004F25C8(s32, s32 *);
extern void snd_queue_command_11(s32, s32, s32, s32, s32, s32, void (*)(s32, s32 *), s32 *);
extern s32 func_00157F98(void);

s32 D_00220960 = 0;

/* For a valid slot, resets the slot's word to -1 and queues sound command 11 for its handle,
   with a callback that writes into that word. */
void func_004F25D8(s32 slot_index)
{
    s32 index;
    s32 *slot;
    if (slot_index < 0 || slot_index >= D_00220960) {
        return;
    }
    index = D_003288D0[slot_index];
    slot = &D_00328910[index];
    *slot = -1;
    func_00159120();
    snd_queue_command_11(D_00328890[index], 0, 0x400, 0, 0, 0, func_004F25C8, slot);
    func_00159128();
    func_00157F98();
}


extern s32 D_00328890[];
extern void func_00159120(void);
extern void func_00159128(void);
extern void func_00158598(s32);
extern s32 func_00157F98(void);
extern void func_00161CF0(void);
extern void func_0015ADA8(void);
extern void func_00158568(void);


/* Queues sound command 6 for every slot's handle, then waits until the sound queue is idle,
   running the voice headset and network updates while online. */
void func_004F2680(void)
{
    u32 i;
    s32 one;
    func_00159120();
    for (i = 0; i < D_00220960; i++) {
        func_00158598(D_00328890[i]);
    }
    func_00159128();
    one = 1;
    while (func_00157F98() != 0) {
        if (is_online_game == one) {
            func_00161CF0();
            func_0015ADA8();
        }
    }
    func_00158568();
}
