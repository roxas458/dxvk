import argparse
import csv
import math
import statistics

def percentile(values, p):
    return sorted(values)[max(0, math.ceil(len(values)*p)-1)]

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("csv_file")
    args = parser.parse_args()
    groups = {}
    with open(args.csv_file, newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            if int(row["hresult"], 16) & 0x80000000:
                raise SystemExit("Failed Present in input")
            for metric in ("frame_ms", "present_ms"):
                value = float(row[metric])
                if not math.isfinite(value) or value < 0:
                    raise SystemExit("Invalid timing")
                groups.setdefault((row["phase"], metric), []).append(value)
    if not groups:
        raise SystemExit("No samples")
    print("phase,metric,count,median,p95,p99,max")
    for (phase, metric), values in sorted(groups.items()):
        print(f"{phase},{metric},{len(values)},{statistics.median(values):.6f},"
              f"{percentile(values,.95):.6f},{percentile(values,.99):.6f},{max(values):.6f}")

if __name__ == "__main__":
    main()
