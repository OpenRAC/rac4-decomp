#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x8];
    s32 f8;
    u8 padC[0xC];
    s32 moby;
    u8 pad1C[0x4];
    void (*update_callback)(s32);
    u8 pad24[0x8];
    u8 f2C;
    u8 pad2D[0x3];
    s32 f30;
    u8 pad34[0x10];
    s32 controller_client_id;
    s32 owner_id;
    s32 previous_owner_id;
    u8 f50;
    u8 owner_change_count;
    u8 pad52[0x2];
} GuberType7Record;

extern s32 func_L00_006F5890(void *);
extern s32 func_L00_006F5BF0(void *, f32 *, f32 *);
extern void func_L00_006F6550(void *, s32, u8, u8);
extern void func_L00_006F6610(void *, s32, u8, u8);
extern void func_L00_006F66E8(void *, u8, u8);
extern s32 online_session_state_short[];
extern s32 *hero_count_ptr;
extern s32 game_frame_count;
s32 D_00220708 = 0;
f32 D_0022070C = 0;

/* Run the record's callback, then pick a new owner for it once the timers allow. */
void guber_type7_update_mp_menu(GuberType7Record *rec)
{
    f32 out[2];
    s32 ok;
    s32 owner;

    if (rec->moby == 0) {
        return;
    }
    if (rec->update_callback != 0) {
        rec->update_callback(rec->moby);
    }
    if (rec->f2C == 0 || rec->f8 == 2 || D_00220708 + 3000 >= online_session_state_short[0x86]) {
        return;
    }
    if (rec->controller_client_id == -1) {
        rec->controller_client_id = func_L00_006F5890(rec);
    }
    ok = 1;
    if (*hero_count_ptr >= 3) {
        s32 slot = ((rec->moby >> 8) ^ game_frame_count) & 0xF;

        ok = slot == 0;
    }
    if (!ok || rec->controller_client_id != online_session_state_short[4]) {
        return;
    }
    if (rec->f30 + 3000 < online_session_state_short[0x86] || rec->owner_id == -1) {
        owner = func_L00_006F5BF0(rec, &out[0], &out[1]);
        if (rec->owner_id == -1) {
            if (owner != -1) {
                func_L00_006F6550(rec, owner, rec->owner_change_count, online_session_state_short[4]);
                rec->previous_owner_id = -1;
                rec->owner_id = owner;
                rec->owner_change_count++;
                return;
            }
        } else if (owner == -1) {
            func_L00_006F66E8(rec, rec->owner_change_count, online_session_state_short[4]);
            rec->owner_id = owner;
            rec->previous_owner_id = owner;
            rec->owner_change_count++;
            return;
        }
        if (rec->owner_id != owner && rec->owner_id != -1 && owner != -1) {
            if (out[1] > D_0022070C && (out[0] < D_0022070C || out[0] < out[1] * 0.5f)) {
                func_L00_006F6610(rec, owner, rec->owner_change_count, online_session_state_short[4]);
                rec->previous_owner_id = rec->owner_id;
                rec->owner_id = owner;
                rec->owner_change_count++;
            }
        }
    }
}
