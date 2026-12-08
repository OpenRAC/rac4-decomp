/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_diagnostic.h"

typedef struct {
    u8 bytes[24];
} NetworkSubrecord;

typedef struct {
    u8 pad00[0xB8];
    s32 recordCount;
    u8 padBC[8];
    s32 groupCount;
    u8 padC8[4];
    NetworkSubrecord **groups;
    u8 padD0[0x14];
    s32 group;
    s32 record;
} NetworkGroupList;

extern char D_0019DC20[];

/* Return the selected subrecord through the output parameter. */
s32 func_01F02B38(NetworkGroupList *list, NetworkSubrecord **out)
{
    if (list->groups == NULL)
        func_01F0C090(D_0019DC20, 0x597);
    if (list->record < 0 || list->record >= list->recordCount)
        func_01F0C090(D_0019DC20, 0x598);
    if (list->group < -1 || list->group >= list->groupCount)
        func_01F0C090(D_0019DC20, 0x599);
    if (list->group != -1) {
        *out = &list->groups[list->group][list->record];
    } else {
        *out = NULL;
    }
    return 1;
}
