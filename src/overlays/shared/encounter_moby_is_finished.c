/* Read the object word at +0xAC and forward it to the observed overlay helper. */
#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 pvars;
};

s32 encounter_is_finished(s32);

/* Passes the word in the object's variable slot (+0xAC) on to another routine. */
void encounter_moby_is_finished(Moby *object) {
    encounter_is_finished(object->pvars);
}
