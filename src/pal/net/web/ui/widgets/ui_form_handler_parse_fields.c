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
extern s32 ui_read_string_attribute(Node *, char *, char **);
extern void *web_get_heap(void);
extern s32 heap_free(void *, void *);
extern void *heap_alloc(void *, u32, s32, s32, char *);
extern void *libc_memset(void *, s32, u32);
extern char *libc_strcat(char *, const char *);
extern char *libc_strstr(char *, const char *);
extern char ui_form_handler_file_name[], str_action_3[], str_name_14[];
extern char ui_form_field_name_separator[], str_none_2[];

/* Collect the names from the form's child nodes and index their storage in place. */
s32 ui_form_handler_parse_fields(Form *form, Node *root)
{
    Node *node = xml_node_first_child(root);
    char *name = NULL;
    s32 count, i;
    char *p;

    libc_memset(form->names, 0, sizeof(form->names));
    libc_memset(form->action, 0, sizeof(form->action));
    web_copy_string(form->action, xml_node_attribute(root, str_action_3), sizeof(form->action));
    count = 0;
    if (!form->action[0])
        assert_fail(ui_form_handler_file_name, 0x105);
    while (node) {
        if (xml_node_name(node)) {
            ++count;
            ui_read_string_attribute(node, str_name_14, &name);
            if (!name)
                assert_fail(ui_form_handler_file_name, 0x10F);
            libc_strcat(form->names, name);
            libc_strcat(form->names, ui_form_field_name_separator);
            name = NULL;
        }
        node = xml_node_next(node);
    }
    if (!count)
        assert_fail(ui_form_handler_file_name, 0x116);
    form->count = count;
    if (form->entries)
        heap_free(web_get_heap(), form->entries);
    p = form->names;
    form->entries = heap_alloc(web_get_heap(), form->count * sizeof(char *), 0, 0,
                                  str_none_2);
    for (i = 0; i < form->count; ++i) {
        form->entries[i] = p;
        p = libc_strstr(p, ui_form_field_name_separator);
        *p++ = 0;
    }
    return 1;
}
