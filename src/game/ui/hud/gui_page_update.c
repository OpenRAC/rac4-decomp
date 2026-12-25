#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct GuiEvent {
    s32 target;
    u32 flags;
    s32 value;
} GuiEvent;

typedef struct GuiElement GuiElement;

typedef struct Methods {
    u8 pad0[0x18];
    s32 (*update)(GuiElement *, void *);
    u8 pad1C[4];
    s32 (*handle)(GuiElement *, GuiEvent *);
} Methods;

struct GuiElement {
    u8 pad0[8];
    Methods *methods;
    s32 flags;
};

typedef struct GuiEventQueue {
    s32 f0;
    s32 read;
    s32 count;
    s32 left;
    GuiEvent events[64];
} GuiEventQueue;

typedef struct GuiPage {
    u8 pad0[0x18];
    s32 timeline_ids[16];
    GuiElement *elements[0x23];
    void *screens[16];
    void *pending[16];
    u8 pad164[0x1B4 - 0x164];
    u8 close_requested[16];
    s32 current_place;
    u8 pad1C8[0x235C - 0x1C8];
    GuiEventQueue queue;
} GuiPage;

typedef struct Manager {
    s32 f0;
    char *table;
} Manager;

extern Manager gui_manager[];

extern void gui_timeline_update(void *, u32);
extern s32 func_004FF8E0(GuiPage **);
extern s32 func_004FF900(GuiPage **);
extern s32 func_004FFD60(GuiPage **, u32);
extern GuiElement *func_005005E8(GuiPage **, s32);
extern void *func_00500608(void *, s32);
extern GuiElement *func_00500AA0(GuiElement *);
extern Manager *func_005010E0(void);
extern s32 func_005014A0(void *);
extern void func_005014A8(void *, s32);
extern void func_005014D0(void *);
extern void func_005014F8(void *);
extern void func_00501520(void *);
extern s32 func_00502940(s32, s32, s32, s32, s32, u32);
extern GuiEvent *func_00503B70(GuiEvent *);
extern s32 gui_event_queue_pop(GuiEventQueue *, GuiEvent *);

static __inline__ Manager *manager(void) {
    Manager *p = gui_manager;

    if (p->table) {
        return p;
    }
    return func_005010E0();
}

/* Whether an event is of a kind. */
static __inline__ u32 has(GuiEvent *event, u32 kind) {
    return (event->flags & kind) & 0xFFFF0000;
}

/* The timer with a number, in the table of the manager's current page. */
static __inline__ void *find_timer(s32 id) {
    Manager *p = manager();
    char *state = p->table;
    void *table = NULL;

    if (state) {
        table = *(void **)((u32)state + ((u32)*(s32 *)(state + 0x14) << 2));
    }
    return func_00500608(table, id);
}

/* Whether an element takes events. */
static __inline__ s64 listens(GuiElement *element) {
    u64 flags = element->flags;

    return (flags >> 1) & 1;
}

/* The place of an element in a page. */
static __inline__ GuiElement **slot_of(GuiPage **page, u32 i) {
    s32 *q = (s32 *)((u8 *)(i * 4) + (s32)*page);

    q += 0x16;
    return (GuiElement **)q;
}

/* Hands an event to an element. */
static __inline__ void send(GuiElement *element, GuiEvent *event) {
    element->methods->handle(element, event);
}

static __inline__ u32 test(GuiElement *element, u32 mask) {
    return element->flags & mask;
}

/* Updates an element that is on and not frozen. */
static __inline__ void refresh(GuiElement *element, void *data) {
    u32 on = test(element, 1);
    u32 frozen = test(element, 0x10000);

    if (on && !frozen) {
        element->methods->update(element, data);
    }
}

/* Updates a page: closes, starts and runs the screens of its 16 places, advances its timelines,
   delivers the queued events and updates the visible, unfrozen root elements. */
void gui_page_update(GuiPage **page) {
    s32 i;
    s32 k;
    GuiEventQueue *queue;

    for (i = 0; i < 16; i++) {
        (*page)->current_place = i;
        if ((*page)->screens[i] != 0 && func_005014A0((*page)->screens[i]) == 0) {
            func_005014F8((*page)->screens[i]);
            (*page)->screens[i] = 0;
        }
        if ((*page)->pending[i] != 0 || (*page)->close_requested[i] != 0) {
            if ((*page)->screens[i] == 0) {
                if ((*page)->close_requested[i] != 0) {
                    (*page)->pending[i] = 0;
                    (*page)->close_requested[i] = 0;
                } else {
                    (*page)->screens[i] = (*page)->pending[i];
                    func_005014D0((*page)->screens[i]);
                    func_005014A8((*page)->screens[i], 1);
                    (*page)->pending[i] = 0;
                }
            }
        }
        if ((*page)->screens[i] != 0 && func_005014A0((*page)->screens[i]) == 1) {
            func_00501520((*page)->screens[i]);
        }
    }
    (*page)->current_place = -1;
    for (i = 0; i < 16; i++) {
        s32 id = (*page)->timeline_ids[i];

        if (id != 0) {
            void *timer = find_timer(id);

            if (timer != 0) {
                gui_timeline_update(timer, 1);
            }
        }
    }
    queue = &(*page)->queue;
    queue->left = queue->count;
    while (queue->left != 0) {
        GuiEvent event;

        func_00503B70(&event);
        gui_event_queue_pop(queue, &event);
        if (has(&event, 0x20000)) {
            if ((event.flags & 0xFFFF) == 0x6F) {
                func_004FFD60(page, func_004FF900(page));
                func_00502940(func_004FF8E0(page), func_004FF900(page), event.value, 1, 1, 0xFF000000);
            }
        } else if (has(&event, 0x10000)) {
            s32 j;

            for (j = 0; j < 0x23; j++) {
                if (*slot_of(page, j) != 0 && listens(*slot_of(page, j))) {
                    send(*slot_of(page, j), &event);
                }
            }
        } else {
            GuiElement *element = func_005005E8(page, event.target);

            if (element != 0) {
                element = func_00500AA0(element);
                if (element != 0) {
                    element->methods->handle(element, &event);
                }
            }
        }
    }
    for (k = 0; k < 0x23; k++) {
        if (*slot_of(page, k) != 0) {
            refresh(*slot_of(page, k), *page);
        }
    }
}
