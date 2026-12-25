/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 id;
    char names[257];
    char action[257];
    char **entries;
    s32 count;
} Form;
typedef struct Node Node;
extern Node *xml_node_first_child(Node *);
extern Node *xml_node_next(Node *);
extern s32 xml_node_name(Node *);
extern char *xml_node_attribute(Node *, char *);
extern s32 func_01EF339C(Node *, char *, char **);
extern void *web_get_heap(void);
extern s32 func_01EF0550(void *, void *);
extern void *func_01EF04A4(void *, u32, s32, s32, char *);
extern void *libc_memset(void *, s32, u32);
extern char *func_0011A5D0(char *, const char *);
extern char *libc_strstr(char *, const char *);
extern char ui_form_handler_file_name[], D_0019E6B0__pal[], D_0019E6B8__pal[];
extern char D_0019E6C0__pal[], D_0019E6C8__pal[];

/* Collect the names from the form's child nodes and index their storage in place. */
s32 func_01F0A870__pal(Form *form, Node *root)
{
    Node *node = xml_node_first_child(root);
    char *name = NULL;
    s32 count, i;
    char *p;

    libc_memset(form->names, 0, sizeof(form->names));
    libc_memset(form->action, 0, sizeof(form->action));
    web_copy_string(form->action, xml_node_attribute(root, D_0019E6B0__pal), sizeof(form->action));
    count = 0;
    if (!form->action[0])
        assert_fail(ui_form_handler_file_name, 0x105);
    while (node) {
        if (xml_node_name(node)) {
            ++count;
            func_01EF339C(node, D_0019E6B8__pal, &name);
            if (!name)
                assert_fail(ui_form_handler_file_name, 0x10F);
            func_0011A5D0(form->names, name);
            func_0011A5D0(form->names, D_0019E6C0__pal);
            name = NULL;
        }
        node = xml_node_next(node);
    }
    if (!count)
        assert_fail(ui_form_handler_file_name, 0x116);
    form->count = count;
    if (form->entries)
        func_01EF0550(web_get_heap(), form->entries);
    p = form->names;
    form->entries = func_01EF04A4(web_get_heap(), form->count * sizeof(char *), 0, 0,
                                  D_0019E6C8__pal);
    for (i = 0; i < form->count; ++i) {
        form->entries[i] = p;
        p = libc_strstr(p, D_0019E6C0__pal);
        *p++ = 0;
    }
    return 1;
}
