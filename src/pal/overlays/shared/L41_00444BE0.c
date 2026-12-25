#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 unknown[0x80];
    s32 value;
    s32 flags;
} Payload;

typedef struct {
    u8 unknown[0xAC];
    Payload *payload;
} Object;

extern void *moby_guber_event_new(Object *, s32, s32, s32);
extern void guber_event_write(void *, void *, s32);

void func_L41_00444BE0(Object *object) {
    s32 value;
    s32 flags;
    void *packet = moby_guber_event_new(object, 0, 0, 250);
    Payload *payload = object->payload;
    if (packet != 0) {
        value = payload->value;
        guber_event_write(packet, &value, 4);
        flags = payload->flags;
        guber_event_write(packet, &flags, 4);
    }
}
