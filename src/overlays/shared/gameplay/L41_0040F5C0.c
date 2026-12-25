#include "common.h"
#include "names/levels.h"

extern void func_L00_006EC318(void *, s32 *, s32);
extern void *moby_guber_event_new(void *arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    u8 f0[0x594];
    u8 f594[0xA];
    u8 f59E[0xA];
    u8 f5A8[0xC];
    s32 f5B4[0xA];
} Type1;

extern Type1 D_36D600[];

/* Sends a type 3 event with a player index and two bytes, stores the value for that player in
   the table picked by the kind (1, 2 or 3) and clears the player's word. */
void func_L41_0040F5C0(void *moby, s32 player, s32 kind, s32 stored_value) {
    struct { char byte; char pad[15]; int value; } temp;
    void *event = moby_guber_event_new(moby, 3, 0, 0xFA);
    if (event != 0) {
        temp.value = player;
        func_L00_006EC318(event, &temp.value, 4);
        temp.byte = kind;
        func_L00_006EC318(event, (int *)&temp.byte, 1);
        temp.byte = stored_value;
        func_L00_006EC318(event, (int *)&temp.byte, 1);
    }
    if (kind == 1) {
        D_36D600[0].f594[player] = stored_value;
    } else if (kind == 2) {
        D_36D600[0].f59E[player] = stored_value;
    } else if (kind == 3) {
        D_36D600[0].f5A8[player] = stored_value;
    }
    D_36D600[0].f5B4[player] = 0;
}
