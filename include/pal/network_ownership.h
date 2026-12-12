#ifndef PAL_NETWORK_OWNERSHIP_H
#define PAL_NETWORK_OWNERSHIP_H

#include "common.h"

typedef struct Group Group;
typedef struct { Group *group; s32 owner, index; void *context; } Check;
typedef struct { Group *group; s32 owner, index, status; void *context; } Event;
struct Group {
    u8 pad00[0x404];
    s32 local;
    u8 pad408[0x58];
    s32 count;
    u8 pad464[20];
    void (*notify)(Event *);
    void *context;
    s32 (*check)(Check *);
    void *checkData;
};
typedef struct { s32 index; u32 mask[8]; s32 first, limit; } Selection;
typedef struct {
    Group *group;
    u8 flags;
    u8 pad05[3];
    s32 command;
    Selection selection;
    s32 length;
    void *data;
} Request;
typedef struct { s32 status; Selection selection; } Response;
/* The six-byte PAL record includes natural alignment padding. */
typedef struct { u8 peer; u16 index; u8 accepted; } Reply;
typedef struct { u8 pad00[12]; s32 owner, target; } Record;
typedef struct { u8 pad00[0x138]; Group *group; } Table;

#endif
