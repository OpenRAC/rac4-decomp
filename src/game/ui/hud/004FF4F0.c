#include "common.h"
#include "names/game_data.h"

extern int gui_sprite_type;
typedef struct Type1 {
    char p[20];
    int (*f14)(void *, int);
} Type1;
typedef struct Type2 {
    char p[8];
    Type1 *f8;
} Type2;
/* Return the object if its virtual predicate succeeds. */
void *func_004FF4F0(Type2 *p)
{
    if (p && p->f8->f14(p, gui_sprite_type))
        return p;
    return 0;
}
