#ifndef MENU_NODE_POOL_H
#define MENU_NODE_POOL_H

#include "common.h"

typedef struct {
    u8 pad00[8];
    void *data;
    u8 pad0C[4];
    s32 type;
    u8 flags;
    u8 pad15;
    u8 ownership;
    u8 pad17;
    u32 parent;
    u32 next_sibling;
    u32 first_child;
    u8 pad24[4];
} MenuNode;

typedef struct {
    u32 count;
    u32 capacity;
    MenuNode *nodes;
    u32 ownership;
} MenuNodePool;

#endif
