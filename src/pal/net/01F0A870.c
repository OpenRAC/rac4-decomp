/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_string.h"
#include "network_diagnostic.h"

typedef struct {
    s32 id;
    char names[257];
    char action[257];
    char **entries;
    s32 count;
} Form;
typedef struct Node Node;
extern Node *func_01EE3960(Node *);
extern Node *func_01EE38EC(Node *);
extern s32 func_01EE3A98(Node *);
extern char *func_01EE3A18(Node *, char *);
extern s32 func_01EF339C(Node *, char *, char **);
extern void *func_01EEE13C(void);
extern s32 func_01EF0550(void *, void *);
extern void *func_01EF04A4(void *, u32, s32, s32, char *);
extern void *func_0011A518(void *, s32, u32);
extern char *func_0011A5D0(char *, const char *);
extern char *func_00122160(char *, const char *);
extern char D_0019E658__pal[], D_0019E6B0__pal[], D_0019E6B8__pal[];
extern char D_0019E6C0__pal[], D_0019E6C8__pal[];

/* Collect the names from the form's child nodes and index their storage in place. */
s32 func_01F0A870__pal(Form *form, Node *root)
{
    Node *node = func_01EE3960(root);
    char *name = NULL;
    s32 count, i;
    char *p;

    func_0011A518(form->names, 0, sizeof(form->names));
    func_0011A518(form->action, 0, sizeof(form->action));
    func_01EEDCD0(form->action, func_01EE3A18(root, D_0019E6B0__pal), sizeof(form->action));
    count = 0;
    if (!form->action[0])
        func_01F0C090(D_0019E658__pal, 0x105);
    while (node) {
        if (func_01EE3A98(node)) {
            ++count;
            func_01EF339C(node, D_0019E6B8__pal, &name);
            if (!name)
                func_01F0C090(D_0019E658__pal, 0x10F);
            func_0011A5D0(form->names, name);
            func_0011A5D0(form->names, D_0019E6C0__pal);
            name = NULL;
        }
        node = func_01EE38EC(node);
    }
    if (!count)
        func_01F0C090(D_0019E658__pal, 0x116);
    form->count = count;
    if (form->entries)
        func_01EF0550(func_01EEE13C(), form->entries);
    p = form->names;
    form->entries = func_01EF04A4(func_01EEE13C(), form->count * sizeof(char *), 0, 0,
                                  D_0019E6C8__pal);
    for (i = 0; i < form->count; ++i) {
        form->entries[i] = p;
        p = func_00122160(p, D_0019E6C0__pal);
        *p++ = 0;
    }
    return 1;
}
