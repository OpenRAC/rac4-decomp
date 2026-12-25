/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* PAL near miss. BYTES 9/712 (3 words differ).
 * Check: python3 tools/check_func.py --version pal func_01EE5CF0 nonmatching/pal/net/func_01EE5CF0.c --diff */
#include "common.h"

typedef struct { u8 bytes[0x268]; } Entry;

typedef struct {
    Entry entries[11];
    s32 count;
    u8 slots[0x20];
} EntryList;

typedef struct {
    Entry entries[2];
    s32 count;
    u8 slots[0x20];
} ShortList;

typedef struct {
    void *document;
    void *connection;
    u8 data[0x400];
} Pending;

typedef struct {
    EntryList lists[2];
    ShortList current;
    u8 pad3A2C[0x3A2C - 0x3A2C];
    s32 owner;
    s32 active;
    void *alternateDocument;
    void *alternateConnection;
    u8 pad3A3C[0x3AD8 - 0x3A3C];
    u8 address[0x5AFC - 0x3AD8];
    u8 history[0x10];
    s32 f5B0C;
    s32 f5B10;
    s32 pad5B14;
    s32 f5B18;
    s32 f5B1C;
    void *transport;
    u8 arena[0x24];
    Pending pending[2];
    Pending *active0;
    Pending *active1;
} Page;

extern void func_01F075F4(Entry *);
extern void func_01EF0734(void *);
extern void *func_01EF0ADC(void *, s32);
extern s32 func_01EEE13C(void);
extern void func_01F0C410(void *, s32, s32);
extern void func_01EE7E60(Page *);
extern void func_01EE955C(Page *, s32);
extern void *func_0011A518(void *, s32, u32);
extern void *func_01EE34E0(void *);
extern void func_01F0C090(const char *, s32);
extern s32 func_01EE6B80(Page *, char *, void *, s32, s32, const char *);
extern void func_01EF0C54(void *);
extern const char D_0019B4E0[], D_0019B4F0[];

static __inline__ void construct(Entry *entry, s32 last)
{
    for (; last != -1; last--)
        func_01F075F4(entry++);
}

static __inline__ void clear_list(EntryList *list)
{
    s32 i;

    for (i = 0; i < 11; i++)
        func_0011A518(&list->entries[i], 0, sizeof(Entry));
    list->count = 0;
    func_0011A518(list->slots, 0, sizeof(list->slots));
}

static __inline__ void clear_short(ShortList *list)
{
    s32 i;

    for (i = 0; i < 2; i++)
        func_0011A518(&list->entries[i], 0, sizeof(Entry));
    list->count = 0;
    func_0011A518(list->slots, 0, sizeof(list->slots));
}

/* Set up a page: build its request lists, clear its state and open the first address. */
void func_01EE5CF0(Page *page, char *address, s32 owner)
{
    construct(page->lists[0].entries, 10);
    construct(page->lists[1].entries, 10);
    construct(page->current.entries, 1);
    func_01EF0734(page->address);
    func_01EF0ADC(page->history, 0);
    func_01F0C410(page->arena, func_01EEE13C(), 0xA000);
    page->transport = NULL;
    page->owner = owner;
    func_01EE7E60(page);
    page->f5B10 = 0;
    func_01EE955C(page, 0);
    page->active = 0;
    page->active1 = &page->pending[0];
    page->active0 = &page->pending[1];
    func_0011A518(page->pending[0].data, 0, 0x400);
    func_0011A518(page->active0->data, 0, 0x400);
    page->active1->document = NULL;
    page->active0->document = NULL;
    page->f5B18 = 0;
    page->f5B1C = 0;
    page->active1->connection = func_01EE34E0(page->active1);
    if (!page->active1->connection)
        func_01F0C090(D_0019B4E0, 0xCD);
    page->active0->connection = func_01EE34E0(page->active0);
    if (!page->active0->connection)
        func_01F0C090(D_0019B4E0, 0xD1);
    page->alternateConnection = func_01EE34E0(&page->alternateDocument);
    if (!page->alternateConnection)
        func_01F0C090(D_0019B4E0, 0xD5);
    clear_list(&page->lists[0]);
    clear_list(&page->lists[1]);
    clear_short(&page->current);
    if (!address || func_01EE6B80(page, address, NULL, 0, 1, D_0019B4F0)) {
        func_01EF0C54(page->history);
        page->f5B0C = 0;
    }
}
