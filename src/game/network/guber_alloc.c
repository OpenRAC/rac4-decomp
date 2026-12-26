#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct GuberNode GuberNode;

struct GuberNode {
    u32 id;
    s32 owner;
    u32 f8;
    GuberNode *next;
    GuberNode *prev;
    void **vt;
};

extern u32 guber_free_lists[];
extern s32 guber_local_console_id;
extern void guber_pool_acquire(void *, s32);

/* Takes a free object of the id's category, moves it to the used list, sets its id and owner and
   calls its init method; returns null when none is free. */
void *guber_alloc(u32 id, s32 owner)
{
    s32 off = (id >> 22) & 0x3C;
    GuberNode **free_head = (GuberNode **)((u8 *)guber_free_lists + off);
    GuberNode **used_head = (GuberNode **)((u8 *)guber_free_lists - 0x1C + off);
    GuberNode *node = *free_head;
    GuberNode *next;

    if (node != NULL) {
        next = node->next;
        *free_head = next;
        next->prev = NULL;
        node->prev = NULL;
        node->next = *used_head;
        if (*used_head != NULL)
            (*used_head)->prev = node;
        *used_head = node;
        node->f8 = 1;
        node->id = id;
        node->owner = owner;
        ((void (*)(GuberNode *))node->vt[2])(node);
        if (guber_local_console_id != -1 && owner == guber_local_console_id)
            guber_pool_acquire(node, 1);
        return node;
    }
    return NULL;
}
