"""Find the agent's image of one disc for the build job (.crow/README.md, Discs).

  discs.py find NAME SHA256 --stamps DIR [DIR...]

Each image has one name, as in OpenRAC's CI (rac2-ntsc.iso and so on); ci.sh's table gives the
name and the SHA-256 of the whole image. The folders searched are OPENRAC_DISCS (os.pathsep
between folders), then the folders given. An image counts only when its SHA-256 is right.
--stamps DIR remembers images already hashed (path, size, change time), so an unchanged image is
read once. Prints the image, or why there is none (exit 1). The same file in every decomp
repository.
"""

import hashlib
import os
from pathlib import Path
import re
import sys


def hash_matches(image: Path, sha256: str, stamps: Path) -> bool:
    info = image.stat()
    mark = f"{image.resolve()} {info.st_size} {info.st_mtime_ns} {sha256}\n"
    stamp = stamps / (hashlib.sha256(str(image.resolve()).encode()).hexdigest()[:16] + ".ok")
    try:
        if stamp.read_text() == mark:
            return True
    except OSError:
        pass
    digest = hashlib.sha256()
    with open(image, "rb") as f:
        while chunk := f.read(1 << 22):
            digest.update(chunk)
    if digest.hexdigest() != sha256:
        return False
    try:
        stamps.mkdir(parents=True, exist_ok=True)
        stamp.write_text(mark)
    except OSError:
        pass  # hashed again next time
    return True


def main(argv: list[str]) -> int:
    if (len(argv) < 5 or argv[0] != "find" or argv[3] != "--stamps"
            or not re.fullmatch(r"[\w.-]+\.iso", argv[1]) or not re.fullmatch(r"[0-9a-f]{64}", argv[2])):
        print("usage: discs.py find NAME SHA256 --stamps DIR [DIR...]", file=sys.stderr)
        return 2
    name, sha256, stamps = argv[1], argv[2], Path(argv[4])
    dirs = [d for d in os.environ.get("OPENRAC_DISCS", "").split(os.pathsep) if d] + argv[5:]
    reasons = []
    for d in dirs:
        image = Path(d).expanduser() / name
        try:
            if not image.is_file():
                continue
            if hash_matches(image, sha256, stamps):
                print(image.resolve())
                return 0
            reasons.append(f"{image}: its SHA-256 is not {sha256}")
        except OSError as e:
            reasons.append(f"{image}: {e.strerror or e}")
    if not reasons:
        reasons.append(f"no {name} in " + (", ".join(dirs) or "any folder"))
    for reason in reasons:
        print(reason, file=sys.stderr)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
