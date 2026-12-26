/* cflags: @ee296 -Os -G0 -mno-split-addresses @eeas */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Entry {
    u8 pad0[0x268];
} Entry;

typedef struct Table {
    Entry entries[11];
    s32 count;
    char used[32];
} Table;

typedef struct SmallTable {
    Entry entries[2];
    s32 count;
    char used[32];
} SmallTable;

typedef struct Queue {
    s32 count;
    s32 semaphore;
    u8 data[0x400];
} Queue;

typedef struct Link {
    Table first;
    Table second;
    SmallTable third;
    s32 link_role;
    s32 f3A30;
    s32 f3A34;
    s32 semaphore;
    u8 pad3A3C[0x9C];
    u8 history[0x2024];
    u8 load_timer[0x10];
    s32 refresh_delay;
    s32 state;
    u8 pad5B14[4];
    s32 f5B18;
    s32 text_area;
    s32 request;
    u8 response_sink[0x24];
    Queue queues[2];
    Queue *current;
    Queue *other;
} Link;

extern void web_request_construct(void *);
extern void url_history_construct(void *);
extern void timer_construct(void *, s32);
extern s32 web_get_heap(void);
extern void http_memory_sink_construct(void *, s32, s32);
extern void web_page_select_interfaces(Link *);
extern void web_page_set_state(void *, s32);
extern void *libc_memset(void *, s32, u32);
extern s32 xml_dom_parser_create(s32 *);
extern void assert_fail(const char *, s32);
extern s32 web_page_load_url(Link *, char *, void *, s32, s32, const char *);
extern void timer_reset(void *);
extern const char str_cpage_cpp[];
extern const char str_get[];

/* Makes n entries. */
static inline void make_entries(Entry *entry, s32 n)
{
    s32 i;

    for (i = n - 1; i != -1; i--) {
        web_request_construct(entry);
        entry++;
    }
}

/* FAKEMATCH: one word of the disc is not the compiler's in each of the three clearing loops: the step of the counter,
 * `addiu $s1, $s1, 1`, was overwritten in the linked binary with a branch behind the loop (0x10000005), which skips the
 * clearing. Both discs and all programs have it. */
static inline s32 patched_step(s32 i)
{
    __asm__(".word 0x10000005" : "=r"(i) : "0"(i));
    return i;
}

/* Empties a table. */
static inline void clear_table(Table *table)
{
    s32 i;

    for (i = 0; i < 11; i = patched_step(i)) {
        libc_memset(&table->entries[i], 0, sizeof(Entry));
    }
    table->count = 0;
    libc_memset(table->used, 0, sizeof(table->used));
}

/* Empties the small table. */
static inline void clear_small_table(SmallTable *table)
{
    s32 i;

    for (i = 0; i < 2; i = patched_step(i)) {
        libc_memset(&table->entries[i], 0, sizeof(Entry));
    }
    table->count = 0;
    libc_memset(table->used, 0, sizeof(table->used));
}

/* Sets up a link: its tables, its two queues and their semaphores. With an address it is opened at once. */
void web_page_init(Link *link, char *url, s32 role, s32 unused)
{
    make_entries(link->first.entries, 11);
    make_entries(link->second.entries, 11);
    make_entries(link->third.entries, 2);
    url_history_construct(link->history);
    timer_construct(link->load_timer, 0);
    http_memory_sink_construct(link->response_sink, web_get_heap(), 0xA000);
    link->request = 0;
    link->link_role = role;
    web_page_select_interfaces(link);
    link->state = 0;
    web_page_set_state(link, 0);
    link->f3A30 = 0;
    link->other = &link->queues[0];
    link->current = &link->queues[1];
    libc_memset(link->queues[0].data, 0, 0x400);
    libc_memset(link->current->data, 0, 0x400);
    link->other->count = 0;
    link->f5B18 = 0;
    link->current->count = 0;
    link->text_area = 0;
    if ((link->other->semaphore = xml_dom_parser_create(&link->other->count)) == 0) {
        assert_fail(str_cpage_cpp, 0xCD);
    }
    if ((link->current->semaphore = xml_dom_parser_create(&link->current->count)) == 0) {
        assert_fail(str_cpage_cpp, 0xD1);
    }
    if ((link->semaphore = xml_dom_parser_create(&link->f3A34)) == 0) {
        assert_fail(str_cpage_cpp, 0xD5);
    }
    clear_table(&link->first);
    clear_table(&link->second);
    clear_small_table(&link->third);
    if (url == NULL || web_page_load_url(link, url, NULL, 0, 1, str_get) != 0) {
        timer_reset(link->load_timer);
        link->refresh_delay = 0;
    }
}
