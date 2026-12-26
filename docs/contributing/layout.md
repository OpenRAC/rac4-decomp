# Source layout

A file of `src/` holds one function as a rule. Its folder says which program it is in and what it does:

    src/<program>/<system>/<function>.c
    src/pal/<program>/<system>/<function>.c    the C of the same function, written for the PAL disc

| Program | Code |
|---|---|
| `src/core/` | Engine core and the console's libraries (`core.text`) |
| `src/net/` | Network library and web pages (`net.text`) |
| `src/game/` | Resident game code and menus (`.text`) |
| `src/frontbin/` | What the front end has of its own |
| `src/loader/` | The disc's executable, which unpacks the rest |
| `src/overlays/shared/` | Level code that two or more levels have |
| `src/overlays/lNN_<level>/` | Level code that only this level has |
| `src/libgcc/`, `src/libm/` | GCC's runtime library and newlib's math library |

A level with fewer than 100 files of its own has no folders inside.

## Systems

| Folder | What it does |
|---|---|
| `render` | draws geometry, builds graphics packets |
| `hero` | the player and his movement |
| `moby` | world objects and their callbacks |
| `camera` | viewpoints and projections |
| `audio` | sounds, music, voices |
| `movie`, `mpeg` | cutscenes, and the decoder |
| `ui` | menus, maps and the HUD: `ui/gui` (the toolkit), `ui/menus` and `ui/hud` in `src/game/`; `ui/widgets` and `ui/screens` in the multiplayer menu |
| `system` | start-up, memory, input and files |
| `gameplay` | level rules, triggers, events, missions |
| `math`, `collision` | scalars, vectors and matrices; surfaces, bounds and hits |
| `weapons`, `enemies`, `bots`, `vehicles` | weapons and shots, hostile actors, the combat bots, vehicles and turrets |
| `effects`, `particles` | short visual effects, and particles |
| `save`, `text`, `animation` | saves and memory cards, strings and fonts, poses |
| `network` | game events and messages between consoles |
| `libc`, `kernel`, `gs`, `sif`, `cdvd`, `pad` | the console's libraries, in `src/core/` |
| `socket`, `dme`, `rt`, `session`, `objects`, `media`, `lobby`, `ssl`, `xml`, `web` | the parts of `src/net/`: sockets, the two transport libraries, sessions, shared objects, voice, lobby requests and their replies (`lobby/messages`), and the browser (`web/ui` has its widgets) |
| `dnas`, `crypto`, `ssl`, `x509`, `bignum`, `lobby`, `script` | the multiplayer menu's libraries and its lobby code |

A file whose system isn't known stays directly in its program's folder.

## File names

A file is called after its function when the function has a reliable name in snake_case (`moby_set_anim_frame.c`).
Otherwise it keeps the address (`0045DB78.c`, `L01_004D2B20.c`). A PAL file has the folder and the name of its
NTSC-U twin; with an address, it has its own PAL address.

New C starts under its address in the folder of its system, or directly in the program's folder
([`workflow.md`](workflow.md), step 1).

## Moving a file

    python3 tools/move_src.py OLD NEW          # one file
    python3 tools/move_src.py --check

[`config/file_names.tsv`](../../config/file_names.tsv) has one row for each moved file: the function's address, the
path the file had when it was called after that address, and its path now. The tool writes the row, moves the file and
rewrites the paths in the tables, docs, tests and tools. Then run `tools/fakematch.py --write` and
`tools/progress.py --write` for both versions. The reports go on naming a file's unit by its first path, so that its
history on ByteMatch goes on.

Have a branch from before the move? Merge main into it. Git follows the files you changed. Then
`python3 tools/move_src.py --layout` moves what is still at an old path.

## Files that react to where they are

A file's path and its line numbers can change the compiler's output: inline assembly holds both, and `gcse` orders
its work by a hash that includes them. About one file in 350 reacts. Compile a file again after moving it or
adding a line above its code. These files keep what the disc's code needs. The ones in
[`config/address_files.txt`](../../config/address_files.txt) keep addresses for names ([`names.md`](names.md)), because
the line that includes the names is one line more.

**In the program's folder.** In the folder of their system they compile to other code:

- `src/game/`: `004259F0`, `004295E0`, `00511608`, `00534D70`, `0053D7F0`
- `src/overlays/shared/`: `L00_006AE1E0`, `L01_003E25D8`, `L01_00405D60`, `L01_00425200`, `L01_00441AB0`,
  `L01_004493D8`, `L01_00466350`, `L01_0046E348`, `L01_0048C618`, `L01_004973E0`, `L01_004A5B20`,
  `L01_004A89F8`, `L01_004DCDE0`, `L01_004E7320`, `L01_004F3818`, `L01_004F4CB0`, `L01_004F6448`,
  `L01_0055B8F8`, `L05_004901C8`
- `src/pal/game/`: `00425C00`, `00429848`, `00485B78`, `00535F90`, `0053EBA0`
- `src/pal/overlays/l01_dreadzone_station/`: `L01_003D4D78`, `L01_00461818`
- `src/pal/overlays/l41_battledome_tower/`: `L41_003BC2A8`
- `src/pal/overlays/shared/`: `L00_006B1A00`, `L01_0044A4D0`, `L01_0046F7A0`, `L01_00485D10`, `L01_004AA438`,
  `L01_004AFB88`, `L01_004F6C88`, `L01_004F8470`, `L01_005A9D80`, `L04_00499920`, `L04_0049A638`,
  `L04_0049BE10`, `L04_0049EF88`, `L05_00491750`

**Called after the address, or outside the folder,** though the function has a name:

- `src/game/`: `0043F680`
- `src/game/effects/`: `0046FD40`, `004851A0`
- `src/overlays/l01_dreadzone_station/`: `L01_00502FD8`
- `src/overlays/l01_dreadzone_station/effects/`: `L01_0052C5F0`, `L01_00530B10`
- `src/overlays/l05_dark_cathedral/`: `L05_004D21E8`, `L05_004D6DC0`, `L05_004F3320`
- `src/overlays/l11_tempus_station/`: `L11_00408108`
- `src/overlays/l15_control_level/`: `L15_004E0C40`
- `src/overlays/l41_battledome_tower/`: `L41_003BCD00`
- `src/overlays/shared/`: `L01_003F4C10`, `L01_0042C730`, `L01_0047BF18`, `L41_003BBC28`,
  `repair_drone_update`
- `src/overlays/shared/bots/`: `L01_005A5A08`
- `src/overlays/shared/effects/`: `L01_004027A0`
- `src/overlays/shared/particles/`: `L01_004AE0D8`
- `src/overlays/shared/render/`: `L01_003D49F8`, `L01_003F0F48`
- `src/overlays/shared/vehicles/`: `L02_004C6788`, `L04_00498088`, `L04_00498D68`, `L04_0049A540`
- `src/pal/game/`: `0043FCA8`
- `src/pal/game/hero/`: `005126E0`
- `src/pal/overlays/l01_dreadzone_station/effects/`: `L01_0052EAB0`
- `src/pal/overlays/l05_dark_cathedral/`: `L05_004D3D20`, `L05_004D8918`, `hover_ship_move_and_collide`
- `src/pal/overlays/l15_control_level/`: `L15_004E28E8`
- `src/pal/overlays/shared/`: `L01_0042D3F0`
- `src/pal/overlays/shared/vehicles/`: `L01_004F7AE8`
