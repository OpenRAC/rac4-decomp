#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct GuiPage GuiPage;
struct GuiPage {
    s32 f0;
    s32 f4;
    f32 f8;
    f32 fC;
    s32 f10;
    s32 f14;
    s32 f18[16];
    s32 f58[34];
    s32 fE0[59];
    s32 f1CC;
    s32 f1D0[2049];
    s32 f21D4;
    s32 f21D8[97];
    s32 f235C;
    s32 f2360[199];
};

extern GuiPage gui_pages[];
extern s32 gui_element_table_construct(s32 a0);
extern s32 func_005009F0(s32 arg0);
extern void *gui_event_queue_construct(GuiPage *arg0);

s32 gui_pages_constructed = 0;

/* Returns page instance arg0 of the five static pages, constructing all of them on the first
   call. */
s32 gui_page_get(s32 index) {
    if (gui_pages_constructed == 0) {
        GuiPage *p = &gui_pages[0];
        s32 i;

        for (i = 4; i != -1; i--) {
            p->f0 = 0;
            p->f4 = 0;
            p->f8 = 1.0f;
            p->fC = 1.0f;
            p->f10 = 0;
            p->f14 = 0;
            {
                s32 *q = &p->f58[0];
                s32 j = 34;

                do {
                    *q = 0;
                    q++;
                    j--;
                } while (j != -1);
            }
            gui_element_table_construct((s32)&p->f1CC);
            func_005009F0((s32)&p->f21D4);
            gui_event_queue_construct((GuiPage *)&p->f235C);
            p++;
        }
        gui_pages_constructed = 1;
    }
    return (index * 0x267C) + (s32)&gui_pages[0];
}
