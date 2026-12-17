#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# 合并多份采集 CSV：保留第一份表头，按首列去重，可选按首列排序。
import argparse
import csv
import sys


def main():
    ap = argparse.ArgumentParser(description="merge CSV files and deduplicate by first column")
    ap.add_argument("inputs", nargs="+")
    ap.add_argument("-o", "--output", default="merged.csv")
    ap.add_argument("--sort", action="store_true", help="sort by first column")
    args = ap.parse_args()

    header, seen, rows = None, set(), []
    for path in args.inputs:
        with open(path, "r", encoding="utf-8-sig", newline="") as f:
            reader = csv.reader(f)
            try:
                h = next(reader)
            except StopIteration:
                continue
            if header is None:
                header = h
            for r in reader:
                if not r or r[0] in seen:
                    continue
                seen.add(r[0])
                rows.append(r)

    if header is None:
        print("no input data")
        return 1
    if args.sort:
        rows.sort(key=lambda r: r[0])
    with open(args.output, "w", encoding="utf-8-sig", newline="") as f:
        w = csv.writer(f)
        w.writerow(header)
        w.writerows(rows)
    print(f"merged {len(rows)} unique rows from {len(args.inputs)} files -> {args.output}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
