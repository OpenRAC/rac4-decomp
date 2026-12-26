#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Guber Guber;
typedef struct {
    u8 pad[8];
    void (*init)(Guber *);
} GuberClass;
struct Guber {
    s32 uid;
    s32 owner;
    s32 state;
    Guber *next;
    Guber *prev;
    GuberClass *vt;
};

typedef struct { Guber *used[7]; Guber *free[7]; } Lists;
extern Lists guber_pool_lists;
extern u8 *guber_pool_buffers[];
extern s32 guber_pool_node_sizes[];
extern s32 guber_local_creator_id;
extern s32 guber_make_id(s32, s32, s32);
extern void guber_pool_acquire(Guber *, s32);

/* Take a guber of the given type off its free list, put it on the used list, give it a new UID
   and run its init. A creator of -1 means this console; when this console is the owner it is
   also added to the owned records. Returns 0 when the pool is full. */
Guber *guber_alloc_level(s32 type, s32 creator, s32 owner)
{
    Guber **free_head;
    Guber **used_head;
    Guber *guber;
    Guber *next;

    if (creator == -1) {
        creator = guber_local_creator_id;
    }
    free_head = &guber_pool_lists.free[type];
    used_head = &guber_pool_lists.used[type];
    guber = *free_head;
    if (guber != 0) {
        next = guber->next;
        *free_head = next;
        next->prev = 0;
        guber->prev = 0;
        guber->next = *used_head;
        if (*used_head != 0) {
            (*used_head)->prev = guber;
        }
        *used_head = guber;
        guber->uid = guber_make_id(type, creator, ((u8 *)guber - guber_pool_buffers[type]) / guber_pool_node_sizes[type]);
        guber->state = 1;
        guber->owner = owner;
        guber->vt->init(guber);
        if (guber_local_creator_id != -1 && owner == guber_local_creator_id) {
            guber_pool_acquire(guber, 1);
        }
        return guber;
    }
    return 0;
}
