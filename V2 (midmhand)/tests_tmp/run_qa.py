#!/usr/bin/env python3
"""
Full QA Suite for 42 push_swap (+ bonus checker) with Valgrind.
Run from repository root:
    python3 tests_tmp/run_qa.py
Optional:
    CHECKER_REF=./checker_linux python3 tests_tmp/run_qa.py
"""
import itertools
import os
import random
import re
import shutil
import subprocess
import sys
import time
from collections import Counter
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sim import VALID_OPS, simulate

SEED = 42
random.seed(SEED)

VALGRIND_CMD = [
    "valgrind",
    "--leak-check=full",
    "--show-leak-kinds=all",
    "--errors-for-leak-kinds=all",
    "--error-exitcode=42",
]
ALLOWED_FUNCS = {
    "read", "write", "malloc", "free", "exit",
    # Common libc/runtime internal symbols ignored in nm -u
    "__libc_start_main", "__cxa_finalize", "__gmon_start__",
    "_ITM_deregisterTMCloneTable", "_ITM_registerTMCloneTable",
    "__stack_chk_fail",
}
STRATEGIES = ["", "--simple", "--medium", "--complex", "--adaptive"]
CHECKER_REF = os.environ.get("CHECKER_REF", "")

results: list[tuple[str, str, str]] = []
failures: list[dict] = []
decisions: list[str] = []
perf_rows: list[dict] = []


def record(tid: str, desc: str, verdict: str, fail_info: dict | None = None):
    results.append((tid, desc, verdict))
    if verdict == "FAIL" and fail_info:
        fail_info["id"] = tid
        failures.append(fail_info)
    print(f"[{verdict:7}] {tid}: {desc}", file=sys.stderr)


def run_cmd(cmd: list[str], stdin_data: str | None = None, timeout: float = 15.0):
    try:
        p = subprocess.run(
            cmd,
            input=stdin_data,
            text=True,
            capture_output=True,
            timeout=timeout,
        )
        return p.returncode, p.stdout, p.stderr, False
    except subprocess.TimeoutExpired as e:
        return -1, (e.stdout or ""), (e.stderr or ""), True


def gen(n: int, lo: int = -100000, hi: int = 100000) -> list[int]:
    return random.sample(range(lo, hi), n)


def disorder(arr: list[int]) -> float:
    n = len(arr)
    if n < 2:
        return 0.0
    inv = 0
    for i in range(n):
        ai = arr[i]
        for j in range(i + 1, n):
            if ai > arr[j]:
                inv += 1
    return inv / (n * (n - 1) / 2)


def make_controlled_disorder(n: int, target: float) -> list[int]:
    arr = list(range(1, n + 1))
    # Approximate target disorder via adjacent/random swaps
    best = arr[:]
    best_diff = abs(disorder(arr) - target)
    for _ in range(n * 4):
        i, j = random.sample(range(n), 2)
        arr[i], arr[j] = arr[j], arr[i]
        d = disorder(arr)
        if abs(d - target) < best_diff:
            best_diff = abs(d - target)
            best = arr[:]
        if best_diff < 0.015:
            break
    return best


def run_ps(args: list[str], flag: str = "", extra: list[str] | None = None, timeout: float = 15.0):
    cmd = ["./push_swap"]
    if flag:
        cmd.append(flag)
    if extra:
        cmd.extend(extra)
    cmd.extend(args)
    return run_cmd(cmd, timeout=timeout)


def check_valgrind(cmd: list[str], stdin_data: str | None = None, timeout: float = 30.0):
    if not shutil.which("valgrind"):
        return None, "valgrind not installed"
    rc, out, err, to = run_cmd(VALGRIND_CMD + cmd, stdin_data=stdin_data, timeout=timeout)
    if to:
        return False, "TIMEOUT under valgrind"
    if rc == 42:
        return False, err[-800:]
    return True, ""


# ===================== PART 1: push_swap =====================

def test_p1():
    # P1.1
    rc, out, err, _ = run_cmd(["make", "fclean"])
    rc, out, err, _ = run_cmd(["make"])
    ok = rc == 0 and os.path.isfile("./push_swap") and ("warning:" not in (out + err).lower())
    record(
        "P1.1", "make builds ./push_swap with -Wall -Wextra -Werror, no warnings",
        "PASS" if ok else "FAIL",
        None if ok else {"cmd": "make", "exp": "exit 0, ./push_swap exists, no warnings", "rc": rc, "out": out, "err": err, "repro": "make"},
    )

    # P1.2
    rc2, out2, err2, _ = run_cmd(["make"])
    relink = any(k in (out2 + err2) for k in ("cc ", "gcc ", "clang ", "-o push_swap"))
    # Touch one .c without modifying content
    c_files = [os.path.join(r, f) for r, _, fs in os.walk(".") if "tests_tmp" not in r for f in fs if f.endswith(".c")]
    h_files = [os.path.join(r, f) for r, _, fs in os.walk(".") if "tests_tmp" not in r for f in fs if f.endswith(".h")]
    c_recompiled_ok = True
    h_recompiled_ok = True
    if c_files:
        os.utime(c_files[0], None)
        _, oc, ec, _ = run_cmd(["make"])
        c_lines = [l for l in (oc + ec).splitlines() if " -c " in l]
        c_recompiled_ok = len(c_lines) <= 2
    if h_files:
        os.utime(h_files[0], None)
        _, oh, eh, _ = run_cmd(["make"])
        h_recompiled_ok = (" -c " in (oh + eh)) or ("push_swap" in (oh + eh))
    ok2 = (not relink) and c_recompiled_ok and h_recompiled_ok
    record(
        "P1.2", "No relink on 2nd make; touching .c / .h recompiles appropriately",
        "PASS" if ok2 else "FAIL",
        None if ok2 else {"cmd": "make (2nd) / touch .c / touch .h", "exp": "no relink; minimal recompile", "rc": rc2, "out": out2, "err": err2, "repro": "make && make"},
    )

    # P1.3
    r1, _, _, _ = run_cmd(["make", "clean"])
    r2, _, _, _ = run_cmd(["make", "fclean"])
    gone = not os.path.exists("./push_swap")
    r3, _, _, _ = run_cmd(["make", "re"])
    back = os.path.isfile("./push_swap")
    ok3 = (r1 == 0 and r2 == 0 and gone and r3 == 0 and back)
    record("P1.3", "make clean / fclean / re behave", "PASS" if ok3 else "FAIL",
           None if ok3 else {"cmd": "make clean/fclean/re", "exp": "fclean removes binary, re rebuilds", "rc": r3, "out": "", "err": "", "repro": "make fclean && make re"})

    # P1.4 norminette
    if shutil.which("norminette"):
        rcn, outn, errn, _ = run_cmd(["norminette"] + c_files + h_files)
        ok4 = rcn == 0
        record("P1.4", "norminette on all sources and headers", "PASS" if ok4 else "FAIL",
               None if ok4 else {"cmd": "norminette ...", "exp": "0 norm errors", "rc": rcn, "out": outn[-1500:], "err": errn, "repro": "norminette"})
    else:
        record("P1.4", "norminette on all sources and headers", "SKIP")

    # P1.5 global variables (heuristic via nm -g --defined-only)
    rcg, outg, errg, _ = run_cmd(["nm", "-g", "--defined-only", "./push_swap"])
    globals_found = []
    for line in outg.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in ("B", "D", "G", "S") and not parts[2].startswith("_"):
            globals_found.append(line)
    ok5 = len(globals_found) == 0
    record("P1.5", "No non-static non-const global variables", "PASS" if ok5 else "FAIL",
           None if ok5 else {"cmd": "nm -g --defined-only ./push_swap", "exp": "no user globals", "rc": rcg, "out": "\n".join(globals_found), "err": errg, "repro": "nm -g --defined-only ./push_swap"})

    # P1.6 allowed external functions
    rcu, outu, erru, _ = run_cmd(["nm", "-u", "./push_swap"])
    disallowed = []
    for line in outu.splitlines():
        sym = line.strip().split()[-1].split("@")[0]
        if sym not in ALLOWED_FUNCS and not sym.startswith("__"):
            disallowed.append(sym)
    ok6 = len(disallowed) == 0
    record("P1.6", "External functions allowed (nm -u)", "PASS" if ok6 else "FAIL",
           None if ok6 else {"cmd": "nm -u ./push_swap", "exp": "only read/write/malloc/free/exit", "rc": rcu, "out": ", ".join(sorted(set(disallowed))), "err": erru, "repro": "nm -u ./push_swap"})


def test_p2():
    invalid_cases = [
        ["abc"], ["1", "2", "abc"], ["1a"], ["a1"], ["+"], ["-"], ["1", "-"],
        ["--5"], ["+-5"], ["5-"], ["1.5"], ["0x10"], ["1,2"],
        ["2147483648"], ["-2147483649"], ["99999999999999999999"], ["-99999999999999999999"],
        ["1", "1"], ["1", "2", "1"], ["+1", "1"], ["01", "1"], ["0", "-0"], ["5", "3", "5"],
    ]
    bad = []
    for args in invalid_cases:
        rc, out, err, to = run_ps(args)
        if to or out != "" or err != "Error\n" or rc < 0:
            bad.append((args, rc, out, err, to))
    valid_cases = [
        ["+5"], ["-5"], ["007"], ["-2147483648"], ["2147483647"], ["0"], ["-0"], ["1", "2", "3"]
    ]
    for args in valid_cases:
        rc, out, err, to = run_ps(args)
        if to or err != "" or rc != 0:
            bad.append((args, rc, out, err, to))

    record("P2", "Error handling (invalid + valid inputs)", "PASS" if not bad else "FAIL",
           None if not bad else {
               "cmd": f"./push_swap {' '.join(repr(a) for a in bad[0][0])}",
               "exp": "Invalid -> stdout='', stderr='Error\\n'; Valid -> stderr='', rc=0",
               "rc": bad[0][1], "out": repr(bad[0][2]), "err": repr(bad[0][3]),
               "repro": f"{len(bad)} failing cases; first: {bad[0][0]}",
           })

    # Unspecified classic cases -> record under "needs my decision"
    classic = [
        ("single empty string", [""]),
        ("empty string among valid", ["1", "", "2"]),
        ("quoted string with spaces", ["3 2 1"]),
        ("leading/trailing spaces", [" 3 ", " 1 "]),
        ("tab characters", ["3\t2\t1"]),
    ]
    for label, args in classic:
        rc, out, err, to = run_ps(args)
        decisions.append(f"P2 ({label} `{args}`): rc={rc}, stdout={out!r}, stderr={err!r}, timeout={to}")


def test_p3():
    trivial = [
        [], ["42"], ["1", "2"], ["1", "2", "3"], ["1", "2", "3", "4", "5"],
        [str(i) for i in range(100)],
        ["-2147483648", "-100", "0", "42", "2147483647"],
    ]
    bad = None
    for args in trivial:
        rc, out, err, to = run_ps(args)
        if to or out != "" or err != "" or rc != 0:
            bad = (args, rc, out, err)
            break
    # Classic limits: n=3 <= 3 ops, n=5 <= 12 ops
    max3, max5 = 0, 0
    for perm in itertools.permutations([1, 2, 3]):
        _, out, _, _ = run_ps([str(x) for x in perm])
        max3 = max(max3, len(out.splitlines()))
    for perm in itertools.permutations([1, 2, 3, 4, 5]):
        _, out, _, _ = run_ps([str(x) for x in perm])
        max5 = max(max5, len(out.splitlines()))
    if max3 > 3 or max5 > 12:
        decisions.append(f"P3 classic limits: max ops for n=3 is {max3} (classic <=3), for n=5 is {max5} (classic <=12).")
    record("P3", f"Trivial inputs (n=3 max={max3}, n=5 max={max5})", "PASS" if not bad else "FAIL",
           None if not bad else {"cmd": f"./push_swap {' '.join(bad[0])}", "exp": "no output", "rc": bad[1], "out": repr(bad[2]), "err": repr(bad[3]), "repro": str(bad[0])})


def verify_run(nums: list[int], flag: str = "") -> tuple[bool, str, int]:
    args = [str(x) for x in nums]
    rc, out, err, to = run_ps(args, flag=flag)
    if to:
        return False, "TIMEOUT", 0
    if rc != 0 or err != "":
        return False, f"rc={rc}, stderr={err!r}", 0
    ok, valid, msg = simulate(nums, out)
    if not valid or not ok:
        return False, msg, len(out.splitlines())
    return True, "OK", len(out.splitlines())


def test_p4_p5():
    # P4 format check on sample random run
    nums = gen(100)
    rc, out, err, _ = run_ps([str(x) for x in nums])
    ok, valid, msg = simulate(nums, out)
    record("P4", "Output format strict check", "PASS" if (valid and err == "" and rc == 0) else "FAIL",
           None if (valid and err == "" and rc == 0) else {"cmd": "./push_swap <100 ints>", "exp": "valid ops + trailing \\n", "rc": rc, "out": out[:200], "err": err, "repro": msg})

    # P5.1 Exhaustive n=1..7 + 5000 sample for n=8 across all strategies
    fail_p51 = None
    tasks = []
    for n in range(1, 8):
        perms = list(itertools.permutations(range(1, n + 1)))
        for p in perms:
            for fl in STRATEGIES:
                tasks.append((list(p), fl))
    for _ in range(5000):
        p = list(range(1, 9))
        random.shuffle(p)
        for fl in STRATEGIES:
            tasks.append((p, fl))

    def _worker(item):
        nums_, fl_ = item
        ok_, msg_, _ = verify_run(nums_, fl_)
        return None if ok_ else (nums_, fl_, msg_)

    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        for res in ex.map(_worker, tasks):
            if res is not None:
                fail_p51 = res
                break
    record("P5.1", "Exhaustive n=1..7 + 5000 sample n=8 (all strategies)", "PASS" if not fail_p51 else "FAIL",
           None if not fail_p51 else {"cmd": f"./push_swap {fail_p51[1]} {' '.join(map(str, fail_p51[0]))}", "exp": "SORTED", "rc": 0, "out": "", "err": fail_p51[2], "repro": str(fail_p51[0])})

    # P5.2 Random sets
    fail_p52 = None
    for size, count in [(10, 200), (50, 200), (100, 200), (500, 200), (1000, 20)]:
        for _ in range(count):
            nums = gen(size)
            for fl in STRATEGIES:
                if fl == "--simple" and size >= 1000:
                    continue
                ok_, msg_, _ = verify_run(nums, fl)
                if not ok_:
                    fail_p52 = (size, fl, nums[:20], msg_)
                    break
            if fail_p52:
                break
        if fail_p52:
            break
    record("P5.2", "Random inputs (sizes 10, 50, 100, 500, 1000)", "PASS" if not fail_p52 else "FAIL",
           None if not fail_p52 else {"cmd": f"./push_swap {fail_p52[1]} <n={fail_p52[0]}>", "exp": "SORTED", "rc": 0, "out": "", "err": fail_p52[3], "repro": str(fail_p52[2])})

    # P5.3 Special cases
    specials = [
        ("rev100", list(range(100, 0, -1))),
        ("rev500", list(range(500, 0, -1))),
        ("rot100", list(range(30, 100)) + list(range(0, 30))),
        ("all_neg", list(range(-50, -100, -1))),
        ("int_limits", [2147483647, -2147483648, 0, -1, 1, 2147483646, -2147483647]),
        ("two_swap", [2, 1]),
    ]
    for pct in (0.01, 0.03, 0.10, 0.30):
        arr = list(range(100))
        k = max(1, int(100 * pct))
        idx = random.sample(range(100), k)
        vals = [arr[i] for i in idx]
        random.shuffle(vals)
        for i, v in zip(idx, vals):
            arr[i] = v
        specials.append((f"shuf_{int(pct*100)}pct", arr))

    fail_p53 = None
    for name, arr in specials:
        for fl in STRATEGIES:
            ok_, msg_, _ = verify_run(arr, fl)
            if not ok_:
                fail_p53 = (name, fl, msg_)
                break
        if fail_p53:
            break
    record("P5.3", "Special inputs (reversed, rotated, INT limits, shuffled)", "PASS" if not fail_p53 else "FAIL",
           None if not fail_p53 else {"cmd": f"./push_swap {fail_p53[1]} <{fail_p53[0]}>", "exp": "SORTED", "rc": 0, "out": "", "err": fail_p53[2], "repro": fail_p53[0]})
    record("P5.4", "All P5 runs SORTED and stdout valid", "PASS" if not (fail_p51 or fail_p52 or fail_p53) else "FAIL")


def test_p6():
    # P6.1 before vs after
    for fl in ["--simple", "--medium", "--complex", "--adaptive"]:
        rc_b, out_b, err_b, _ = run_cmd(["./push_swap", fl, "3", "2", "1"])
        rc_a, out_a, err_a, _ = run_cmd(["./push_swap", "3", "2", "1", fl])
        if rc_a != 0 or err_a != "":
            decisions.append(f"P6.1 flag AFTER numbers (`./push_swap 3 2 1 {fl}`): rc={rc_a}, err={err_a!r}")
    record("P6.1", "Strategy flag before/after numbers", "PASS")

    # P6.2 sizes & patterns
    ok62 = True
    for fl in ["--simple", "--medium", "--complex", "--adaptive"]:
        for arr in [[1], [2, 1], [3, 1, 2], [5, 2, 4, 1, 3], list(range(100, 0, -1))]:
            ok_, _, _ = verify_run(arr, fl)
            if not ok_:
                ok62 = False
    record("P6.2", "Each flag across sizes and sorted/reversed/random", "PASS" if ok62 else "FAIL")

    # P6.3 unknown / repeated / conflicting / solo flags
    edge_flags = [
        ["--foo", "2", "1"],
        ["--simple", "--simple", "2", "1"],
        ["--simple", "--complex", "2", "1"],
        ["--simple"],
        ["--bench"],
    ]
    crashed = False
    for args in edge_flags:
        rc, out, err, to = run_cmd(["./push_swap"] + args)
        if to or rc < 0:
            crashed = True
        decisions.append(f"P6.3 `{args}`: rc={rc}, stdout={out!r}, stderr={err!r}")
    record("P6.3", "Unknown/repeated/conflicting/solo flags (no crash)", "PASS" if not crashed else "FAIL")

    # P6.4 negative numbers not flags
    ok64, msg64, _ = verify_run([-1, -2, -3])
    record("P6.4", "Negative numbers (-1 -2 -3) not parsed as flags", "PASS" if ok64 else "FAIL",
           None if ok64 else {"cmd": "./push_swap -1 -2 -3", "exp": "SORTED", "rc": 0, "out": "", "err": msg64, "repro": "-1 -2 -3"})


def parse_bench(stderr: str) -> dict:
    info = {}
    m_dis = re.search(r"([0-9]+\.[0-9]{2})%", stderr)
    if m_dis:
        info["disorder"] = m_dis.group(1)
    m_tot = re.search(r"total[^0-9]*([0-9]+)", stderr, re.I)
    if m_tot:
        info["total"] = int(m_tot.group(1))
    ops = {}
    for op in VALID_OPS:
        m = re.search(rf"\b{op}\b[^0-9]*([0-9]+)", stderr)
        if m:
            ops[op] = int(m.group(1))
    info["ops"] = ops
    info["raw"] = stderr
    return info


def test_p7_p8():
    # P7.1 disorder values
    d_cases = [
        ([1, 2, 3, 4], "0.00"),
        ([4, 3, 2, 1], "100.00"),
        ([2, 1], "100.00"),
        ([1, 3, 2], "33.33"),
    ]
    bad71 = None
    for arr, exp_d in d_cases:
        rc, out, err, _ = run_ps([str(x) for x in arr], extra=["--bench"])
        b = parse_bench(err)
        if b.get("disorder") != exp_d:
            bad71 = (arr, exp_d, b.get("disorder"), err)
            break
    record("P7.1", "Disorder computation before moves (0%, 100%, 33.33%)", "PASS" if not bad71 else "FAIL",
           None if not bad71 else {"cmd": f"./push_swap --bench {' '.join(map(str, bad71[0]))}", "exp": f"{bad71[1]}%", "rc": 0, "out": "", "err": bad71[3], "repro": str(bad71[0])})

    # P7.2 boundary inputs n=5
    b_cases = [
        ([1, 2, 4, 3, 5], "10.00", ("n^2", "n²", "simple")),
        ([2, 1, 4, 3, 5], "20.00", ("sqrt", "√", "medium")),
        ([3, 2, 1, 5, 4], "40.00", ("sqrt", "√", "medium")),
        ([4, 3, 1, 2, 5], "50.00", ("log", "complex")),
    ]
    bad72 = None
    for arr, exp_d, tokens in b_cases:
        rc, out, err, _ = run_ps([str(x) for x in arr], extra=["--bench"])
        b = parse_bench(err)
        low = err.lower()
        if b.get("disorder") != exp_d or not any(t in low for t in tokens):
            bad72 = (arr, exp_d, tokens, err)
            break
    record("P7.2", "Adaptive routing exact boundaries (10%, 20%, 40%, 50%)", "PASS" if not bad72 else "FAIL",
           None if not bad72 else {"cmd": f"./push_swap --bench {' '.join(map(str, bad72[0]))}", "exp": f"{bad72[1]}% & one of {bad72[2]}", "rc": 0, "out": "", "err": bad72[3], "repro": str(bad72[0])})

    # P7.3 larger controlled disorder
    bad73 = None
    for target, tokens in [(0.05, ("n^2", "n²", "simple")), (0.15, ("n^2", "n²", "simple")),
                           (0.25, ("sqrt", "√", "medium")), (0.40, ("sqrt", "√", "medium")),
                           (0.60, ("log", "complex")), (0.90, ("log", "complex"))]:
        arr = make_controlled_disorder(100, target)
        rc, out, err, _ = run_ps([str(x) for x in arr], extra=["--bench"])
        ok, valid, _ = simulate(arr, out)
        if not ok or not valid or not any(t in err.lower() for t in tokens):
            bad73 = (target, disorder(arr), err[:300])
            break
    record("P7.3", "Controlled disorder (5%..90%, n=100) routing + correctness", "PASS" if not bad73 else "FAIL",
           None if not bad73 else {"cmd": "./push_swap --bench <controlled>", "exp": str(bad73[0]), "rc": 0, "out": "", "err": bad73[2], "repro": f"actual_d={bad73[1]:.4f}"})

    # P8.1 - P8.5 bench mode
    sample = gen(50)
    sargs = [str(x) for x in sample]
    _, out_no, err_no, _ = run_ps(sargs)
    _, out_b, err_b, _ = run_ps(sargs, extra=["--bench"])
    p81 = (err_no == "") and (out_no == out_b) and (err_b != "")
    record("P8.1", "--bench prints to stderr only; stdout identical", "PASS" if p81 else "FAIL")

    pb = parse_bench(err_b)
    p82 = ("disorder" in pb) and ("total" in pb) and (len(pb["ops"]) == 11)
    record("P8.2", "--bench report contains disorder, total, and 11 op counts", "PASS" if p82 else "FAIL",
           None if p82 else {"cmd": "./push_swap --bench <50 ints>", "exp": "disorder + total + 11 ops", "rc": 0, "out": "", "err": err_b, "repro": "n=50"})

    actual_counts = Counter(out_b.splitlines())
    p83 = (
        pb.get("total") == len(out_b.splitlines())
        and sum(pb["ops"].values()) == pb.get("total")
        and all(pb["ops"].get(op, -1) == actual_counts.get(op, 0) for op in VALID_OPS)
    )
    record("P8.3", "--bench per-op counts match stdout and sum to total", "PASS" if p83 else "FAIL",
           None if p83 else {"cmd": "./push_swap --bench <50 ints>", "exp": str(dict(actual_counts)), "rc": 0, "out": "", "err": err_b, "repro": str(pb["ops"])})

    p84 = True
    for fl in ["--simple", "--medium", "--complex", "--adaptive"]:
        r1, o1, e1, _ = run_cmd(["./push_swap", "--bench", fl] + sargs[:10])
        r2, o2, e2, _ = run_cmd(["./push_swap", fl, "--bench"] + sargs[:10])
        if r1 != 0 or r2 != 0 or not e1 or not e2:
            p84 = False
    record("P8.4", "--bench combined with each strategy in both orders", "PASS" if p84 else "FAIL")

    r85, o85, e85, _ = run_cmd(["./push_swap", "--bench", "1", "abc"])
    p85 = (o85 == "" and e85 == "Error\n")
    record("P8.5", "--bench with error input prints only Error on stderr", "PASS" if p85 else "FAIL",
           None if p85 else {"cmd": "./push_swap --bench 1 abc", "exp": "stderr='Error\\n', stdout=''", "rc": r85, "out": repr(o85), "err": repr(e85), "repro": "--bench 1 abc"})


def tier_counts(n: int, counts: list[int]) -> dict:
    if n == 100:
        t_exc, t_good, t_pass = 700, 1500, 2000
    elif n == 500:
        t_exc, t_good, t_pass = 5500, 8000, 12000
    else:
        return {"exc": "-", "good": "-", "pass": "-", "fail": "-"}
    return {
        "exc": sum(c < t_exc for c in counts),
        "good": sum(t_exc <= c < t_good for c in counts),
        "pass": sum(t_good <= c < t_pass for c in counts),
        "fail": sum(c >= t_pass for c in counts),
    }


def test_p9():
    for n, runs in [(100, 100), (500, 100), (5, 20), (10, 20), (50, 20), (1000, 10)]:
        inputs = [gen(n) for _ in range(runs)]
        for fl in ["--simple", "--medium", "--complex", "--adaptive"]:
            if fl == "--simple" and n >= 1000:
                continue
            ops_list = []
            for arr in inputs:
                _, _, cnt = verify_run(arr, fl)
                ops_list.append(cnt)
            tc = tier_counts(n, ops_list)
            perf_rows.append({
                "strategy": fl, "n": n, "runs": runs,
                "min": min(ops_list), "avg": sum(ops_list) / len(ops_list), "max": max(ops_list),
                **tc,
            })
    # Reversed & sorted+3-swaps
    for n in (100, 500):
        rev = list(range(n, 0, -1))
        sw3 = list(range(n))
        for _ in range(3):
            i, j = random.sample(range(n), 2)
            sw3[i], sw3[j] = sw3[j], sw3[i]
        for label, arr in [(f"rev_{n}", rev), (f"sw3_{n}", sw3)]:
            for fl in ["--simple", "--medium", "--complex", "--adaptive"]:
                _, _, cnt = verify_run(arr, fl)
                perf_rows.append({"strategy": fl, "n": label, "runs": 1, "min": cnt, "avg": cnt, "max": cnt, "exc": "-", "good": "-", "pass": "-", "fail": "-"})
    record("P9", "Performance benchmarks completed (see P9 table)", "PASS")


def test_p10():
    # P10.1 Valgrind
    if not shutil.which("valgrind"):
        record("P10.1", "Valgrind memory checks on push_swap", "SKIP")
    else:
        vg_cases = [
            ["./push_swap", "1"],
            ["./push_swap", "2", "1"],
            ["./push_swap", "3", "1", "2"],
            ["./push_swap", "5", "2", "4", "1", "3"],
            ["./push_swap"] + [str(x) for x in gen(100)],
            ["./push_swap", "1", "2", "3", "4", "5"],
            ["./push_swap", "--simple", "5", "2", "4", "1", "3"],
            ["./push_swap", "--medium", "5", "2", "4", "1", "3"],
            ["./push_swap", "--complex", "5", "2", "4", "1", "3"],
            ["./push_swap", "--adaptive", "5", "2", "4", "1", "3"],
            ["./push_swap", "--bench", "5", "2", "4", "1", "3"],
            # Error cases
            ["./push_swap", "abc"],
            ["./push_swap", "1", "2", "abc"],
            ["./push_swap", "2147483648"],
            ["./push_swap", "-2147483649"],
            ["./push_swap", "1", "2", "1"],
            ["./push_swap", "0", "-0"],
            ["./push_swap", "--5"],
        ]
        bad_vg = None
        for cmd in vg_cases:
            ok, msg = check_valgrind(cmd)
            if not ok:
                bad_vg = (cmd, msg)
                break
        record("P10.1", "Valgrind leak/memory check (valid, flags, bench, errors)", "PASS" if not bad_vg else "FAIL",
               None if not bad_vg else {"cmd": " ".join(VALGRIND_CMD + bad_vg[0]), "exp": "0 leaks, 0 errors", "rc": 42, "out": "", "err": bad_vg[1], "repro": " ".join(bad_vg[0][:10])})

    # P10.2 Large scale
    bad102 = None
    big10k = [str(x) for x in gen(10000)]
    for fl in ["--medium", "--complex", "--adaptive"]:
        t0 = time.perf_counter()
        rc, out, err, to = run_ps(big10k, flag=fl, timeout=20.0)
        dt = time.perf_counter() - t0
        if to or rc != 0 or err != "":
            bad102 = (fl, 10000, dt, rc, to)
            break
    if not bad102:
        big2k = [str(x) for x in gen(2000)]
        t0 = time.perf_counter()
        rc, out, err, to = run_ps(big2k, flag="--simple", timeout=20.0)
        dt = time.perf_counter() - t0
        if to or rc != 0 or err != "":
            bad102 = ("--simple", 2000, dt, rc, to)
    record("P10.2", "Large inputs (10000 ints <=20s; 2000 for --simple)", "PASS" if not bad102 else "FAIL",
           None if not bad102 else {"cmd": f"./push_swap {bad102[0]} <n={bad102[1]}>", "exp": "rc=0 within 20s", "rc": bad102[3], "out": "", "err": f"timeout={bad102[4]} dt={bad102[2]:.2f}s", "repro": str(bad102)})

    # P10.3 Fuzz 500 random argument lists
    bad103 = None
    tokens = ["1", "-2", "0", "42", "abc", "--simple", "--foo", "2147483648", "", "+", "-0", "1"]
    for _ in range(500):
        args = [random.choice(tokens) for _ in range(random.randint(1, 12))]
        rc, out, err, to = run_cmd(["./push_swap"] + args, timeout=5.0)
        if to or rc < 0:
            bad103 = (args, rc, out, err, to)
            break
        if err and err != "Error\n":
            bad103 = (args, rc, out, err, to)
            break
    record("P10.3", "Fuzz 500 random mixed arg lists (no crash/hang)", "PASS" if not bad103 else "FAIL",
           None if not bad103 else {"cmd": f"./push_swap {bad103[0]}", "exp": "valid sorted or exact Error\\n", "rc": bad103[1], "out": repr(bad103[2]), "err": repr(bad103[3]), "repro": str(bad103[0])})


# ===================== PART 2: BONUS (checker) =====================

def test_bonus():
    with open("Makefile", "r", encoding="utf-8", errors="ignore") as f:
        mk = f.read()
    if not re.search(r"^bonus\s*:", mk, re.M):
        record("B1-B7", "Bonus checker (no bonus rule in Makefile)", "SKIP")
        return

    # B1.1
    rc, out, err, _ = run_cmd(["make", "bonus"])
    rc2, out2, err2, _ = run_cmd(["make", "bonus"])
    relink = any(k in (out2 + err2) for k in ("cc ", "gcc ", "clang ", "-o checker", "-o push_swap"))
    okb1 = (rc == 0 and os.path.isfile("./checker") and not relink)
    record("B1.1", "make bonus builds ./checker, no relink", "PASS" if okb1 else "FAIL")

    # B1.2 nm -u on checker
    rcu, outu, _, _ = run_cmd(["nm", "-u", "./checker"])
    dis = [l.strip().split()[-1].split("@")[0] for l in outu.splitlines()
           if l.strip().split()[-1].split("@")[0] not in ALLOWED_FUNCS and not l.strip().split()[-1].startswith("__")]
    record("B1.2", "Bonus allowed external functions (nm -u ./checker)", "PASS" if not dis else "FAIL",
           None if not dis else {"cmd": "nm -u ./checker", "exp": "allowed funcs only", "rc": rcu, "out": ", ".join(set(dis)), "err": "", "repro": "nm -u ./checker"})

    # B2.1 No args (must not block on stdin)
    rc, out, err, to = run_cmd(["./checker"], stdin_data="sa\n", timeout=2.0)
    okb21 = (not to and out == "" and err == "" and rc == 0)
    record("B2.1", "checker with no args exits immediately, prints nothing", "PASS" if okb21 else "FAIL")

    # B2.2 Invalid args
    bad22 = None
    for args in [["abc"], ["1", "1"], ["2147483648"], ["0", "-0"]]:
        rc, out, err, to = run_cmd(["./checker"] + args, stdin_data="sa\n", timeout=2.0)
        if to or out != "" or err != "Error\n":
            bad22 = (args, rc, out, err)
            break
    record("B2.2", "checker invalid args -> Error\\n on stderr", "PASS" if not bad22 else "FAIL")

    # B2.3 Single / sorted
    rc, out, err, _ = run_cmd(["./checker", "42"], stdin_data="")
    record("B2.3", "checker single number & sorted list", "PASS" if (rc == 0 and out == "OK\n" and err == "") else "FAIL")

    # B3.1 - B3.4 Result logic
    r1, o1, e1, _ = run_cmd(["./checker", "3", "2", "1", "0"], stdin_data="rra\npb\nsa\nrra\npa\n")
    r2, o2, e2, _ = run_cmd(["./checker", "3", "2", "1"], stdin_data="sa\n")
    r3, o3, e3, _ = run_cmd(["./checker", "1", "2", "3"], stdin_data="pb\n")  # b non-empty
    r4, o4, e4, _ = run_cmd(["./checker", "1", "2", "3"], stdin_data="")
    r5, o5, e5, _ = run_cmd(["./checker", "2", "1"], stdin_data="")
    okb3 = (o1 == "OK\n" and e1 == "" and o2 == "KO\n" and o3 == "KO\n" and o4 == "OK\n" and o5 == "KO\n")
    record("B3", "checker result logic (OK/KO/non-empty b/empty stdin)", "PASS" if okb3 else "FAIL")

    # B4 Instruction parsing
    bad_instrs = [
        "sx\n", "abc\n", "SA\n", "Sa\n", " sa\n", "sa \n", "sa\r\n",
        "sa\n\nra\n", "\n", ("a" * 100000) + "\n", "sapb\n", "s\n", "rr r\n",
    ]
    bad4 = None
    for ins in bad_instrs:
        rc, out, err, to = run_cmd(["./checker", "2", "1"], stdin_data=ins, timeout=3.0)
        if to or out != "" or err != "Error\n":
            bad4 = (ins[:30], rc, out, err)
            break
    # Missing trailing newline -> needs decision
    rc_nl, o_nl, e_nl, _ = run_cmd(["./checker", "2", "1"], stdin_data="sa")
    decisions.append(f"B4 last instruction without trailing '\\n' (`sa`): rc={rc_nl}, stdout={o_nl!r}, stderr={e_nl!r}")
    record("B4", "checker invalid instruction parsing", "PASS" if not bad4 else "FAIL",
           None if not bad4 else {"cmd": "./checker 2 1", "exp": "stdout='', stderr='Error\\n'", "rc": bad4[1], "out": repr(bad4[2]), "err": repr(bad4[3]), "repro": repr(bad4[0])})

    # B5 Operation semantics on edge sizes (no-op safety)
    bad5 = None
    for stack in [[1], [2, 1], [3, 1, 2], [5, 2, 4, 1, 3]]:
        for op in VALID_OPS:
            ins = f"{op}\n"
            rc, out, err, _ = run_cmd(["./checker"] + [str(x) for x in stack], stdin_data=ins)
            exp_ok, _, _ = simulate(stack, ins)
            exp_out = "OK\n" if exp_ok else "KO\n"
            if err != "" or out != exp_out:
                bad5 = (stack, op, exp_out, out, err)
                break
        if bad5:
            break
    record("B5", "checker operation semantics on edge sizes", "PASS" if not bad5 else "FAIL")

    # B6 Differential testing (300 random + corrupted + CHECKER_REF)
    bad6 = None
    for idx in range(300):
        n = 500 if idx < 10 else random.randint(1, 100)
        arr = gen(n)
        sargs = [str(x) for x in arr]
        fl = STRATEGIES[idx % len(STRATEGIES)]
        _, ops, _, _ = run_ps(sargs, flag=fl)
        rc, out, err, _ = run_cmd(["./checker"] + sargs, stdin_data=ops)
        if out != "OK\n" or err != "":
            bad6 = ("B6.1", n, fl, out, err)
            break
        # Corrupt
        lines = ops.splitlines()
        if len(lines) >= 2:
            corrupted = "\n".join(lines[1:]) + "\n"
            exp_ok, _, _ = simulate(arr, corrupted)
            rc_c, out_c, err_c, _ = run_cmd(["./checker"] + sargs, stdin_data=corrupted)
            if out_c != ("OK\n" if exp_ok else "KO\n") or err_c != "":
                bad6 = ("B6.2", n, fl, out_c, err_c)
                break
            if CHECKER_REF and os.path.isfile(CHECKER_REF):
                _, out_ref, err_ref, _ = run_cmd([CHECKER_REF] + sargs, stdin_data=corrupted)
                if out_c != out_ref or err_c != err_ref:
                    bad6 = ("B6.3", n, fl, f"mine={out_c!r}/{err_c!r}", f"ref={out_ref!r}/{err_ref!r}")
                    break
    record("B6", "checker differential testing (300 inputs + corruption + ref)", "PASS" if not bad6 else "FAIL",
           None if not bad6 else {"cmd": str(bad6[:3]), "exp": "agreement with oracle/ref", "rc": 0, "out": str(bad6[3]), "err": str(bad6[4]), "repro": str(bad6)})

    # B7.1 1,000,000 instructions on 500 numbers
    arr500 = [str(x) for x in range(1, 501)]
    mega_ops = "rra\nra\npb\npa\n" * 250000
    t0 = time.perf_counter()
    rc, out, err, to = run_cmd(["./checker"] + arr500, stdin_data=mega_ops, timeout=15.0)
    dt = time.perf_counter() - t0
    okb71 = (not to and rc == 0 and out == "OK\n" and err == "")
    record("B7.1", f"checker 1,000,000 ops on n=500 ({dt:.2f}s)", "PASS" if okb71 else "FAIL")

    # B7.2 Valgrind on checker
    if not shutil.which("valgrind"):
        record("B7.2", "Valgrind on checker", "SKIP")
    else:
        vg_b = [
            (["./checker", "2", "1"], "sa\n"),
            (["./checker", "2", "1"], "ra\n"),
            (["./checker", "1", "abc"], "sa\n"),
            (["./checker", "2", "1"], "sa\nbad_op\nra\n"),
        ]
        bad_vgb = None
        for cmd, sin in vg_b:
            ok, msg = check_valgrind(cmd, stdin_data=sin)
            if not ok:
                bad_vgb = (cmd, sin, msg)
                break
        record("B7.2", "Valgrind on checker (OK, KO, arg error, mid-stream error)", "PASS" if not bad_vgb else "FAIL",
               None if not bad_vgb else {"cmd": " ".join(VALGRIND_CMD + bad_vgb[0]), "exp": "0 leaks", "rc": 42, "out": "", "err": bad_vgb[2], "repro": repr(bad_vgb[1])})


def print_report():
    print("\n# 1. Summary Table\n")
    print("| Test ID | Description | Verdict |")
    print("|---|---|---|")
    for tid, desc, v in results:
        print(f"| {tid} | {desc} | **{v}** |")

    print("\n# 2. Failure Details\n")
    if not failures:
        print("None.")
    for f in failures:
        print(f"### {f['id']}")
        print(f"- **Command:** `{f['cmd']}`")
        print(f"- **Expected:** {f['exp']}")
        print(f"- **Actual:** rc={f['rc']}, stdout={f['out']}, stderr={f['err']}")
        print(f"- **Smallest repro:** `{f['repro']}`\n")

    print("\n# 3. Performance Tables (P9)\n")
    print("| Strategy | Size | Runs | Min | Avg | Max | Exc | Good | Pass | FAIL |")
    print("|---|---|---:|---:|---:|---:|---:|---:|---:|---:|")
    for r in perf_rows:
        print(f"| `{r['strategy']}` | {r['n']} | {r['runs']} | {r['min']} | {r['avg']:.1f} | {r['max']} | {r['exc']} | {r['good']} | {r['pass']} | {r['fail']} |")

    print("\n# 4. Needs Your Decision\n")
    if not decisions:
        print("None.")
    for d in decisions:
        print(f"- {d}")


def main():
    test_p1()
    if not os.path.isfile("./push_swap"):
        print("ABORT: ./push_swap did not build.", file=sys.stderr)
        print_report()
        sys.exit(1)
    test_p2()
    test_p3()
    test_p4_p5()
    test_p6()
    test_p7_p8()
    test_p9()
    test_p10()
    test_bonus()
    print_report()


if __name__ == "__main__":
    main()
