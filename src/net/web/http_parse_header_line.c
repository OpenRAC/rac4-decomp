/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x30];
    s32 content_length;
    char redirect_path[0x104];
    s32 heap;
    u8 pad13C[0x8570];
    u8 redirect_fields[0x404];
    s32 has_long_redirect;
    s32 redirect_has_fields;
} Request;

extern const char str_chttp_cpp[];
extern const char str_set_cookie[];
extern const char str_content_length[];
extern const char str_location[];
extern const char http_query_mark[];
extern const char http_scheme_slashes[];
extern const char http_path_slash[];
extern const char http_query_separator[];
extern const char str_content_type[];
extern const char str_svml_4[];
extern const char str_xml[];
extern const char str_html[];
extern const char str_gif[];
extern const char http_tm2_content_type[];
extern const char str_amx_2[];
extern const char str_octet_stream[];

extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);
extern char *libc_strchr(const char *, s32);
extern s32 libc_strlen(const char *);
extern s32 libc_strncmp(const char *, const char *, u32);
extern char *libc_strncpy(char *, const char *, u32);
extern char *libc_strstr(const char *, const char *);
extern long libc_strtol(const char *, char **, s32);
extern s32 is_whitespace(s32);
extern void *cookie_jar_get_instance(s32);
extern s32 cookie_jar_parse_header(void *, char *);
extern void string_pair_list_add(void *, char *, char *, s32);
extern s32 string_pair_list_has_entries(void *);
extern void url_decode_string(char *);
extern void assert_fail(const char *, s32);

/* Reads one header line of an HTTP answer at the cursor (cookie, length, new address with its fields, type of the content) and
 * moves the cursor behind it. Returns 0 at the empty line and on an error. The do/while (0) around one store of the cursor is
 * what gives the disc's order of the load and the constant behind it. */
s32 http_parse_header_line(Request *request, char **cursor, s32 *kind) {
    char *line = *cursor;
    char *end;

    if (*line == '\r' || *line == '\n') {
        do {
            ++*cursor;
        } while (**cursor == '\r' || **cursor == '\n');
        return 0;
    }
    if (libc_strncmp(line, str_set_cookie, 10) == 0) {
        void *owner = cookie_jar_get_instance(request->heap);

        if (owner == NULL || cookie_jar_parse_header(owner, *cursor) == 0) {
            assert_fail(str_chttp_cpp, 0x388);
            return 0;
        }
    } else if (libc_strncmp(*cursor, str_content_length, 14) == 0) {
        *cursor += 15;
        request->content_length = libc_strtol(*cursor, cursor, 10);
    } else if (libc_strncmp(*cursor, str_location, 9) == 0) {
        char *scan;
        char *address;

        *cursor = libc_strchr(*cursor, '/');
        if (*cursor == NULL) {
            assert_fail(str_chttp_cpp, 0x396);
        }
        *cursor += 2;
        *cursor = libc_strchr(*cursor, '/');
        if (*cursor == NULL) {
            assert_fail(str_chttp_cpp, 0x39A);
        }
        scan = *cursor;
        while (*scan != 0 && !is_whitespace(*scan)) {
            scan++;
        }
        address = request->redirect_path;
        libc_memset(address, 0, 0x101);
        if (scan - *cursor >= 200) {
            request->has_long_redirect = 1;
            if (string_pair_list_has_entries(request->redirect_fields)) {
                assert_fail(str_chttp_cpp, 0x3AE);
            }
            *cursor = libc_strstr(*cursor, http_query_mark);
            while (1) {
                char name[0x20];
                char value[0x3000];
                char *next;

                if (*cursor == NULL) {
                    goto done;
                }
                next = *cursor;
                libc_memset(name, 0, sizeof(name));
                libc_memset(value, 0, sizeof(value));
                do {
                    next++;
                } while (*next != '=');
                ++*cursor;
                if (next - *cursor >= 0x20) {
                    assert_fail(str_chttp_cpp, 0x3C8);
                }
                libc_memcpy(name, *cursor, next - *cursor);
                next++;
                do {
                    *cursor = next;
                } while (0);
                if (*next == '&') {
                    value[0] = 0;
                } else {
                    do {
                        next++;
                    } while (*next != '&' && *next != '\r');
                    if (next - *cursor >= 0x3000) {
                        assert_fail(str_chttp_cpp, 0x3E0);
                    }
                    libc_memcpy(value, *cursor, next - *cursor);
                }
                url_decode_string(name);
                url_decode_string(value);
                string_pair_list_add(request->redirect_fields, name, value, 0);
                if (*next == '\r') {
                    char *text;
                    char *mark;

                    *cursor = libc_strchr(line, '\n') + 1;
                    text = libc_strstr(libc_strstr(line + 9, http_scheme_slashes) + 2, http_path_slash);
                    mark = libc_strchr(text, '?');
                    *mark = 0;
                    libc_strncpy(address, text, libc_strlen(text));
                    *mark = '?';
                    request->redirect_has_fields = 1;
                    return 1;
                }
                *cursor = libc_strstr(*cursor, http_query_separator);
            }
        } else {
            libc_strncpy(address, *cursor, scan - *cursor);
        }
    } else if (libc_strncmp(*cursor, str_content_type, 13) == 0) {
        char *name = *cursor + 14;

        if (libc_strncmp(name, str_svml_4, 9) == 0) {
            *kind = 1;
        } else if (libc_strncmp(name, str_xml, 8) == 0) {
            *kind = 2;
        } else if (libc_strncmp(name, str_html, 9) == 0) {
            *kind = 3;
        } else if (libc_strncmp(name, str_gif, 9) == 0 || libc_strncmp(name, http_tm2_content_type, 9) == 0) {
            *kind = 5;
        } else if (libc_strncmp(name, str_amx_2, 15) == 0) {
            *kind = 4;
        } else if (libc_strncmp(name, str_octet_stream, 24) == 0) {
            *kind = 6;
        } else {
            *kind = 7;
        }
    }
done:
    end = libc_strchr(*cursor, '\n');
    if (end != NULL) {
        *cursor = end + 1;
        return 1;
    }
    assert_fail(str_chttp_cpp, 0x43F);
    return 0;
}
