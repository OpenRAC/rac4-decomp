#include "common.h"
#include "names/levels.h"

// For a live moby, clear every node of the list at pvar+0x264 and empty the list.

typedef struct Type3 {
    s32 f0;
    char _p4[0x8 - 0x4];
    struct Type3 *next;
} Type3;

typedef struct Type2 {
    char _p0[0x264];
    Type3 *first_link;
} Type2;

typedef struct Type1 {
    char _p0[0x20];
    u8 state;
    char _p21[0xAC - 0x21];
    Type2 *pvars;
} Type1;

/* Frees every link in the object's link list and empties the list. Does nothing for a missing or
   deleted object. */
void flyer_links_clear(Type1 *moby) {
    Type2 *vars;
    Type3 *link;
    Type3 *next;

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        return;
    }
    vars = moby->pvars;
    if (vars == 0) {
        return;
    }
    link = vars->first_link;
    while (link != 0) {
        next = link->next;
        link->f0 = 0;
        link = next;
    }
    vars->first_link = 0;
}
