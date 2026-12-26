/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/levels.h"
typedef struct { char pad[0x23]; unsigned char value; } Target;
typedef struct { char pad[0x22f0]; Target *first; Target *second; } Record;
typedef struct { char pad[0x2ef0]; Target *target; } Owner;
/* Adds amount to the hero object's alpha byte (+0x23) and copies the result to the attached
   objects in six records; 0 means set it to zero. */
void hero_add_alpha(Owner *hero, int amount) {
    Target *target;
    Record *record;
    Record *end;
    Target *second;
    if (amount == 0) amount = -hero->target->value;
    target = hero->target;
    record = (Record *)hero;
    end = (Record *)((char *)record + 0x1e0);
    target->value += amount;
    do {
        if (record->first) record->first->value = hero->target->value;
        second = record->second;
        record = (Record *)((char *)record + 0x50);
        if (second) second->value = hero->target->value;
    } while ((int)record < (int)end);
}
