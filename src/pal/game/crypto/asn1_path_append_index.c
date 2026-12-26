/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050D5B0. */
#include "common.h"
#include "names/pal/game.h"

typedef struct { u8 pad[0x10]; char *name; } Asn1Item;
extern void asn1_path_pop_component(char **);
extern s32 lib_strlen(char *);
extern char *lib_realloc(char *, s32);
extern char *mem_move_checked(char *, char *, s32);
extern char *mem_copy_checked(char *, char *, s32);

/* Puts the member name of item in front of the dotted path, with "[index]" when index is not -1, and
   stores the new string in *out. Returns ret unchanged. */
s32 asn1_path_append_index(s32 error, Asn1Item *item, char *path, u32 index, char **out) {
    char *buf;
    char *p;
    s32 digits;
    s32 path_size;
    s32 name_length;
    u32 t;
    char *name = path;

    buf = name;
    if (item->name != 0) {
        digits = 0;
        if (index != (u32)-1) {
            digits = 3;
            for (t = index; t > 10; t /= 10) {
                digits++;
            }
        }
        if (digits != 0) {
            asn1_path_pop_component(&name);
        }
        path_size = 0;
        if (name != 0) {
            path_size = lib_strlen(name) + 1;
        }
        name_length = lib_strlen(item->name);
        buf = lib_realloc(name, name_length + (path_size + digits) + 1);
        if (buf == 0) {
            *out = 0;
            return error;
        }
        if (path_size != 0) {
            p = buf + (digits + name_length);
            mem_move_checked(p + 1, buf, path_size + 1);
            *p = '.';
        } else {
            buf[name_length + digits] = 0;
        }
        mem_copy_checked(buf, item->name, name_length);
        if (index != (u32)-1) {
            digits--;
            buf[name_length + digits] = ']';
            do {
                digits--;
                p = &buf[name_length + digits];
                *p = index % 10 + '0';
                index = index / 10;
            } while (index != 0);
            buf[name_length] = '[';
        }
    }
    *out = buf;
    return error;
}
