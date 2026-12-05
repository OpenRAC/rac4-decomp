#ifndef RAC4_MENU_PACKET_PARSER_H
#define RAC4_MENU_PACKET_PARSER_H

#include "common.h"

typedef struct MenuPacketParseObject MenuPacketParseObject;
typedef MenuPacketParseObject *(*MenuPacketParser)(MenuPacketParseObject **, s32 *, s64);

MenuPacketParseObject *func_L00_00536608(MenuPacketParseObject **object, s32 *cursor, s64 length);

#endif
