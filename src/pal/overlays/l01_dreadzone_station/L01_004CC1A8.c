#include "common.h"
typedef struct {
    s32 id, value;
} Pair;
typedef struct {
    u8 pad[32];
    Pair slots[8];
    u8 pad60[4];
    u8 useGlobal;
} State;
typedef struct {
    u8 pad[0xAC];
    State *state;
} Object;
typedef struct {
    u8 pad[0xBC];
    u16 id;
} Entry;
extern Pair D_L01_003AB2E0[];
s32 func_L01_004CC1A8(Object *object, Entry *entry) {
    State *state = object->state;
    s32 result = 1;
    u16 id;
    s32 i;
    if (!entry)
        return 0;
    id = entry->id;
    if (state->useGlobal) {
        Pair *pairs = D_L01_003AB2E0;
        s32 key = (s16)id;
        for (i = 0; i < 14; i++) {
            if (pairs[i].id == key) {
                result = pairs[i].value;
                i = 14;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (state->slots[i].id == (s16)id) {
            result = state->slots[i].value;
            i = 8;
        }
    }
    return result;
}
