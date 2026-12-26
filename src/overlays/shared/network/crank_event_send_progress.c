#include "common.h"
#include "names/levels.h"
extern s32 moby_guber_event_new(void *, s32, s32, s32);
extern void func_L00_006EC318(s32, void *, s32);
/* Sends the crank's progress event (kind 0): the progress, a delay, the owner slot, a type byte
   and the two teams. */
void crank_event_send_progress(u8 *crank, s32 team, s32 other_team, s32 type, s32 slot_value, s32 delay, f32 progress) {
    u8 flag[16];
    f32 local10;
    s32 local14;
    s32 local18;
    s32 local1C;
    s32 local20;
    u8 *pvars = *(u8 **)(crank + 0xAC);
    s32 event = moby_guber_event_new(crank, 0, 0, delay);
    local10 = progress;
    func_L00_006EC318(event, &local10, 4);
    local14 = slot_value;
    func_L00_006EC318(event, &local14, 4);
    local18 = *(s32 *)(pvars + 0x10);
    func_L00_006EC318(event, &local18, 4);
    flag[0] = type;
    func_L00_006EC318(event, flag, 1);
    local1C = team;
    func_L00_006EC318(event, &local1C, 4);
    local20 = other_team;
    func_L00_006EC318(event, &local20, 4);
}
