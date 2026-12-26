#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    char pad0[0x34];
    void (*getPosition)(void *, f32 *, f32 *);
} Methods;
typedef struct {
    char pad0[0x58];
    Methods *methods;
} Widget;
typedef struct {
    char pad0[0xB0];
    Widget *items[53];
    char pad184[0x230 - 0xB0 - 53 * 4];
    s32 focus;
} Screen;

extern s32 mp_screen_set_selection(Screen *, s32, s32);

/* Moves the focus to the nearest key in the requested direction, wrapping round when there is none. */
void mp_keyboard_move_focus(Screen *screen, s32 dx, s32 dy) {
    f32 focusX, focusY, x, y, x2, y2;
    f32 ddx, ddy;
    f32 ddx2, ddy2;
    f32 bestX, bestY;
    s32 nearest, i;
    Widget **items;

    if ((u32)screen->focus >= 53) {
        mp_screen_set_selection(screen, 6, 0);
        return;
    }
    if (screen->focus == 0x10 && dx < 0) {
        mp_screen_set_selection(screen, 0x1A, 0);
        return;
    }
    nearest = screen->focus;
    items = screen->items;

    screen->items[nearest]->methods->getPosition(screen->items[nearest], &focusX, &focusY);
    bestY = 1.0f;
    bestX = 1.0f;
    for (i = 0; i < 53; i++) {
        if (i == screen->focus) {
            continue;
        }
        items[i]->methods->getPosition(items[i], &x, &y);
        ddx = x - focusX;
        ddy = y - focusY;
        if (dx < 0) {
            if (ddy < 0.0f && -ddy <= bestY) {
                if ((fabs_asm(ddx) < bestX || -ddy < bestY) && fabs_asm(ddx) < fabs_asm(ddy)) {
                    bestX = fabs_asm(ddx);
                    bestY = -ddy;
                    nearest = i;
                }
            }
        } else if (dx > 0) {
            if (0.0f < ddy && ddy <= bestY) {
                if ((fabs_asm(ddx) < bestX || ddy < bestY) && fabs_asm(ddx) < fabs_asm(ddy)) {
                    bestX = fabs_asm(ddx);
                    bestY = ddy;
                    nearest = i;
                }
            }
        } else if (dy < 0) {
            if (-ddx < bestX && ddx < 0.0f && fabs_asm(ddy) < fabs_asm(ddx) && fabs_asm(ddy) < 0.001f) {
                bestX = -ddx;
                bestY = ddy;
                nearest = i;
            }
        } else if (dy > 0) {
            if (ddx < bestX && 0.0f < ddx && fabs_asm(ddy) < fabs_asm(ddx) && fabs_asm(ddy) < 0.001f) {
                bestX = ddx;
                bestY = ddy;
                nearest = i;
            }
        }
    }
    if (nearest == screen->focus) {
        bestY = 0.0f;
        bestX = 0.0f;
        for (i = 0; i < 53; i++) {
            if (i == screen->focus) {
                continue;
            }
            screen->items[i]->methods->getPosition(screen->items[i], &x2, &y2);
            ddx2 = x2 - focusX;
            ddy2 = y2 - focusY;
            if (dx < 0) {
                if (bestY <= ddy2) {
                    if (fabs_asm(ddx2) < bestX || bestY < ddy2) {
                        bestX = fabs_asm(ddx2);
                        bestY = ddy2;
                        nearest = i;
                    }
                }
            } else if (dx > 0) {
                ddy2 = -ddy2;
                if (bestY <= ddy2) {
                    if (fabs_asm(ddx2) < bestX || bestY < ddy2) {
                        bestX = fabs_asm(ddx2);
                        bestY = ddy2;
                        nearest = i;
                    }
                }
            } else {
                if (dy < 0) {
                    if (bestX < ddx2 && __builtin_fabsf(ddy2) < 0.001f) {
                        bestX = ddx2;
                        bestY = ddy2;
                        nearest = i;
                    }
                } else if (dy > 0) {
                    if (bestX < -ddx2 && __builtin_fabsf(ddy2) < 0.001f) {
                        bestX = -ddx2;
                        bestY = ddy2;
                        nearest = i;
                    }
                }
            }
        }
    }
    mp_screen_set_selection(screen, nearest, 0);
}
