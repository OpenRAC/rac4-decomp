#include "common.h"
#include "names/game.h"

extern void *moby_get_class_table(s32);

typedef struct Type2 {
    s32 f0;
    void *(*f4)(void *);
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    void *(*f18)(void *);
} Type2;

typedef struct Moby {
    u8 pad0[0xB8];
    struct Moby *parent;
} Moby;

/* Asks the moby's class handler for an object; if that gives none, climbs up to 8 parent links
   and asks the top moby's handler. */
void *moby_resolve_from_parents(Moby *moby) {
    void *result = NULL;
    Type2 *handler;
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    if (moby_get_class_table((s32)moby) != NULL) {
        result = ((Type2 *)moby_get_class_table((s32)moby))->f18(moby);
        if (result != NULL) {
            return result;
        }
    }
    moby = ((p1 = moby->parent) != NULL) ?
           (((p2 = p1->parent) != NULL) ?
            (((p3 = p2->parent) != NULL) ?
             (((p4 = p3->parent) != NULL) ?
              (((p5 = p4->parent) != NULL) ?
               (((p6 = p5->parent) != NULL) ?
                (((p7 = p6->parent) != NULL) ?
                 (((p8 = p7->parent) == NULL) ? p7 : p8)
                : p6)
               : p5)
              : p4)
             : p3)
            : p2)
           : p1)
          : moby;
    handler = (Type2 *)moby_get_class_table((s32)moby);
    if (handler != NULL) {
        result = handler->f4(moby);
    }
    return result;
}
