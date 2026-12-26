#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct __attribute__((packed, aligned(4))) { int v[3]; } Table;
typedef struct { char pad[9]; unsigned char flag; char pad2[2]; } Entry;
extern Table results_listed_challenges;
extern char level_progress[];
static inline unsigned int addr(unsigned int a, unsigned int b) { return a + b; }
static inline int bit(int x) { return (x >> 3) & 1; }
/* Counts how many of three listed level progress records have their completion byte set, plus
   one if bit 3 of the byte at 0xF10 of the progress table is set. */
int results_count_listed_completions(void) {
    Table copy = results_listed_challenges;
    int i;
    int completed = 0;

    for (i = 0; i < 3; i++) {
        Entry *e = (Entry *)addr((unsigned int)level_progress, (unsigned int)copy.v[i] * 12);
        if (e->flag) completed++;

    }
    return completed + bit(*(unsigned char *)addr((unsigned int)level_progress, 0xF10));
}
