#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 owner;
    u8 pad4[0x4C];
} StoredMoby;

typedef struct {
    u8 pad0[0x90];
    u8 capacity;
    u8 pad91[0xF];
} CellList;

typedef struct {
    s16 is_looping;
    s16 stored_count;
    s32 activation_area;
    s32 f8;
    s32 fC;
    u8 pad10[0xC0];
    u8 members[0x50];
    u8 f120[0x60];
    u128 group_centers[4];
    u8 group_count;
    u8 pad1C1[0x3F];
    CellList cell_lists[3];
    u8 f3E0;
    u8 pad3E1;
    u16 query_tag;
    u8 pad3E4[0x14];
    s32 tactical_query;
    u8 pad3FC[9];
    u8 completion_switch_set;
    u8 f406;
} Encounter;

extern StoredMoby squad_stored_mobys[];
u8 encounter_stored_mobys_initialized = 0;
u16 encounter_next_serial = 0;
extern void func_L01_0056AAD8(Encounter *);
extern void encounter_collect_tasks(Encounter *);
extern void encounter_collect_waves(Encounter *);
extern s32 moby_list_clear(void *);
extern s32 cell_list_clear(CellList *);

/*
 * The number of zeros in front of the highest set bit of a size, counted with plzcw.
 * Hand-written on the disc: the add is the trapping addi, which GCC never emits for C, the bgtzl has a nop in its slot, two nops
 * stand behind the label, and the sequence is kept although nothing uses its result.
 */
static __inline__ s32 leading_zeros(s32 x) {
    s32 r;
    __asm__ __volatile__(
        "lui $9, 0x7FFF\n"
        "lui $8, 0x8000\n"
        "and $8, $8, %1\n"
        "and $9, $9, %1\n"
        "plzcw %0, $9\n"
        "nop\n"
        ".set noreorder\n"
        "bgtzl $8, 1f\n"
        "nop\n"
        "addi %0, %0, 1\n"
        "1:\n"
        "nop\n"
        "nop\n"
        ".set reorder" : "=r"(r) : "0"(x) : "$8", "$9");
    return r;
}

/* Whether the channel has its first handle; -1 is none. */
static __inline__ s32 in_use(Encounter *channel) {
    return ~channel->activation_area != 0;
}

/* The other truth value. */
static __inline__ s32 inverse(s32 x) {
    return x ^ 1;
}

/* Resets an encounter: collects its waves and tasks again, clears its two object lists, its
   group centers and its three cell lists; the first call also clears the table of 0x80 stored
   objects. */
void encounter_reset(Encounter *channel) {
    s32 i;
    s32 used;
    u128 *quad;

    if (channel != 0) {
        encounter_collect_waves(channel);
        channel->stored_count = 0;
        used = in_use(channel);
        if (channel->f8 != -1 ? inverse(used) : used) {
            channel->activation_area = -1;
            channel->f8 = -1;
        }
        encounter_collect_tasks(channel);
        channel->fC = 0;
        moby_list_clear(channel->members);
        moby_list_clear(channel->f120);
        quad = channel->group_centers;
        for (i = 3; i >= 0; i--) {
            *quad++ = 0;
        }
        channel->group_count = 0;
        func_L01_0056AAD8(channel);
        cell_list_clear(&channel->cell_lists[0]);
        channel->cell_lists[0].capacity = 8;
        cell_list_clear(&channel->cell_lists[1]);
        channel->cell_lists[1].capacity = 8;
        cell_list_clear(&channel->cell_lists[2]);
        channel->cell_lists[2].capacity = 8;
        channel->f3E0 = 0;
        channel->tactical_query = 0;
        channel->query_tag = ++encounter_next_serial;
        channel->completion_switch_set = 0;
        channel->f406 = 0;
        if (encounter_stored_mobys_initialized == 0) {
            encounter_stored_mobys_initialized = 1;
            for (i = 0x7F; i >= 0; i--) {
                squad_stored_mobys[i].owner = 0;
            }
        }
        leading_zeros(0xFB0);
    }
}
