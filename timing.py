"""One row per matched input/frame pair. All timestamps use one clock."""
import csv
import sys
from math import isfinite


def intervals(values):
    if len(values) != 4 or not all(map(isfinite, values)) or min(values) < 0:
        raise ValueError("expected four finite nonnegative timestamps")
    spans = [end - start for start, end in zip(values, values[1:])]
    if min(spans) < 0:
        raise ValueError("check clock domain and frame association")
    return spans


if __name__ == "__main__":
    with open(sys.argv[1], newline="") as stream:
        for row in csv.DictReader(stream):
            times = [float(row[k]) for k in ("input", "submit", "commit", "present")]
            spans = intervals(times)
            largest = ("input to submit", "submit to commit", "commit to present")
            print(f"{row['frame']}: {sum(spans):.1f} ms, longest interval: "
                  f"{largest[spans.index(max(spans))]} ({max(spans):.1f} ms)")
