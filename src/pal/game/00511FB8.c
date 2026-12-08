#include "common.h"

typedef struct Moby Moby;
struct Moby {
    u8 pad0[0xB8];
    Moby *fB8;
};

/* Returns the handler record of an object; slot 0x4 and slot 0x18 hold functions taking the object. */
extern u8 *func_00489750(Moby *);

/* Asks arg0's handler (slot 0x18); if it declines, walks up to eight levels of the 0xB8 parent chain and returns the topmost one's slot 0x4 result */
s32 func_00511FB8(Moby *arg0) {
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
    if (func_00489750(arg0) != NULL) {
        ret = (*(s32 (**)(Moby *))(func_00489750(arg0) + 0x18))(arg0);
        if (ret != 0) {
            return ret;
        }
    }
    p1 = arg0->fB8;
    if (p1 != NULL) {
        p2 = p1->fB8;
        if (p2 != NULL) {
            p3 = p2->fB8;
            if (p3 != NULL) {
                p4 = p3->fB8;
                if (p4 != NULL) {
                    p5 = p4->fB8;
                    if (p5 != NULL) {
                        p6 = p5->fB8;
                        if (p6 != NULL) {
                            p7 = p6->fB8;
                            if (p7 != NULL) {
                                top = p7->fB8;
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
        top = arg0;
    }
    h = func_00489750(top);
    if (h != NULL) {
        ret = (*(s32 (**)(Moby *))(h + 4))(top);
    }
    return ret;
}
