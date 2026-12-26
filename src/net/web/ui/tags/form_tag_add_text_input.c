/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "network_registration.h"
#include "names/net.h"
#include "names/resident_data.h"

enum NetworkRegistrationList {
    NETWORK_LIST_B8,
    NETWORK_LIST_BC,
    NETWORK_LIST_C0,
    NETWORK_LIST_C4,
    NETWORK_LIST_C8,
    NETWORK_LIST_CC
};

struct NetworkRegistry {
    u8 pad00[0xB8];
    s32 registeredB8;
    s32 registeredBC;
    s32 registeredC0;
    s32 registeredC4;
    s32 registeredC8;
    s32 registeredCC;
    u8 padD0[0x63E4 - 0xD0];
    void *entriesB8[64];
    void *entriesBC[64];
    void *entriesC0[64];
    u8 pad66E4[4];
    void *entriesC4[64];
    void *entriesC8[64];
    void *entriesCC[64];
};

extern char str_form_tag_cpp[];

static inline void register_network_object(NetworkRegistry *registry, void *object,
                                           enum NetworkRegistrationList list,
                                           s32 nullLine, s32 fullLine)
{
    s32 i;

    if (object == NULL)
        assert_fail(str_form_tag_cpp, nullLine);
    if (list == NETWORK_LIST_B8)
        i = registry->registeredB8;
    else if (list == NETWORK_LIST_BC)
        i = registry->registeredBC;
    else if (list == NETWORK_LIST_C0)
        i = registry->registeredC0;
    else if (list == NETWORK_LIST_C4)
        i = registry->registeredC4;
    else if (list == NETWORK_LIST_C8)
        i = registry->registeredC8;
    else
        i = registry->registeredCC;
    if (i >= 64) {
        assert_fail(str_form_tag_cpp, fullLine);
        return;
    }
    if (list == NETWORK_LIST_B8) {
        registry->entriesB8[i] = object;
        registry->registeredB8 = i + 1;
    } else if (list == NETWORK_LIST_C0) {
        registry->entriesC0[i] = object;
        registry->registeredC0 = i + 1;
    } else if (list == NETWORK_LIST_BC) {
        registry->entriesBC[i] = object;
        registry->registeredBC = i + 1;
    } else if (list == NETWORK_LIST_C4) {
        registry->entriesC4[i] = object;
        registry->registeredC4 = i + 1;
    } else if (list == NETWORK_LIST_C8) {
        registry->entriesC8[i] = object;
        registry->registeredC8 = i + 1;
    } else {
        registry->entriesCC[i] = object;
        registry->registeredCC = i + 1;
    }
}

/* Adds a text input to the form's list of them; asserts on a null pointer or a full list of 64. */
/* Register an object with its network instance. */
void form_tag_add_text_input(NetworkRegistry *form, NetworkRegistrantBC *object)
{
    register_network_object(form, object, NETWORK_LIST_BC, 0x104, 0x109);
}

/* Adds a control to the form's list at +0xC4 (probably submit buttons); asserts on a null
   pointer or a full list of 64. */
/* Register an object with its network instance. */
void form_tag_add_hidden_input(NetworkRegistry *form, NetworkRegistrantC4 *object)
{
    register_network_object(form, object, NETWORK_LIST_C4, 0x137, 0x13C);
}

/* Adds a select to the form's list of them; asserts on a null pointer or a full list of 64. */
/* Register an object with its network instance. */
void form_tag_add_select(NetworkRegistry *form, NetworkRegistrantC8 *object)
{
    register_network_object(form, object, NETWORK_LIST_C8, 0x148, 0x14D);
}

/* Adds a text area to the form's list of them; asserts on a null pointer or a full list of 64. */
/* Register an object with its network instance. */
void form_tag_add_text_area(NetworkRegistry *form, NetworkRegistrantCC *object)
{
    register_network_object(form, object, NETWORK_LIST_CC, 0x159, 0x15E);
}

/* Adds a checkbox to the form's list of them; asserts on a null pointer or a full list of 64. */
/* Register an object with its network instance. */
void form_tag_add_checkbox(NetworkRegistry *form, NetworkRegistrantB8 *object)
{
    register_network_object(form, object, NETWORK_LIST_B8, 0xF4, 0xF9);
}

/* Adds a password input to the form's list of them; asserts on a null pointer or a full list of
   64. */
/* Register an object with its network instance. */
void form_tag_add_password_input(NetworkRegistry *form, NetworkRegistrantC0 *object)
{
    register_network_object(form, object, NETWORK_LIST_C0, 0x114, 0x119);
}
