/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session[];

typedef struct MpWidget MpWidget;

typedef struct {
    u8 pad00[0xE8];
    s32 (*set_text)(MpWidget *, const void *);
    u8 padEC[4];
    void (*fF0)(MpWidget *, const void *);
} MpWidgetVtable;

struct MpWidget {
    u8 pad00[0x58];
    MpWidgetVtable *vtable;
};

typedef struct {
    u8 pad00[0xB8];
    MpWidget *text_widget;
    u8 padBC[0x260 - 0xBC];
    u8 request_pending;
    u8 pad261[3];
    s32 shown_revision;
    s32 f268;
    u8 pad26C[4];
    u8 f270;
} MpNewsScreen;

typedef struct {
    u8 pad00[4];
    s32 count;
    u8 pad08[4];
} NewsList;

typedef struct {
    u8 pad00[0x2F89];
    u8 f2F89;
    u8 pad2F8A[6];
    s32 revision;
    s32 list_index;
    u8 pad2F98[4];
    NewsList lists[2];
} NewsState;

extern s32 mp_news_request(u8 *, s32);
extern u8 *mp_news_build_text(u8 *);
extern s32 func_L00_005C9F50(s32);

/* Refresh the list widget after a new list becomes available. */
void mp_news_screen_refresh(MpNewsScreen *menu)
{
    NewsState *state = *(NewsState **)((u8 *)mp_session[0] + 0x68);
    s32 index = state->list_index;
    NewsList *heap = NULL;

    if (index >= 0) {
        heap = &state->lists[index];
    }
    if (menu->request_pending != 0 && state->f2F89 == 0) {
        mp_news_request((u8 *)state, 1);
        menu->request_pending = 0;
    }
    if (menu->f270 != 0) {
        u8 pending = state->f2F89;

        if (pending == 0) {
            menu->f270 = pending;
        }
    }
    if (state->f2F89 == 0) {
        s32 generation = state->revision;

        if (menu->shown_revision != generation && heap != NULL) {
            MpWidget *widget;
            s32 count;

            menu->shown_revision = generation;
            count = heap->count;
            menu->f268 = count;
            if (count > 64) {
                menu->f268 = 64;
            }
            widget = menu->text_widget;
            widget->vtable->set_text(widget, NULL);
            if (menu->f268 == 0) {
                MpWidgetVtable *methods = menu->text_widget->vtable;
                const void *text = (const void *)func_L00_005C9F50(0x2ED7);

                methods->set_text(menu->text_widget, text);
            } else {
                u8 *result = mp_news_build_text((u8 *)state);

                widget = menu->text_widget;
                widget->vtable->fF0(widget, result);
            }
            menu->f268 = 0;
        }
    }
}
