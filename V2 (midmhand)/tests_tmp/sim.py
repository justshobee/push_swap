#!/usr/bin/env python3
"""Independent push_swap oracle (O(1) per op via deque)."""
import re
import sys
from collections import deque

VALID_OPS = frozenset(
    {"sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr", "rra", "rrb", "rrr"}
)
LINE_RE = re.compile(r"^(sa|sb|ss|pa|pb|ra|rb|rr|rra|rrb|rrr)$")


def apply_op(a: deque, b: deque, op: str) -> None:
    if op == "sa":
        if len(a) >= 2:
            a[0], a[1] = a[1], a[0]
    elif op == "sb":
        if len(b) >= 2:
            b[0], b[1] = b[1], b[0]
    elif op == "ss":
        if len(a) >= 2:
            a[0], a[1] = a[1], a[0]
        if len(b) >= 2:
            b[0], b[1] = b[1], b[0]
    elif op == "pa":
        if b:
            a.appendleft(b.popleft())
    elif op == "pb":
        if a:
            b.appendleft(a.popleft())
    elif op == "ra":
        if len(a) >= 2:
            a.rotate(-1)
    elif op == "rb":
        if len(b) >= 2:
            b.rotate(-1)
    elif op == "rr":
        if len(a) >= 2:
            a.rotate(-1)
        if len(b) >= 2:
            b.rotate(-1)
    elif op == "rra":
        if len(a) >= 2:
            a.rotate(1)
    elif op == "rrb":
        if len(b) >= 2:
            b.rotate(1)
    elif op == "rrr":
        if len(a) >= 2:
            a.rotate(1)
        if len(b) >= 2:
            b.rotate(1)


def simulate(nums: list[int], raw_ops: str) -> tuple[bool, bool, str]:
    """
    Returns (is_sorted, all_lines_valid, detail_msg).
    Strict format check: every line matches VALID_OPS + '\\n', no '\\r', no blanks.
    """
    if "\r" in raw_ops:
        return False, False, "CR (\\r) found in output"
    if raw_ops and not raw_ops.endswith("\n"):
        return False, False, "Missing trailing newline"

    lines = raw_ops.splitlines() if raw_ops else []
    a = deque(nums)
    b = deque()

    for idx, line in enumerate(lines, 1):
        if not LINE_RE.match(line):
            return False, False, f"Invalid line {idx}: {line!r}"
        apply_op(a, b, line)

    is_sorted = (len(b) == 0) and all(a[i] < a[i + 1] for i in range(len(a) - 1))
    return is_sorted, True, "SORTED" if is_sorted else "NOT SORTED"


def main() -> None:
    nums = [int(x) for x in sys.argv[1:]]
    raw_ops = sys.stdin.read()
    is_sorted, valid, msg = simulate(nums, raw_ops)
    if not valid:
        print(f"INVALID_OUTPUT: {msg}")
        sys.exit(2)
    print("SORTED" if is_sorted else "NOT SORTED")
    sys.exit(0 if is_sorted else 1)


if __name__ == "__main__":
    main()
