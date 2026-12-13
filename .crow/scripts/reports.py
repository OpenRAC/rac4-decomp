"""The progress reports that CI checks and publishes (.crow/README.md, Progress branch).

  reports.py index DIR DEFAULT ID=PATH[,FUNCTIONAL] ...
  reports.py paths DIR
  reports.py summary DIR OLD_DIR

DIR holds the reports in the progress branch's layout. `index` writes DIR/reports.json, the one
file ByteMatch reads first in every decomp repository:

  {"default": "SCES_509.16",
   "versions": {"SCES_509.16": {"report": "report.json", "functional": "functional.json"}}}

Each report is objdiff's report.json; "functional" is optional. `paths` prints the reports'
paths. `summary` prints each version's numbers and their change since OLD_DIR (the published
branch; a missing file counts as no change). The same file in every decomp repository.
"""

import json
import os
import sys

INDEX = "reports.json"


def load(path):
    with open(path) as f:
        return json.load(f)


def index(directory, default, entries):
    versions = {}
    for entry in entries:
        version, _, files = entry.partition("=")
        report, _, functional = files.partition(",")
        if not version or not report:
            sys.exit(f"bad entry {entry!r}: want ID=PATH[,FUNCTIONAL]")
        item = {"report": report}
        if functional:
            item["functional"] = functional
        for path in item.values():
            if not os.path.isfile(os.path.join(directory, path)):
                sys.exit(f"{version}: {path} is missing")
        if "measures" not in load(os.path.join(directory, report)):
            sys.exit(f"{version}: {report} has no measures")
        versions[version] = item
    if default not in versions:
        sys.exit(f"the default version {default} has no report")
    with open(os.path.join(directory, INDEX), "w") as f:
        json.dump({"default": default, "versions": versions}, f, indent=2)
        f.write("\n")


def paths(directory):
    for item in load(os.path.join(directory, INDEX))["versions"].values():
        print(item["report"])


def summary(directory, old_directory):
    for version, item in load(os.path.join(directory, INDEX))["versions"].items():
        m = load(os.path.join(directory, item["report"]))["measures"]
        old = os.path.join(old_directory, item["report"])
        o = load(old)["measures"] if os.path.isfile(old) else m

        def num(measures, key):
            return float(measures.get(key, 0) or 0)

        print("%-15s code %6.2f%% (%+.2f), functions %d / %d (%+d), units %d / %d (%+d)"
              % (version, num(m, "matched_code_percent"),
                 num(m, "matched_code_percent") - num(o, "matched_code_percent"),
                 num(m, "matched_functions"), num(m, "total_functions"),
                 num(m, "matched_functions") - num(o, "matched_functions"),
                 num(m, "complete_units"), num(m, "total_units"),
                 num(m, "complete_units") - num(o, "complete_units")))


def main(argv):
    if len(argv) >= 3 and argv[0] == "index":
        index(argv[1], argv[2], argv[3:])
    elif len(argv) == 2 and argv[0] == "paths":
        paths(argv[1])
    elif len(argv) == 3 and argv[0] == "summary":
        summary(argv[1], argv[2])
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main(sys.argv[1:])
