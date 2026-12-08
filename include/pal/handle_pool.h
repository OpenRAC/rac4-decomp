#ifndef PAL_HANDLE_POOL_H
#define PAL_HANDLE_POOL_H

#include "common.h"

typedef struct HandleEntry HandleEntry;

typedef struct {
    u8 pad0[8];
    void (*activate)(HandleEntry *);
    void (*initialize)(HandleEntry *);
} HandleMethods;

struct HandleEntry {
    u32 handle;
    HandleEntry *next;
    HandleEntry *previous;
    HandleMethods *methods;
};

extern u32 D_00220C28;
extern s32 D_00220C20;
typedef struct {
    HandleEntry *live[7];
    HandleEntry *free[7];
} HandleLists;

extern HandleLists D_00339238;
HandleEntry *func_00512470(u32 handle);

typedef struct OverlayPoolNode OverlayPoolNode;
typedef struct OverlayPoolMethods OverlayPoolMethods;

struct OverlayPoolNode {
    u32 handle;
    s32 owner;
    s32 state;
    OverlayPoolNode *next;
    OverlayPoolNode *previous;
    const OverlayPoolMethods *methods;
};

typedef struct {
    OverlayPoolNode *live[7];
    OverlayPoolNode *free[7];
} OverlayPoolHeads;

extern OverlayPoolHeads D_00343EA0;
extern u8 *D_00343ED8[7];
extern const s32 D_004B49D8[7];
extern s32 D_004B4A20[7];
extern s32 D_004B4AA0[7];
extern u8 *D_00346930[7];

#endif
