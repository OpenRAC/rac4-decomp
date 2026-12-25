#include "common.h"

extern unsigned char D_172A38[];
extern void func_0015C978(void);
extern void func_L00_0071A290(void *, void *, void *);

/* When no modal menu is up, polls the web reply: status 0xC8 shows the server's message, and any
   finished state is then acknowledged. */
void func_L00_0071A200(char *menu) {
    char *screen;
    char *modal_screen;
    unsigned char *reply;

    reply = D_172A38;
    screen = *(char **)(menu + 0x108);
    modal_screen = 0;
    if (screen != 0) {
        modal_screen = ((screen[0xA8] ^ 1) != 0) ? 0 : screen;
    }
    if (modal_screen == 0) {
        if (reply[8] == 0xC8) {
            func_L00_0071A290(menu, reply + 4, reply + 0x20);
            func_0015C978();
        } else if (reply[8] == 0xC9) {
            func_0015C978();
        } else {
            func_0015C978();
        }
    }
}
