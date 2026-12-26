#include "common.h"
#include "names/pal/game.h"

typedef struct Moby Moby;
struct Moby {
    u8 pad0[0xB8];
    Moby *parent;
};

/* Returns the handler record of an object; slot 0x4 and slot 0x18 hold functions taking the object. */
extern u8 *moby_get_class_table(Moby *);

/* Asks the moby's class handler for an object; if that gives none, climbs up to 8 parent links
   and asks the top moby's handler. */
s32 moby_resolve_from_parents(Moby *moby) {
    Moby *p1;
    Moby *p2;
    Moby *p3;
    Moby *p4;
    Moby *p5;
    Moby *p6;
    Moby *p7;
    Moby *top;
    u8 *h;
    s32 ret;

    ret = 0;
    if (moby_get_class_table(moby) != NULL) {
        ret = (*(s32 (**)(Moby *))(moby_get_class_table(moby) + 0x18))(moby);
        if (ret != 0) {
            return ret;
        }
    }
    p1 = moby->parent;
    if (p1 != NULL) {
        p2 = p1->parent;
        if (p2 != NULL) {
            p3 = p2->parent;
            if (p3 != NULL) {
                p4 = p3->parent;
                if (p4 != NULL) {
                    p5 = p4->parent;
                    if (p5 != NULL) {
                        p6 = p5->parent;
                        if (p6 != NULL) {
                            p7 = p6->parent;
                            if (p7 != NULL) {
                                top = p7->parent;
                                if (top == NULL) {
                                    top = p7;
                                }
                            } else {
                                top = p6;
                            }
                        } else {
                            top = p5;
                        }
                    } else {
                        top = p4;
                    }
                } else {
                    top = p3;
                }
            } else {
                top = p2;
            }
        } else {
            top = p1;
        }
    } else {
        top = moby;
    }
    h = moby_get_class_table(top);
    if (h != NULL) {
        ret = (*(s32 (**)(Moby *))(h + 4))(top);
    }
    return ret;
}
