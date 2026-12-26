#include "common.h"
#include "menu_network_session.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void web_manager_add_form_field();
extern s32 mp_server_message_blank_title[];

/* Reset three flag bytes when the channel is set. */
void mp_menu_web_result_reset(u8 *arg0) {
    if (mp_web_manager != NULL) {
        web_manager_add_form_field(mp_server_message_blank_title);
        arg0[0x5C] = 0;
        arg0[0x5D] = 0;
        arg0[0x5E] = 0;
    }
}
