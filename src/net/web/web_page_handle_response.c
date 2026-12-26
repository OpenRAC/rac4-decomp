/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"


extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void libc_strcat(u8 *, u8 *);
extern void libc_strcpy(void *, void *);
extern s32 libc_strlen(u8 *);
extern void assert_fail(const char *, s32);
extern u8 str_cpage_cpp[];
extern u8 str_server_error_text[];
extern s64 web_response_xml_declaration[];
extern u8 str_svml[];
extern u8 str_text_name_welcome_x_320_y[];
extern u8 web_response_text_attributes[];
extern u8 str_text_name_welcome_x_320_y_2[];
extern u8 str_triangle_to_go_back_text[];
extern u8 str_svml_2[];

/* Builds an HTML page reporting status `arg1` from a template and fixed strings, writes it to
   `out` and returns its length. */
s32 web_page_build_error_html(s32 arg0, s32 status, u8 *out, s32 length) {
    u8 line[0x80];
    s64 html[0x40];

    ((void (*)(s8 *, s8 *, ...))libc_sprintf)((s8 *)line, (s8 *)str_server_error_text, status);
    __builtin_memcpy(html, web_response_xml_declaration, 22);
    libc_strcat((u8 *)html, str_svml);
    libc_strcat((u8 *)html, str_text_name_welcome_x_320_y);
    libc_strcat((u8 *)html, web_response_text_attributes);
    libc_strcat((u8 *)html, line);
    libc_strcat((u8 *)html, str_text_name_welcome_x_320_y_2);
    libc_strcat((u8 *)html, web_response_text_attributes);
    libc_strcat((u8 *)html, str_triangle_to_go_back_text);
    libc_strcat((u8 *)html, str_svml_2);
    if ((u32)libc_strlen((u8 *)html) >= 0x200U) {
        assert_fail(str_cpage_cpp, 0x5BA);
    }
    libc_strcpy(out, html);
    return libc_strlen(out);
}

typedef struct {
    u8 pad000[0x264];
    void *f264;
} WebDownloadRecord;

typedef struct {
    WebDownloadRecord items[2];
    s32 count;
    s8 used[4];
} Queue;

typedef struct HttpConnection HttpConnection;

typedef struct {
    u8 pad00[0x18];
    void (*f18)(HttpConnection *, s32);
} ReplyMethods;

struct HttpConnection {
    ReplyMethods *methods;
};

typedef struct WebPage WebPage;
typedef void (*Handler)(s32, s32, s32, WebPage *, s32);

struct WebPage {
    u8 pad0000[0x3538];
    Queue queue;
    u8 pad3A10[0x3A3C - 0x3A10];
    s32 f3A3C;
    u32 f3A40;
    u8 pad3A44[0x5B10 - 0x3A44];
    s32 f5B10;
    u8 pad5B14[0x5B20 - 0x5B14];
    HttpConnection *f5B20;
    u8 f5B24[0x6360 - 0x5B24];
    Handler f6360;
    Handler f6364;
    s32 f6368;
    Handler f636C;
};


extern void libc_memset(void *, s32, s32);
extern void web_page_set_state(WebPage *, s32);
extern void web_set_error(s32);
extern void web_request_construct(void *);
extern void web_request_destruct(void *, s32);
extern void http_memory_sink_reset(void *);
extern s32 http_memory_sink_get_result(void *, s32 *, s32 *);
extern s32 http_memory_sink_get_status(void *);
extern s32 http_memory_sink_get_kind(void *);

/* Copies a message; the target keeps its own method table. */
static __inline__ void assign(WebDownloadRecord *to, const WebDownloadRecord *from) {
    struct { void *p; void *q; } saved;

    saved.p = to->f264;
    *to = *from;
    to->f264 = saved.p;
}

/* Takes the first message that waits in the queue. */
static __inline__ void take_message(Queue *queue, WebDownloadRecord *message) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (queue->used[i]) {
            s32 *count;

            assign(message, &queue->items[i]);
            libc_memset(&queue->items[i], 0, sizeof(WebDownloadRecord));
            queue->used[i] = 0;
            count = &queue->count;
            (*count)--;
            break;
        }
    }
}

/* Fetches the answer to the running request and hands it to the handler for its status; returns
   the status, or 0 if there is no answer. */
s32 web_page_handle_response(WebPage *session, s32 *data, s32 *length) {
    u32 status;

    if (!http_memory_sink_get_result(session->f5B24, data, length)) {
        web_set_error(0x1D);
        return 0;
    }
    session->f3A3C = http_memory_sink_get_status(session->f5B24);
    status = session->f3A40 = http_memory_sink_get_kind(session->f5B24);
    switch (status) {
    case 0:
        break;
    case 3: {
        s32 state = session->f5B10;

        if (state == 1) {
            s32 size = web_page_build_error_html((s32)session, session->f3A3C, (u8 *)*data, *length);

            session->f3A40 = state;
            *length = size;
        } else {
            if ((state >= 8 && state <= 10) || state == 6) {
                WebDownloadRecord message;

                web_request_construct(&message);
                take_message(&session->queue, &message);
                web_request_destruct(&message, 2);
            }
            break;
        }
    }
    case 1:
        if (session->f6360 == 0) {
            assert_fail(str_cpage_cpp, 0x88A);
        }
        session->f6360(session->f3A3C, *data, *length, session, 0);
        web_page_set_state(session, 2);
        break;
    case 2:
        if (session->f6364 == 0) {
            assert_fail(str_cpage_cpp, 0x8A3);
        }
        session->f6364(session->f3A3C, *data, *length, session, 0);
        http_memory_sink_reset(session->f5B24);
        web_page_set_state(session, 0);
        break;
    case 4:
    case 5:
        if (session->f636C == 0) {
            assert_fail(str_cpage_cpp, 0x8BA);
        }
        session->f636C(session->f3A3C, *data, *length, session, 0);
        break;
    case 8:
        assert_fail(str_cpage_cpp, 0x8C5);
        break;
    case (u32)-1:
        assert_fail(str_cpage_cpp, 0x8C9);
        break;
    default:
        assert_fail(str_cpage_cpp, 0x8CD);
        break;
    }
    if (session->f5B20 == 0) {
        assert_fail(str_cpage_cpp, 0x8D2);
    }
    if (session->f5B20 != 0) {
        session->f5B20->methods->f18(session->f5B20, 0);
        session->f5B20 = 0;
    }
    return session->f3A40;
}
