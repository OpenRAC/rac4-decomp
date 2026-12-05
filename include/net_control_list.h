#ifndef RAC4_NET_CONTROL_LIST_H
#define RAC4_NET_CONTROL_LIST_H

#include "common.h"

typedef struct NetControlNode {
    struct NetControlNode *previous;
    struct NetControlNode *next;
    char _p8[0xC];
    u32 flags;
    char _p18[0x50];
    s32 key;
} NetControlNode;

extern NetControlNode *D_0016AC18;
extern NetControlNode *D_0016AC1C;

NetControlNode *func_01EE1690(NetControlNode *node);
NetControlNode *func_01EE1690__pal(NetControlNode *node);
NetControlNode *func_01EE1770(s32 *key);

#endif
