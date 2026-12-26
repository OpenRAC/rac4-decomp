#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Event {
    u8 pad0[0x18];
    s32 x18;
    s32 x1C[0x10];
    s32 x5C;
    u8 x60;
    u8 pad61[3];
} Event;

typedef struct Heap {
    s32 (*cmp)(Event *, Event *);
    s32 count;
    Event **arr;
} Heap;

typedef struct Pool {
    u8 pad0[0xC];
    s32 next_off;
    u8 pad10[8];
    s32 nfree;
    Event *free;
} Pool;

typedef struct Queue {
    u8 x0;
    u8 pad1[3];
    s32 x4;
    s32 x8;
    u8 padC;
    u8 xD;
    u8 padE[2];
    s32 cap;
    Heap heap;
    Pool *pool;
} Queue;

typedef struct Net {
    u8 pad0[0x1D];
    u8 x1D;
    u8 pad1E[0x54 - 0x1E];
    Queue *x54;
} Net;

extern Net *mp_session_pal;
extern s32 D_00221910[];
extern s32 D_00221918[];
extern s32 D_00221928[];
extern s32 D_00221938[];
extern s32 D_00221940[];

static inline Event *pool_get(Pool *p)
{
    Event *e = p->free;
    if (e != NULL) {
        p->free = *(Event **)((u8 *)e + p->next_off);
        p->nfree--;
    }
    return e;
}

static inline s32 heap_count(Heap *h)
{
    return h->count;
}

static inline void heap_push(Heap *h, Event *e)
{
    s32 i = h->count++;
    h->arr[i] = e;
    if (h->cmp != NULL) {
        s32 p = i / 2;
        while (i > 0 && (u8)h->cmp(h->arr[p], h->arr[i])) {
            Event *a = h->arr[i];
            Event *b = h->arr[p];
            h->arr[p] = a;
            h->arr[i] = b;
            i = p;
        }
    }
}

#define PUSH_NAMED(kind, src, len)                       \
    {                                                    \
        ev = pool_get(q->pool);                          \
        if (ev != NULL) {                                \
            ev->x18 = kind;                              \
            __builtin_memcpy(ev->x1C, src, len);         \
            heap_push(&q->heap, ev);                     \
        }                                                \
    }

void mp_cities_receive(Event *self)
{
    Queue *q = mp_session_pal->x54;
    Event *ev;

    if (mp_session_pal->x1D != 0) {
        return;
    }
    if (self->x5C == 0 && (u32)(self->x18 - 0x28) < 0x3C && heap_count(&q->heap) < q->cap) {
        Event *e = pool_get(q->pool);
        if (e != NULL) {
            *e = *self;
            heap_push(&q->heap, e);
        }
    }
    if (self->x60 != 0) {
        if (heap_count(&q->heap) == 0 && q->cap > 0) {
            PUSH_NAMED(0x4B, D_00221910, 7);
            PUSH_NAMED(0x4C, D_00221918, 16);
            PUSH_NAMED(0x4D, D_00221928, 11);
            PUSH_NAMED(0x4E, D_00221938, 7);
            PUSH_NAMED(0x4F, D_00221940, 6);
        }
        q->xD = 1;
        q->x8 = q->x4;
        q->x0 = 0;
    }
}
