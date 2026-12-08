#ifndef RAC4_PAL_MENU_RECORD_VALIDATION_H
#define RAC4_PAL_MENU_RECORD_VALIDATION_H

#include "common.h"

typedef struct NodeResource {
    void (*release)(struct NodeResource *);
} NodeResource;

typedef struct Node {
    char pad00[0x14];
    char state[0x14];
    NodeResource *resource;
    char pad2C[4];
    void *value;
    struct Node *self;
} Node;

s32 func_003FD5F8(Node *node);
s32 func_L00_00531310(Node *node);

#endif
