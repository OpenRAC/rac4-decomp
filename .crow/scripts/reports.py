"""The progress reports that CI checks and publishes (.crow/README.md, Progress branch).

  reports.py index DIR DEFAULT ID=PATH[,FUNCTIONAL] ...
  reports.py paths DIR
  reports.py summary DIR OLD_DIR
  reports.py comment DIR OLD_DIR

DIR holds the reports in the progress branch's layout. `index` writes DIR/reports.json, the one
file ByteMatch reads first in every decomp repository:

  {"default": "SCES_509.16",
   "versions": {"SCES_509.16": {"report": "report.json", "functional": "functional.json"}}}

Each report is objdiff's report.json; "functional" is optional. `paths` prints the reports'
paths. `summary` prints each version's numbers and their change since OLD_DIR (the published
branch; a missing file counts as no change). `comment` prints the same change, with the functions
that became or stopped being matches, as numbered "progress-comment" lines of base64 JSON. The
merge queue's tick turns a pull request's lines into a comment on it. The same file in every
decomp repository.
"""

import base64
import json
import os
import sys

INDEX = "reports.json"
# Functions listed per version and direction in a comment, and base64 characters per log line.
LISTED = 50
CHUNK = 900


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


def matches(report):
    found = {}
    for unit in report.get("units", []):
        for function in unit.get("functions", []):
            if function.get("fuzzy_match_percent") == 100:
                found[(unit["name"], function["name"])] = int(function.get("size", 0))
    return found


def comment(directory, old_directory):
    versions = []
    for version, item in load(os.path.join(directory, INDEX))["versions"].items():
        report = load(os.path.join(directory, item["report"]))
        old = os.path.join(old_directory, item["report"])
        old_report = load(old) if os.path.isfile(old) else report
        m, o = report["measures"], old_report["measures"]
        now, before = matches(report), matches(old_report)
        new = sorted((k + (size,) for k, size in now.items() if k not in before),
                     key=lambda f: -f[2])
        lost = sorted((k + (size,) for k, size in before.items() if k not in now),
                      key=lambda f: -f[2])
        versions.append({
            "id": version,
            "code": [m.get("matched_code_percent", 0), o.get("matched_code_percent", 0)],
            "functions": [m.get("matched_functions", 0), m.get("total_functions", 0),
                          o.get("matched_functions", 0)],
            "units": [m.get("complete_units", 0), m.get("total_units", 0),
                      o.get("complete_units", 0)],
            "new": new[:LISTED], "new_count": len(new),
            "lost": lost[:LISTED], "lost_count": len(lost),
        })
    data = base64.b64encode(json.dumps({"versions": versions}).encode()).decode()
    chunks = [data[i:i + CHUNK] for i in range(0, len(data), CHUNK)]
    for number, chunk in enumerate(chunks, 1):
        print(f"progress-comment {number}/{len(chunks)}: {chunk}")


def main(argv):
    if len(argv) >= 3 and argv[0] == "index":
        index(argv[1], argv[2], argv[3:])
    elif len(argv) == 2 and argv[0] == "paths":
        paths(argv[1])
    elif len(argv) == 3 and argv[0] == "summary":
        summary(argv[1], argv[2])
    elif len(argv) == 3 and argv[0] == "comment":
        comment(argv[1], argv[2])
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main(sys.argv[1:])
