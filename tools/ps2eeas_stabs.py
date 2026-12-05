#!/usr/bin/env python3
"""
Drop the stabs debug directives of compiler output built with -g, keeping its labels.

Retail was compiled with -g and assembled by ps2eeas, which pads DIV ops placed right after
a label (tools/ps2eeas_nops.py, rule 4). -g's line labels ($LM<n>:, one per source line, and
the $LBB/$LBE block labels) are such labels: they are why retail has nops before a div.s that
starts a source line, though the debug info was stripped from the shipped programs. -g does not
change the code (all 8687 objects of a full build have the same .text with and without it), so
cc.sh compiles with -g and this removes the .stabs/.stabn/.stabd directives the labels belong
to: the objects carry no debug sections, and the labels stay for ps2eeas_nops.py to measure.

usage: python tools/ps2eeas_stabs.py IN.s OUT.s
"""
import re
import sys

STABS = re.compile(r"^\s*\.stab[nsd]\s")


def main() -> None:
    src_path, dst_path = sys.argv[1:3]
    with open(src_path) as source:
        lines = source.readlines()
    kept = [line for line in lines if not STABS.match(line)]
    with open(dst_path, "w") as destination:
        destination.writelines(kept)
    print(f"ps2eeas_stabs: {len(lines) - len(kept)} stabs directive(s) dropped {src_path} -> {dst_path}")


if __name__ == "__main__":
    main()
