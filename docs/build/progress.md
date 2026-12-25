# Progress by part and by level

The totals per version are in the [README](../../README.md#supported-versions). The badges below
show each part of the game and each level. ByteMatch draws them from the reports CI uploads
(`progress/report.json`, `progress/pal/report.json`), so this page needs no commit when progress
moves. `python3 tools/progress.py` prints the same counts as a table.

A function counts as matched on a version when its C, built with its file's own flags, gives that
disc's bytes of the function with only the fields its object relocates masked
(`tools/match_map.py`, `config/<version>/map.tsv`). A linker remnant, the last words
of a function the linker stripped, has no source and counts as finished, as in rac1-decomp and
rac3-decomp. How each disc's programs and functions are
counted is in [levels.md](levels.md).

## By part of the game

| Category | US | PAL | Contents |
|---|---|---|---|
| Main program | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=core&label=Main%20program&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=core) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=core&label=Main%20program&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=core) | The main image: engine core, network code, resident menus, and frontbin's own code |
| Engine core | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=core_text&label=Engine%20core&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=core_text) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=core_text&label=Engine%20core&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=core_text) | `core.text`, resident in every level (libgcc and libm apart) |
| libgcc | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=libgcc&label=libgcc&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=libgcc) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=libgcc&label=libgcc&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=libgcc) | GCC's runtime, rebuilt from GCC's source (`src/libgcc/`) |
| libm | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=libm&label=libm&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=libm) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=libm&label=libm&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=libm) | newlib's math library, rebuilt from its source (`src/libm/`) |
| Network | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=net_text&label=Network&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=net_text) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=net_text&label=Network&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=net_text) | `net.text`, the same in every program |
| Resident menus | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=menu_text&label=Resident%20menus&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=menu_text) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=menu_text&label=Resident%20menus&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=menu_text) | The main image's resident `.text` (the menus); frontbin links it a second time and is counted with it |
| frontbin | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=frontbin&label=frontbin&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=frontbin) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=frontbin&label=frontbin&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=frontbin) | The functions only frontbin has |
| Loader | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=loader&label=Loader&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=loader) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=loader&label=Loader&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=loader) | The disc's executable, which unpacks the main image (`src/loader/`) |
| Level code | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_code&label=Level%20code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_code) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_code&label=Level%20code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_code) | Every level program's code, each distinct function once |
| Shared level code | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=common&label=Shared%20level%20code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=common) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=common&label=Shared%20level%20code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=common) | In two or more distinct level programs |
| Level-specific code | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=levels&label=Level-specific%20code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=levels) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=levels&label=Level-specific%20code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=levels) | In one level program only |

## By level

Each level carries its own program: its code, data and dispatch tables, loaded over the main
image's menus when the level starts. Each disc has 47 of them but only 14 distinct programs: the
12 split-screen campaign levels are byte-identical copies of their single-player levels, and all
22 multiplayer maps run one program (level 41's). Their functions are counted once each: under
*Shared level code* when two or more distinct programs have them, else in their level's own row;
a function the resident menus have too is counted there ([levels.md](levels.md)).

| Level | Name | Same program as | US | PAL |
|---|---|---|---|---|
| 00 | Multiplayer Menu | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_00&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_00) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_00&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_00) |
| 01 | Dreadzone Station | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_01&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_01) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_01&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_01) |
| 02 | Catacrom Graveyard | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_02&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_02) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_02&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_02) |
| 04 | Sarathos Swamp | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_04&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_04) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_04&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_04) |
| 05 | Dark Cathedral | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_05&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_05) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_05&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_05) |
| 06 | Temple Of Shaar | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_06&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_06) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_06&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_06) |
| 07 | Valix Lighthouse | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_07&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_07) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_07&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_07) |
| 08 | Mining Facility | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_08&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_08) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_08&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_08) |
| 10 | Torval Ruins | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_10&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_10) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_10&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_10) |
| 11 | Tempus Station | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_11&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_11) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_11&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_11) |
| 13 | Maraxus Prison | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_13&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_13) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_13&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_13) |
| 14 | Ghost Station | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_14&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_14) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_14&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_14) |
| 15 | Control Level | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_15&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_15) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_15&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_15) |
| 21 | Dreadzone Station (split screen) | 01 | (level 01's) | (level 01's) |
| 22 | Catacrom Graveyard (split screen) | 02 | (level 02's) | (level 02's) |
| 24 | Sarathos Swamp (split screen) | 04 | (level 04's) | (level 04's) |
| 25 | Dark Cathedral (split screen) | 05 | (level 05's) | (level 05's) |
| 26 | Temple Of Shaar (split screen) | 06 | (level 06's) | (level 06's) |
| 27 | Valix Lighthouse (split screen) | 07 | (level 07's) | (level 07's) |
| 28 | Mining Facility (split screen) | 08 | (level 08's) | (level 08's) |
| 30 | Torval Ruins (split screen) | 10 | (level 10's) | (level 10's) |
| 31 | Tempus Station (split screen) | 11 | (level 11's) | (level 11's) |
| 33 | Maraxus Prison (split screen) | 13 | (level 13's) | (level 13's) |
| 34 | Ghost Station (split screen) | 14 | (level 14's) | (level 14's) |
| 35 | Control Level (split screen) | 15 | (level 15's) | (level 15's) |
| 41 | Battledome Tower | | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCUS_974.65&category=level_41&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCUS_974.65?category=level_41) | [![](https://bytematch.dev/OpenRAC/rac4-decomp.svg?mode=shield&version=SCES_532.85&category=level_41&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenRAC/rac4-decomp/SCES_532.85?category=level_41) |
| 42 | Catacrom Graveyard (multiplayer) | 41 | (level 41's) | (level 41's) |
| 44 | Sarathos Swamp (multiplayer) | 41 | (level 41's) | (level 41's) |
| 45 | Dark Cathedral (multiplayer) | 41 | (level 41's) | (level 41's) |
| 46 | Temple Of Shaar (multiplayer) | 41 | (level 41's) | (level 41's) |
| 47 | Valix Lighthouse (multiplayer) | 41 | (level 41's) | (level 41's) |
| 48 | Mining Facility (multiplayer) | 41 | (level 41's) | (level 41's) |
| 50 | Torval Ruins (multiplayer) | 41 | (level 41's) | (level 41's) |
| 51 | Tempus Station (multiplayer) | 41 | (level 41's) | (level 41's) |
| 53 | Maraxus Prison (multiplayer) | 41 | (level 41's) | (level 41's) |
| 54 | Ghost Station (multiplayer) | 41 | (level 41's) | (level 41's) |
| 61 | Battledome Tower (multiplayer, split screen) | 41 | (level 41's) | (level 41's) |
| 62 | Catacrom Graveyard (multiplayer, split screen) | 41 | (level 41's) | (level 41's) |
| 64 | Sarathos Swamp (multiplayer, split screen) | 41 | (level 41's) | (level 41's) |
| 65 | Dark Cathedral (multiplayer, split screen) | 41 | (level 41's) | (level 41's) |
| 66 | Temple Of Shaar (multiplayer, split screen) | 41 | (level 41's) | (level 41's) |
| 67 | Valix Lighthouse (multiplayer, split screen) | 41 | (level 41's) | (level 41's) |
| 68 | Mining Facility (multiplayer, split screen) | 41 | (level 41's) | (level 41's) |
| 70 | Torval Ruins (multiplayer, split screen) | 41 | (level 41's) | (level 41's) |
| 71 | Tempus Station (multiplayer, split screen) | 41 | (level 41's) | (level 41's) |
| 73 | Maraxus Prison (multiplayer, split screen) | 41 | (level 41's) | (level 41's) |
| 74 | Ghost Station (multiplayer, split screen) | 41 | (level 41's) | (level 41's) |
