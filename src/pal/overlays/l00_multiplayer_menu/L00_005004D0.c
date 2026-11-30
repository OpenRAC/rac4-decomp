/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "pal/menu_packet.h"

s32 func_L00_005004D0(PalMenuConnection *writer, MenuEntryArray *records, u8 *destination)
{
    u8 *begin;
    s32 index;

    if (records == NULL) {
        return 0;
    }
    begin = destination;
    for (index = 0; index < records->count; index++) {
        s32 written = writer->methods->f3C(records->entries[index], destination);
        if (destination != NULL) {
            destination += written;
        }
    }
    return (u32)destination - (u32)begin;
}

typedef struct {
    u8 pad00[8];
    void *f8;
} PacketRegistry;

extern void *func_L00_00508260(void);
extern s32 func_L00_004FAFF0(s32 *object, s32 mode, s32 group, const char *file, s32 line);
extern void func_L00_0051B170(void *list, PalMenuPacketContext *packet, MenuEntryArray **entries);
extern void func_L00_004F8EB0(HashTable *table);
extern void func_L00_004F83D8(void *object);
extern void func_L00_00508838(MenuEntryArray *array);
extern void func_L00_004FF798(MenuResources *object);
extern void func_L00_00508810(MenuEntryArray *array, MenuEntryRelease release);
extern void func_L00_004F8128(void *entry);
extern void func_L00_004F7EA0(void *entry);
extern const char D_L00_004ACB70[];

void func_L00_005009A8(PalMenuPacketContext *packet)
{
    PacketRegistry *registry = func_L00_00508260();
    void *list = registry->f8;

    if (packet == NULL) {
        return;
    }
    if (func_L00_004FAFF0(&packet->f78, -1, 0xC, D_L00_004ACB70, 0x5D5) > 0) {
        return;
    }

    func_L00_0051B170(list, packet, &packet->fF8);
    if (packet->f1C != NULL) {
        func_L00_00507FF0(packet, 0);
        func_L00_004F8EB0(packet->f1C);
    }
    if (packet->f18 != NULL) {
        func_L00_004F83D8(packet->f18);
    }
    if (packet->f10 != NULL) {
        func_L00_00508838(packet->f10);
    }
    if (packet->f14 != NULL) {
        func_L00_00508838(packet->f14);
    }
    if (packet->fA0 != NULL) {
        func_L00_004FF798(packet->fA0);
    }
    if (packet->fE0 != NULL) {
        func_L00_00508810(packet->fE0, func_L00_004F8128);
    }
    if (packet->f110 != NULL) {
        func_L00_00508810(packet->f110, func_L00_004F7EA0);
    }
    func_L00_004FB228(packet);
}
