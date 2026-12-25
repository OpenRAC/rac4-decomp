/* Ported from func_L39_006D49A8 in OpenRAC rac3-uya-decomp-pal (src/us/levels/func_L39_006D49A8.c, GPL-3): the rac3 contributors' C, renamed to rac4's symbols. */
#include "common.h"
#include "names/level_00.h"
/* NTSC-U has one default entry (0x63), replacing PAL's five fixed entries. */
void *memcpy(void *, const void *, unsigned int);
extern void *mp_session;
typedef struct {
    u8 pad0[0x18];
    s32 city_id;
    char name[0x5C - 0x1C];
    s32 status;
    u8 is_last;
    u8 pad61[3];
} City;
typedef struct {
    u8 pad0[0xC];
    s32 link_offset;
    u8 pad10[8];
    s32 free_count;
    City *free_list;
} BlockPool;
typedef struct {
    s32 (*cmp)(City *, City *);
    s32 count;
    City **arr;
} PriorityQueue;
typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    u8 padC;
    u8 fD;
    u8 padE[2];
    s32 capacity;
    PriorityQueue heap;
    BlockPool *pool;
} CityList;
typedef struct {
    u8 pad0[0x1D];
    u8 f1D;
    u8 pad1E[0x54 - 0x1E];
    CityList *f78;
} Lobby;
extern char D_00221850[6] __attribute__((aligned(4), section(".data")));

/* Pushes an item onto the priority heap of the global queue: takes an item from the pool, sets its
 * value to 0x63 and copies a name, then sifts it up. Does nothing when a flag is set or the item
 * does not qualify. */
void func_L00_00772D80(City *reply) {
    Lobby *lobby = mp_session;
    CityList *cities = lobby->f78;
    City *item;
    PriorityQueue *h;

    if (lobby->f1D != 0) {
        return;
    }
    if (reply->status == 0 && (u32)(reply->city_id - 0x28) < 0x3C) {
        PriorityQueue *h1 = &cities->heap;
        if (h1->count < cities->capacity) {
            {
                BlockPool *pl = cities->pool;
                City *aa = pl->free_list;
                City *it1;
                if (aa != 0) {
                    City *nx = *(City **)((u8 *)aa + pl->link_offset);
                    pl->free_count--;
                    pl->free_list = nx;
                }
                it1 = aa;
                if (it1 != 0) {
                    *it1 = *reply;
                    {
                        PriorityQueue *ph = &cities->heap;
                        s32 i = ph->count++;
                        s32 p;
                        ph->arr[i] = it1;
                        if (ph->cmp != 0) {
                            p = i / 2;
                            while (i > 0 && (u8)ph->cmp(ph->arr[p], ph->arr[i])) {
                                City *t = ph->arr[p];
                                ph->arr[p] = ph->arr[i];
                                ph->arr[i] = t;
                                i = p;
                            }
                        }
                    }
                }
            }
        }
    }
    if (reply->is_last != 0) {
        h = &cities->heap;
        if (h->count == 0 && cities->capacity > 0) {
            {
                BlockPool *pl = cities->pool;
                City *aa = pl->free_list;
                if (aa != 0) {
                    City *nx = *(City **)((u8 *)aa + pl->link_offset);
                    pl->free_count--;
                    pl->free_list = nx;
                }
                item = aa;
                if (item != 0) {
                    item->city_id = 0x63;
                    memcpy(item->name, D_00221850, 6);
                    {
                        PriorityQueue *ph = &cities->heap;
                        s32 i = ph->count++;
                        s32 p;
                        ph->arr[i] = item;
                        if (ph->cmp != 0) {
                            p = i / 2;
                            while (i > 0 && (u8)ph->cmp(ph->arr[p], ph->arr[i])) {
                                City *t = ph->arr[p];
                                ph->arr[p] = ph->arr[i];
                                ph->arr[i] = t;
                                i = p;
                            }
                        }
                    }
                }
            }
        }
        cities->fD = 1;
        cities->f8 = cities->f4;
        cities->f0 = 0;
    }
}
