#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern char D_00335E58[];
typedef struct Type1 {
    int f0;
    char *f4;
} Type1;
extern Type1 gui_manager[];
extern void fill_words(void *, int, int);
/* Initialize the shared buffer and return its descriptor. */
void *func_005010E0(void)
{
    Type1 *p = gui_manager;
    p->f4 = D_00335E58;
    fill_words(D_00335E58 + 0x18, 0, 0x14);
    fill_words(p->f4, 0, 0x14);
    fill_words(p->f4 + 0x2C, 0, 0x30);
    fill_words(p->f4 + 0x5C, 0, 0x10);
    fill_words(p->f4 + 0x70, 0, 0x10);
    *(int *)(p->f4 + 0x6C) = 0;
    *(int *)(p->f4 + 0x80) = 0;
    *(int *)(p->f4 + 0x14) = 0;
    *(unsigned char *)(p->f4 + 0x84) = 0x3C;
    return p;
}
