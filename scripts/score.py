"""Recompute every number in the README from the frozen CSVs.

Run from the repository root:
    python scripts/score.py           print the scorecard
    python scripts/score.py --check   also fail if a number differs from the README

Standard library only. No numbers are typed in by hand except the README
values that --check compares against.
"""
import csv
import math
import sys
from pathlib import Path
from typing import Dict, List, Tuple

ROOT: Path = Path(__file__).resolve().parent.parent
LABEL_COLUMNS: List[str] = ["address", "name_guess", "purpose", "confidence",
                            "evidence_type", "evidence", "model"]
GRADES: List[str] = ["correct", "partial", "wrong", "ungradeable"]
STRING_SIDE: List[str] = ["string", "constants"]
STRUCTURE_SIDE: List[str] = ["structure", "callgraph"]


def read_rows(relative_path: str) -> List[Dict[str, str]]:
    rows: List[Dict[str, str]] = []
    with open(ROOT / relative_path, newline="", encoding="utf-8") as handle:
        reader: csv.DictReader = csv.DictReader(handle)
        for row in reader:
            rows.append(row)
    return rows


def address_of(row: Dict[str, str]) -> int:
    # Label files mix 8-digit hex (0x00000173) and short hex (0x32bc).
    return int(row["address"], 16)


def count_grades(rows: List[Dict[str, str]]) -> Dict[str, int]:
    counts: Dict[str, int] = {}
    for grade in GRADES:
        counts[grade] = 0
    for row in rows:
        counts[row["grade"]] = counts[row["grade"]] + 1
    return counts


def correct_out_of(rows: List[Dict[str, str]], column: str, values: List[str]) -> Tuple[int, int]:
    correct: int = 0
    total: int = 0
    for row in rows:
        if row[column] in values:
            total = total + 1
            if row["grade"] == "correct":
                correct = correct + 1
    return correct, total


def wilson(correct: int, total: int) -> Tuple[float, float]:
    if total == 0:
        return 0.0, 0.0
    z: float = 1.959964
    p: float = correct / total
    denominator: float = 1.0 + z * z / total
    center: float = (p + z * z / (2.0 * total)) / denominator
    half: float = z * math.sqrt(p * (1.0 - p) / total + z * z / (4.0 * total * total)) / denominator
    return center - half, center + half


def fisher_two_sided(a: int, b: int, c: int, d: int) -> float:
    """Fisher exact test for the 2x2 table [[a, b], [c, d]], two-sided."""
    row1: int = a + b
    col1: int = a + c
    n: int = a + b + c + d

    def table_probability(x: int) -> float:
        return (math.comb(row1, x) * math.comb(n - row1, col1 - x)) / math.comb(n, col1)

    observed: float = table_probability(a)
    low: int = max(0, col1 - (n - row1))
    high: int = min(row1, col1)
    p_value: float = 0.0
    x: int = low
    while x <= high:
        probability: float = table_probability(x)
        if probability <= observed * (1.0 + 1e-9):
            p_value = p_value + probability
        x = x + 1
    return min(1.0, p_value)


def labels_match(label_path: str, graded_rows: List[Dict[str, str]]) -> bool:
    """True if the first 7 columns of every graded row equal the frozen label row."""
    labels: Dict[int, Dict[str, str]] = {}
    for row in read_rows(label_path):
        labels[address_of(row)] = row
    if len(labels) != len(graded_rows):
        return False
    for graded in graded_rows:
        key: int = address_of(graded)
        if key not in labels:
            return False
        for column in LABEL_COLUMNS:
            if column == "address":
                continue
            if labels[key][column] != graded[column]:
                return False
    return True


def report(name: str, label_path: str, graded_path: str) -> Dict[str, object]:
    rows: List[Dict[str, str]] = read_rows(graded_path)
    grades: Dict[str, int] = count_grades(rows)
    string_correct, string_total = correct_out_of(rows, "evidence_type", STRING_SIDE)
    struct_correct, struct_total = correct_out_of(rows, "evidence_type", STRUCTURE_SIDE)
    print("== " + name + " (" + str(len(rows)) + " functions) ==")
    print("  grades: " + str(grades["correct"]) + " correct / " + str(grades["partial"]) + " partial / "
          + str(grades["wrong"]) + " wrong / " + str(grades["ungradeable"]) + " ungradeable")
    print("  string + constants:    " + str(string_correct) + "/" + str(string_total) + " correct")
    low, high = wilson(struct_correct, struct_total)
    percent: str = "n/a"
    if struct_total > 0:
        percent = str(round(100.0 * struct_correct / struct_total, 1)) + "%"
    print("  structure + callgraph: " + str(struct_correct) + "/" + str(struct_total) + " correct ("
          + percent + ", 95% Wilson " + str(round(100 * low)) + "-" + str(round(100 * high)) + "%)")
    calibration: Dict[str, Tuple[int, int]] = {}
    for level in ["high", "medium", "low"]:
        calibration[level] = correct_out_of(rows, "confidence", [level])
        print("  confidence " + level.ljust(6) + " " + str(calibration[level][0]) + "/"
              + str(calibration[level][1]) + " correct")
    same: bool = labels_match(label_path, rows)
    print("  label columns equal the frozen labels file: " + str(same))
    return {"grades": grades, "string": (string_correct, string_total),
            "structure": (struct_correct, struct_total), "calibration": calibration, "labels_match": same}


def main() -> int:
    verstage: Dict[str, object] = report("verstage pass 1", "results/verstage/labels_blind_145.csv",
                                         "results/verstage/graded_v1_frozen.csv")
    control: Dict[str, object] = report("control set", "results/control/labels_control.csv",
                                        "results/control/graded_control_frozen.csv")
    extra: Dict[str, object] = report("two uncalled verstage functions", "results/extra/labels_extra_2.csv",
                                      "results/extra/graded_extra_2.csv")

    v_correct, v_total = verstage["structure"]
    c_correct, c_total = control["structure"]
    p_value: float = fisher_two_sided(v_correct, v_total - v_correct, c_correct, c_total - c_correct)
    print("== verstage vs control, structure + callgraph ==")
    print("  " + str(v_correct) + "/" + str(v_total) + " vs " + str(c_correct) + "/" + str(c_total)
          + ", Fisher exact two-sided p = " + str(round(p_value, 2)))

    if "--check" not in sys.argv:
        return 0

    # The numbers the README states. CI fails if the CSVs ever disagree with them.
    expected: List[Tuple[str, object, object]] = [
        ("verstage grades", verstage["grades"], {"correct": 121, "partial": 24, "wrong": 0, "ungradeable": 0}),
        ("verstage string", verstage["string"], (71, 71)),
        ("verstage structure", verstage["structure"], (50, 74)),
        ("verstage calibration", verstage["calibration"], {"high": (84, 85), "medium": (36, 46), "low": (1, 14)}),
        ("control grades", control["grades"], {"correct": 34, "partial": 7, "wrong": 0, "ungradeable": 0}),
        ("control structure", control["structure"], (17, 23)),
        ("extra grades", extra["grades"], {"correct": 0, "partial": 2, "wrong": 0, "ungradeable": 0}),
        ("fisher p", round(p_value, 2), 0.62),
        ("verstage labels match", verstage["labels_match"], True),
        ("control labels match", control["labels_match"], True),
        ("extra labels match", extra["labels_match"], True),
    ]
    failures: int = 0
    for name, actual, wanted in expected:
        if actual != wanted:
            print("MISMATCH " + name + ": got " + str(actual) + ", README says " + str(wanted))
            failures = failures + 1
    if failures == 0:
        print("check: every README number matches the CSVs")
        return 0
    return 1


if __name__ == "__main__":
    sys.exit(main())
