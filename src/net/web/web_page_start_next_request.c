/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef enum { KIND_NONE, KIND_FIRST } Kind;
typedef enum { MODE_NONE } Mode;

typedef struct {
    char name[0x101];
    s32 f104;
    Kind f108;
    s32 f10C;
    s32 f110;
    u16 f114;
    u16 f116;
    Kind f118;
    Mode f11C;
    s32 f120;
    char f124[0x100];
    char f224[0x20];
    char f244[0x20];
    s32 *table;
} Request;

typedef struct {
    Request items[11];
    s32 count;
    s8 used[11];
    u8 pad1A88[0x1A9C - 0x1A88];
} Queue;

typedef struct {
    Request items[2];
    s32 count;
    s8 used[2];
} Pending;

typedef struct {
    void *key;
    void *value;
} Pair;

typedef struct {
    Pair pairs[128];
    s32 count;
} Pool;

typedef struct {
    char *host;
    char *path;
    u16 *port;
    char *rest;
    s32 size;
} Parts;

typedef struct {
    char *host;
    char *path;
    s32 port;
    char *rest;
    Pool *pool;
    s32 kind;
    char *version;
    s32 f1C;
} WebRequestInfo;

typedef struct {
    Queue first;
    Queue second;
    Pending pending;
    u8 pad3A10[0x3A44 - 0x3A10];
    char host[0x10];
    u16 port;
    char path[0x5B20 - 0x3A56];
    void *f5B20;
    u8 f5B24[0x6364 - 0x5B24];
    s32 f6364;
    u8 pad6368[4];
    s32 f636C;
} Client;

extern void string_pair_list_init(Pool *);
extern void web_request_construct(Request *);
extern void *libc_memset(void *, s32, s32);
extern char *web_request_get_url(Request *);
extern void url_parse_address(char *, Parts *);
extern char *libc_strstr(char *, char *);
extern s32 web_request_get_kind(Request *);
extern void *web_get_manager(void);
extern void web_manager_get_credentials(void *, void **, void **, s32 *, void **);
extern s32 libc_sprintf(char *, const char *, ...);
extern void string_pair_list_add(Pool *, void *, void *, void *);
extern void *web_request_get_user_name_field(Request *);
extern void *web_request_get_account_id_field(Request *);
extern void *urischeme_mgr_get_instance(void);
extern void *urischeme_mgr_start_request(void *, WebRequestInfo *, void *, Client *);
extern s32 web_request_get_callback(Request *);
extern s32 web_request_get_skip_pending(Request *);
extern void web_request_destruct(Request *, s32);
extern void string_pair_list_destroy(Pool *, s32);
extern s32 web_request_vtable[];
extern char str_cpage_cpp[];
extern char str_get[];
extern char str_svml_3[];
extern char str_jsp[];
extern char str_demo_xml[];
extern char str_amx[];
extern char web_tm2_file_extension[];
extern char web_request_number_format[];

/* Gives a request its table. */
static inline void set_table(Request *request, s32 *table) {
    request->table = table;
}

/* Copies a request over another one, which keeps its own table. */
static inline void assign_request(Request *to, Request *from, s32 **table) {
    table[0] = to->table;
    *to = *from;
    to->table = table[0];
}

/* Changes a counter. */
static inline void add_to(s32 *count, s32 change) {
    *count += change;
}

/* Takes the first request out of a queue. */
static inline void take_request(Queue *queue, Request *out, s32 **table) {
    s32 i;

    for (i = 0; i < 11; i++) {
        if (queue->used[i]) {
            assign_request(out, &queue->items[i], table);
            libc_memset(&queue->items[i], 0, sizeof(Request));
            queue->used[i] = 0;
            add_to(&queue->count, -1);
            break;
        }
    }
}

/* Puts a request into the first free place of the pending ones. */
static inline void add_pending(Pending *pending, Request *request, s32 **table) {
    Request *place;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (!pending->used[i]) {
            place = &pending->items[i];
            table[0] = place->table;
            *place = *request;
            set_table(&pending->items[i], table[0]);
            pending->used[i] = 1;
            add_to(&pending->count, 1);
            break;
        }
    }
}

/* Copies last + 1 characters. */
static inline void copy_text(char *to, s32 last, char *from) {
    do {
        *to++ = *from++;
    } while (--last != -1);
}

/* Makes a new request that is a copy of another one. */
static inline void copy_request(Request *to, Request *from) {
    to->table = web_request_vtable;
    copy_text(to->name, 0x100, from->name);
    to->f104 = from->f104;
    to->f108 = from->f108;
    to->f10C = from->f10C;
    to->f110 = from->f110;
    to->f114 = from->f114;
    to->f116 = from->f116;
    to->f118 = from->f118;
    to->f11C = from->f11C;
    to->f120 = from->f120;
    copy_text(to->f124, 0xFF, from->f124);
    copy_text(to->f224, 0x1F, from->f224);
    copy_text(to->f244, 0x1F, from->f244);
}

/* Takes the next request of a queue, splits its address, starts it and returns the kind of the page it asks for.
   table has room for three words on the disc; only the first is used. */
s32 web_page_start_next_request(Client *client, s32 mode) {
    char text[0x400];
    Pool pool;
    Request storage;
    Request *request;
    s32 *table[3];
    s32 result;

    string_pair_list_init(&pool);
    request = &storage;
    web_request_construct(request);
    switch (mode) {
    case 0:
        assert_fail(str_cpage_cpp, 0x7C7);
        break;
    case 1:
        take_request(&client->first, request, table);
        break;
    case 2:
        take_request(&client->second, request, table);
        break;
    case 3:
        assert_fail(str_cpage_cpp, 0x7D0);
        break;
    case 0x7FFFFFFF:
        assert_fail(str_cpage_cpp, 0x7D3);
        break;
    }
    {
        char rest[0x101];
        Parts parts;
        Parts *split = &parts;

        split->host = client->host;
        split->path = client->path;
        split->port = &client->port;
        split->rest = rest;
        split->size = sizeof(rest);
        url_parse_address(web_request_get_url(request), split);
        if (libc_strstr(web_request_get_url(request), str_svml_3))
            result = 1;
        else if (libc_strstr(web_request_get_url(request), str_jsp) || libc_strstr(str_demo_xml, web_request_get_url(request)))
            result = 2;
        else if (libc_strstr(web_request_get_url(request), str_amx))
            result = 4;
        else if (libc_strstr(web_request_get_url(request), web_tm2_file_extension))
            result = 5;
        else
            result = 0;
        if (web_request_get_kind(request) == 1) {
            struct {
                void *a;
                void *b;
                s32 number;
                u8 padC[4];
                char digits[0x10];
                void *more;
            } found;

            web_manager_get_credentials(web_get_manager(), &found.a, &found.b, &found.number, &found.more);
            libc_sprintf(found.digits, web_request_number_format, found.number);
            string_pair_list_add(&pool, web_request_get_user_name_field(request), found.a, NULL);
            string_pair_list_add(&pool, web_request_get_account_id_field(request), found.digits, NULL);
        } else {
            libc_memset(text, 0, sizeof(text));
        }
        {
            WebRequestInfo info;

            info.host = client->host;
            info.path = client->path;
            info.port = client->port;
            info.rest = rest;
            info.pool = &pool;
            info.kind = web_request_get_kind(request);
            info.version = str_get;
            info.f1C = 0;
            if (client->f5B20 != NULL)
                assert_fail(str_cpage_cpp, 0x811);
            client->f5B20 = urischeme_mgr_start_request(urischeme_mgr_get_instance(), &info, client->f5B24, client);
            if (client->f5B20 != NULL) {
                client->f6364 = client->f636C = web_request_get_callback(request);
                if (web_request_get_skip_pending(request) == 0) {
                    Request copy;
                    Request *added = &copy;
                    Pending *pending = &client->pending;

                    copy_request(added, request);
                    add_pending(pending, &copy, table);
                    web_request_destruct(&copy, 2);
                }
            }
        }
    }
    web_request_destruct(request, 2);
    string_pair_list_destroy(&pool, 2);
    return result;
}
