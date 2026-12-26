#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern unsigned char net_server_message_pending_short[];
extern void net_server_message_pop(void);
extern void mp_menu_show_server_message(void *, void *, void *);

/* When no modal menu is up, polls the web reply: status 0xC8 shows the server's message, and any
   finished state is then acknowledged. */
void mp_web_reply_poll(char *menu) {
    char *screen;
    char *modal_screen;
    unsigned char *reply;

    reply = net_server_message_pending_short;
    screen = *(char **)(menu + 0x108);
    modal_screen = 0;
    if (screen != 0) {
        modal_screen = ((screen[0xA8] ^ 1) != 0) ? 0 : screen;
    }
    if (modal_screen == 0) {
        if (reply[8] == 0xC8) {
            mp_menu_show_server_message(menu, reply + 4, reply + 0x20);
            net_server_message_pop();
        } else if (reply[8] == 0xC9) {
            net_server_message_pop();
        } else {
            net_server_message_pop();
        }
    }
}
