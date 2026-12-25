#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Node Node;

struct Node {
    u32 id;
    s32 owner;
    u32 f8;
    Node *next;
    Node *prev;
    void **vt;
};

extern u32 guber_free_lists[];
extern s32 D_00222124;
extern void func_00511450(void *, s32);

/* Takes a free object of the id's category, moves it to the used list, sets its id and owner and
   calls its init method; returns null when none is free. */
void *guber_alloc(u32 id, s32 owner)
{
    s32 off = (id >> 22) & 0x3C;
    Node **free_head = (Node **)((u8 *)guber_free_lists + off);
    Node **used_head = (Node **)((u8 *)guber_free_lists - 0x1C + off);
    Node *node = *free_head;
    Node *next;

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
        ((void (*)(Node *))node->vt[2])(node);
        if (D_00222124 != -1 && owner == D_00222124)
            func_00511450(node, 1);
        return node;
    }
    return NULL;
}
