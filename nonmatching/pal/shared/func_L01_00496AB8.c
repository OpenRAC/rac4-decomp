/* PAL SCES_532.85 near miss.
 * BYTES 19/108 (9 words differ). List prologue, register assignments and the class test delay slot differ.
 * Both PAL placements reproduce this score and the object has no relocations.
 * Scan the owner's object list for another active entry of class 0x2570.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00496AB8
 * nonmatching/pal/shared/func_L01_00496AB8.c --diff.
 */
#include "common.h"

typedef struct {
    u8 pad00[0x4D6];
    s16 disabled;
} CandidateState;

typedef struct {
    u8 pad00[0xAC];
    CandidateState *state;
    u8 padB0[0xC];
    s16 id;
} Object;

typedef struct {
    const Object *items[16];
    s32 count;
} PointerList;

typedef struct {
    u8 pad00[0xD0];
    PointerList objects;
} Owner;

typedef struct {
    u8 pad00[0x410];
    const Owner *owner;
} State;

s32 func_L01_00496AB8(const Object *object)
{
    const State *state = (const State *)object->state;
    const Owner *owner = state->owner;

    if (owner != NULL) {
        const PointerList *list = &owner->objects;
        s32 count = list->count;

        if (count > 0) {
            s32 i = 0;
            const Object *const *entry = list->items;
            do {
                const Object *other = *entry;
                i++;
                if (other != object && other->id == 0x2570 && other->state->disabled == 0) {
                    return 1;
                }
                entry++;
            } while (i < count);
        }
    }
    return 0;
}
