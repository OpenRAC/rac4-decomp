#include "common.h"
#include "names/pal/levels.h"

extern s32 mp_menu_play_sound_cue(s32, s32);

/* Map a menu action to its sound cue. */
s32 mp_menu_play_sound(s32 action) {
    s32 cue = -1;

    switch (action) {
    case 3:
    case 5:
        cue = 37;
        break;
    case 16:
    case 22:
    case 26:
    case 45:
    case 77:
        cue = 6;
        break;
    case 97:
        cue = 20;
        break;
    case 15:
    case 20:
    case 21:
    case 34:
    case 36:
    case 107:
    case 126:
    case 127:
        cue = 5;
        break;
    case 89:
    case 90:
    case 129:
        cue = 16;
        break;
    case 132:
        cue = 35;
        break;
    case 63:
    case 64:
    case 66:
    case 67:
    case 70:
    case 71:
    case 76:
    case 133:
        cue = 38;
        break;
    case 0:
    case 117:
    case 128:
    case 138:
        cue = 0;
        break;
    case 141:
    case 142:
        cue = 18;
        break;
    case 143:
        cue = 28;
        break;
    case 11:
    case 12:
    case 24:
    case 49:
    case 52:
    case 55:
    case 62:
    case 68:
    case 72:
    case 74:
    case 106:
    case 119:
    case 148:
        cue = 8;
        break;
    case 152:
        cue = 40;
        break;
    case 4:
    case 98:
    case 151:
    case 153:
        cue = 4;
        break;
    case 149:
    case 150:
    case 154:
        cue = 39;
        break;
    case 155:
        cue = 41;
        break;
    case 81:
    case 82:
    case 157:
        cue = 10;
        break;
    case 161:
        cue = 13;
        break;
    case 17:
    case 28:
    case 30:
    case 47:
    case 50:
    case 51:
    case 56:
    case 58:
    case 60:
    case 65:
    case 69:
    case 73:
    case 83:
    case 84:
    case 136:
    case 137:
    case 166:
    case 169:
        cue = 1;
        break;
    case 18:
    case 29:
    case 31:
    case 33:
    case 35:
    case 46:
    case 48:
    case 57:
    case 59:
    case 61:
    case 75:
    case 78:
    case 79:
    case 80:
    case 85:
    case 86:
    case 102:
    case 114:
    case 167:
    case 168:
    case 170:
    case 171:
        cue = 2;
        break;
    case 10:
    case 13:
    case 23:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 87:
    case 118:
    case 122:
    case 147:
    case 172:
        cue = 7;
        break;
    case 130:
    case 131:
    case 174:
    case 175:
        cue = 36;
        break;
    case 146:
    case 176:
        cue = 23;
        break;
    case 177:
        cue = 25;
        break;
    case 164:
    case 178:
        cue = 19;
        break;
    case 179:
        cue = 29;
        break;
    case 9:
    case 95:
    case 100:
    case 105:
    case 112:
    case 123:
    case 160:
    case 180:
    case 184:
        cue = 14;
        break;
    case 7:
    case 93:
    case 108:
    case 111:
    case 134:
    case 144:
    case 158:
    case 162:
    case 173:
    case 186:
        cue = 11;
        break;
    case 1:
    case 2:
    case 14:
    case 25:
    case 27:
    case 53:
    case 54:
    case 91:
    case 92:
    case 101:
    case 103:
    case 104:
    case 109:
    case 120:
    case 121:
    case 124:
    case 125:
    case 139:
    case 140:
    case 187:
        cue = -1;
        break;
    case 8:
    case 19:
    case 44:
    case 94:
    case 96:
    case 110:
    case 113:
    case 135:
    case 145:
    case 156:
    case 159:
    case 163:
    case 181:
    case 185:
    case 188:
        cue = 12;
        break;
    case 88:
    case 189:
        cue = 9;
        break;
    case 99:
    case 115:
    case 116:
    case 183:
    case 190:
        cue = 21;
        break;
    case 191:
        cue = 34;
        break;
    case 32:
    case 165:
    case 182:
    case 192:
        cue = 22;
        break;
    case 193:
        cue = 26;
        break;
    case 195:
        cue = 27;
        break;
    case 6:
    case 194:
    case 196:
        cue = 17;
        break;
    }

    if (cue != -1) {
        return mp_menu_play_sound_cue(cue, 0);
    }
    return -1;
}
