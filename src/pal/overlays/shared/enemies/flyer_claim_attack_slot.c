/* cflags: -fno-gcse */
#include "common.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0xD0];
    Moby *members[16];
    s32 count;
    u8 pad114[0x1E1 - 0x114];
    u8 limit;
} MemberGroup;

typedef struct {
    u8 pad00[0x320];
    const MemberGroup *group;
    u8 pad324[0x4DD - 0x324];
    u8 active;
} MemberData;

struct Moby {
    u8 pad00[0xAC];
    MemberData *data;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
};

/* Allow ungrouped members and activate grouped members when their class has room. */
s32 flyer_claim_attack_slot(Moby *moby)
{
    MemberData *pvars = moby->data;
    const MemberGroup *group;
    s32 active;
    s32 count;
    s32 i;

    if (pvars->group == NULL)
        return 1;

    count = pvars->group->count;
    group = pvars->group;
    active = 0;
    for (i = 0; i < count; i++) {
        const Moby *member = group->members[i];

        if (member->classId == moby->classId && member->data->active != 0)
            active++;
    }

    if (active < group->limit) {
        pvars->active = 1;
        return 1;
    }
    return 0;
}
