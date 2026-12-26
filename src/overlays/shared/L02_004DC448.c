#include "common.h"
#include "names/level_02.h"
#include "names/resident_data.h"

typedef struct { u8 pad0[0xFC]; s32 type; } ChoiceSub;
typedef struct {
    u8 pad0[0x150];
    ChoiceSub choice;
    u8 pad250[0x63];
    u8 flag;
    u8 pad2B4[0x14];
    f32 lower;
    u8 pad2CC[0xC];
    f32 upper;
    u8 pad2DC[0x18C];
    s32 action;
    u8 pad46C[4];
} ChoiceEntry;
typedef struct {
    u8 pad0[0x7E];
    s16 action;
    u8 pad80[6];
    s16 oldType;
    u8 pad88[0xC];
    s32 index;
} LocalObject;

extern ChoiceEntry view_cameras[];
extern s32 game_state, D_0021E6E4;

/* Updates the local action and resets the entry if its type requires it. */
void func_L02_004DC448(LocalObject *obj) {
    ChoiceEntry *entry = &view_cameras[obj->index];
    ChoiceSub *sub = &entry->choice;
    if (sub->type == obj->oldType && game_state == 0 &&
        (D_0021E6E4 == 0 || D_0021E6E4 == -2)) {
        return;
    }
    if (sub->type != 4 && sub->type != 0x51) {
        entry->flag = 0;
        obj->action = 2;
        ((ChoiceEntry *)(obj->index * 0x470 + (u32)view_cameras))->upper = 0.045f;
        view_cameras[obj->index].lower = 0.045f;
        return;
    }
    entry->action = 2;
    obj->action = 1;
}

