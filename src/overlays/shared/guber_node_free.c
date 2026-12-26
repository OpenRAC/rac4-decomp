#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct GuberNode GuberNode;

struct GuberNode {
    u32 uid;
    s32 f4;
    s32 state;
    GuberNode *next;
    GuberNode *prev;
};

extern void func_L00_006AAD78(void *);
extern s32 D_223E04;
extern GuberNode *guber_node_free_list_heads[];

u32 guber_uid_type_shift = 0;
u32 guber_uid_type_mask = 0;

/* Marks node arg0 as freed, unlinks it from its active list, pushes it onto its free list, and returns its next node. */
GuberNode *guber_node_free(GuberNode *arg0)
{
    u32 bucket;
    GuberNode *next;
    GuberNode **free_head;
    GuberNode **active_head;

    bucket = (arg0->uid & guber_uid_type_mask) >> guber_uid_type_shift;
    *(s32 *)((u8 *)arg0 + 8) = 2;
    next = arg0->next;
    free_head = &guber_node_free_list_heads[bucket];
    active_head = &(guber_node_free_list_heads - 7)[bucket];
    if (D_223E04 != -1 && arg0->f4 == D_223E04) {
        func_L00_006AAD78(arg0);
    }
    if (arg0->prev != 0) {
        arg0->prev->next = arg0->next;
    }
    if (arg0->next != 0) {
        arg0->next->prev = arg0->prev;
    }
    if (*active_head == arg0) {
        *active_head = arg0->next;
    }
    arg0->prev = 0;
    arg0->next = *free_head;
    if (*free_head != 0) {
        (*free_head)->prev = arg0;
    }
    *free_head = arg0;
    return next;
}
