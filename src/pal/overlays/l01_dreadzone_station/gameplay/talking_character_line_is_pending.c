#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xC];
    s32 tableIndex;
} StationObjectState;

typedef struct {
    u8 pad00[0xAC];
    StationObjectState *state;
} StationObject;

typedef struct {
    union {
        s32 word;
        s16 halfwords[2];
    } id;
    u8 pad04[0xC];
} StationTableEntry;

extern StationTableEntry talking_character_lines[];
extern s32 message_is_pending(s32 id);

s64 talking_character_line_is_pending(StationObject *object)
{
    StationTableEntry *entry;
    s64 result;
    s32 active;

    entry = &talking_character_lines[object->state->tableIndex];
    result = 0;
    if (entry->id.word != -1) {
        active = message_is_pending(entry->id.halfwords[0]) != 0;
        result = active;
    }
    return result;
}
