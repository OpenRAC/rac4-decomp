/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    u8 pad0[0x30];
    s32 f30;
    char f34[0x104];
    s32 f138;
    u8 pad13C[0x8570];
    u8 f86AC[0x404];
    s32 f8AB0;
    s32 f8AB4;
} Request;

extern const char D_0019B870[];
extern const char D_0019BA38[];
extern const char D_0019BA48[];
extern const char D_0019BA58[];
extern const char D_0019BA68[];
extern const char D_0019BA70[];
extern const char D_0019BA78[];
extern const char D_0019BA80[];
extern const char D_0019BA88[];
extern const char D_0019BA98[];
extern const char D_0019BAA8[];
extern const char D_0019BAB8[];
extern const char D_0019BAC8[];
extern const char D_0019BAD8[];
extern const char D_0019BAE8[];
extern const char D_0019BAF8[];

extern void *func_0011A370(void *, const void *, u32);
extern void *func_0011A518(void *, s32, u32);
extern char *func_0011A700(const char *, s32);
extern s32 func_0011AB04(const char *);
extern s32 func_0011AE00(const char *, const char *, u32);
extern char *func_0011AFC8(char *, const char *, u32);
extern char *func_00122160(const char *, const char *);
extern long func_00126718(const char *, char **, s32);
extern s32 func_01EEE07C(s32);
extern void *func_01EEFEB8(s32);
extern s32 func_01EF0284(void *, char *);
extern void func_01EF235C(void *, char *, char *, s32);
extern s32 func_01EF2618(void *);
extern void func_01F06B6C(char *);
extern void func_01F0C090(const char *, s32);

/* Reads one header line of an HTTP answer at the cursor (cookie, length, new address with its fields, type of the content) and
 * moves the cursor behind it. Returns 0 at the empty line and on an error. The do/while (0) around one store of the cursor is
 * what gives the disc's order of the load and the constant behind it. */
s32 func_01EEB1B0(Request *request, char **cursor, s32 *kind) {
    char *line = *cursor;
    char *end;

    if (*line == '\r' || *line == '\n') {
        do {
            ++*cursor;
        } while (**cursor == '\r' || **cursor == '\n');
        return 0;
    }
    if (func_0011AE00(line, D_0019BA38, 10) == 0) {
        void *owner = func_01EEFEB8(request->f138);

        if (owner == NULL || func_01EF0284(owner, *cursor) == 0) {
            func_01F0C090(D_0019B870, 0x388);
            return 0;
        }
    } else if (func_0011AE00(*cursor, D_0019BA48, 14) == 0) {
        *cursor += 15;
        request->f30 = func_00126718(*cursor, cursor, 10);
    } else if (func_0011AE00(*cursor, D_0019BA58, 9) == 0) {
        char *scan;
        char *address;

        *cursor = func_0011A700(*cursor, '/');
        if (*cursor == NULL) {
            func_01F0C090(D_0019B870, 0x396);
        }
        *cursor += 2;
        *cursor = func_0011A700(*cursor, '/');
        if (*cursor == NULL) {
            func_01F0C090(D_0019B870, 0x39A);
        }
        scan = *cursor;
        while (*scan != 0 && !func_01EEE07C(*scan)) {
            scan++;
        }
        address = request->f34;
        func_0011A518(address, 0, 0x101);
        if (scan - *cursor >= 200) {
            request->f8AB0 = 1;
            if (func_01EF2618(request->f86AC)) {
                func_01F0C090(D_0019B870, 0x3AE);
            }
            *cursor = func_00122160(*cursor, D_0019BA68);
            while (1) {
                char name[0x20];
                char value[0x3000];
                char *next;

                if (*cursor == NULL) {
                    goto done;
                }
                next = *cursor;
                func_0011A518(name, 0, sizeof(name));
                func_0011A518(value, 0, sizeof(value));
                do {
                    next++;
                } while (*next != '=');
                ++*cursor;
                if (next - *cursor >= 0x20) {
                    func_01F0C090(D_0019B870, 0x3C8);
                }
                func_0011A370(name, *cursor, next - *cursor);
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
                        func_01F0C090(D_0019B870, 0x3E0);
                    }
                    func_0011A370(value, *cursor, next - *cursor);
                }
                func_01F06B6C(name);
                func_01F06B6C(value);
                func_01EF235C(request->f86AC, name, value, 0);
                if (*next == '\r') {
                    char *text;
                    char *mark;

                    *cursor = func_0011A700(line, '\n') + 1;
                    text = func_00122160(func_00122160(line + 9, D_0019BA70) + 2, D_0019BA78);
                    mark = func_0011A700(text, '?');
                    *mark = 0;
                    func_0011AFC8(address, text, func_0011AB04(text));
                    *mark = '?';
                    request->f8AB4 = 1;
                    return 1;
                }
                *cursor = func_00122160(*cursor, D_0019BA80);
            }
        } else {
            func_0011AFC8(address, *cursor, scan - *cursor);
        }
    } else if (func_0011AE00(*cursor, D_0019BA88, 13) == 0) {
        char *name = *cursor + 14;

        if (func_0011AE00(name, D_0019BA98, 9) == 0) {
            *kind = 1;
        } else if (func_0011AE00(name, D_0019BAA8, 8) == 0) {
            *kind = 2;
        } else if (func_0011AE00(name, D_0019BAB8, 9) == 0) {
            *kind = 3;
        } else if (func_0011AE00(name, D_0019BAC8, 9) == 0 || func_0011AE00(name, D_0019BAD8, 9) == 0) {
            *kind = 5;
        } else if (func_0011AE00(name, D_0019BAE8, 15) == 0) {
            *kind = 4;
        } else if (func_0011AE00(name, D_0019BAF8, 24) == 0) {
            *kind = 6;
        } else {
            *kind = 7;
        }
    }
done:
    end = func_0011A700(*cursor, '\n');
    if (end != NULL) {
        *cursor = end + 1;
        return 1;
    }
    func_01F0C090(D_0019B870, 0x43F);
    return 0;
}
