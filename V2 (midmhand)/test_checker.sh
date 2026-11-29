#!/usr/bin/env bash
# =============================================================================
# checker (bonus) test suite
#
# Usage (from your project root):
#     chmod +x test_checker.sh
#     ./test_checker.sh                                   # ./checker vs ./checker_linux
#     ./test_checker.sh ./checker ./checker_linux ./push_swap
#     CASES=500 ./test_checker.sh                         # more random comparisons
#
# Arguments (all optional):
#     $1  your checker               (default ./checker)
#     $2  the official checker       (default ./checker_linux, used for comparison)
#     $3  your push_swap             (default ./push_swap, used for pipe tests)
#
# Everything is shown on screen AND saved in checker_results.txt.
# Needs: bash, python3. valgrind is optional.
# =============================================================================

CK="${1:-./checker}"
REF="${2:-./checker_linux}"
PS="${3:-./push_swap}"
CASES="${CASES:-300}"
OUT="${OUT:-checker_results.txt}"

exec > >(tee "$OUT") 2>&1

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

PASS=0; FAIL=0; INFO=0
FAILED_LABELS=()

ok()   { PASS=$((PASS + 1)); echo "  [PASS] $1"; }
bad()  { FAIL=$((FAIL + 1)); FAILED_LABELS+=("$1"); echo "  [FAIL] $1"; }
note() { INFO=$((INFO + 1)); echo "  [INFO] $1"; }
sec()  { echo; echo "=============================================================="; echo "== $1"; echo "=============================================================="; }

command -v python3 >/dev/null || { echo "python3 is required"; exit 2; }
[ -x "$CK" ] || { echo "checker not found or not executable: $CK"; exit 2; }
HAVE_REF=0; [ -x "$REF" ] && HAVE_REF=1
HAVE_PS=0;  [ -x "$PS" ]  && HAVE_PS=1

echo "checker test suite"
echo "date:       $(date)"
echo "machine:    $(uname -srm)"
echo "checker:    $CK"
echo "reference:  $REF  (available: $HAVE_REF)"
echo "push_swap:  $PS  (available: $HAVE_PS)"

# ---------------------------------------------------------------- helpers
# run <input-with-escapes> <args...>   -> sets OUTV (stdout), ERRV (stderr)
run() {
    local input="$1"; shift
    printf '%b' "$input" | "$CK" "$@" > "$TMP/o" 2> "$TMP/e"
    OUTV="$(cat "$TMP/o")"
    ERRV="$(cat "$TMP/e")"
}

expect_ok() {      # expect_ok <label> <input> <args...>
    local label="$1" input="$2"; shift 2
    run "$input" "$@"
    if [ "$OUTV" = "OK" ] && [ -z "$ERRV" ]; then ok "$label"; else bad "$label  (stdout='$OUTV' stderr='$ERRV')"; fi
}
expect_ko() {
    local label="$1" input="$2"; shift 2
    run "$input" "$@"
    if [ "$OUTV" = "KO" ] && [ -z "$ERRV" ]; then ok "$label"; else bad "$label  (stdout='$OUTV' stderr='$ERRV')"; fi
}
expect_error() {   # Error on stderr, nothing on stdout
    local label="$1" input="$2"; shift 2
    run "$input" "$@"
    if [ -z "$OUTV" ] && [ "$ERRV" = "Error" ]; then ok "$label"; else bad "$label  (stdout='$OUTV' stderr='$ERRV')"; fi
}
expect_silent() {
    local label="$1" input="$2"; shift 2
    run "$input" "$@"
    if [ -z "$OUTV" ] && [ -z "$ERRV" ]; then ok "$label"; else bad "$label  (stdout='$OUTV' stderr='$ERRV')"; fi
}
info_case() {      # behavior left to your choice: just report it
    local label="$1" input="$2"; shift 2
    run "$input" "$@"
    note "$label -> stdout='$OUTV' stderr='$ERRV'"
}

# =============================================================================
sec "1. ERROR MANAGEMENT: bad arguments (Error on stderr, nothing on stdout)"
# =============================================================================
expect_error "non numeric argument"            ""  3 2 one 0
expect_error "duplicate"                       ""  1 2 2
expect_error "duplicate with sign (1 +1)"      ""  1 +1
expect_error "duplicate with zero (1 01)"      ""  1 01
expect_error "greater than MAXINT"             ""  2147483648
expect_error "lower than MININT"               ""  -2147483649
expect_error "huge number"                     ""  99999999999999999999 1
expect_error "empty string argument (\"\" 1)"  ""  "" 1
expect_error "blank string argument"           ""  "   "
expect_error "12a"                             ""  12a
expect_error "3.5"                             ""  3.5
expect_error "lone minus"                      ""  -
expect_error "lone plus"                       ""  +
expect_error "two signs"                       ""  +-3
expect_error "bad argument also with ops"      "sa\n"  1 two 3

# =============================================================================
sec "2. ERROR MANAGEMENT: bad instructions (stack '2 1')"
# =============================================================================
expect_error "unknown instruction foo"         "foo\n"     2 1
expect_error "instruction with space before"   " sa\n"     2 1
expect_error "instruction with space after"    "sa \n"     2 1
expect_error "instruction with spaces both"    " sa \n"    2 1
expect_error "instruction with tab"            "\tsa\n"    2 1
expect_error "uppercase SA"                    "SA\n"      2 1
expect_error "sas (extra letter)"              "sas\n"     2 1
expect_error "s (missing letter)"              "s\n"       2 1
expect_error "rrrr (too long)"                 "rrrr\n"    2 1
expect_error "two instructions on one line"    "sa sb\n"   2 1
expect_error "valid then invalid"              "sa\nfoo\n" 2 1
expect_error "invalid in the middle of many"   "pb\npa\nzz\nsa\n" 2 1
info_case    "empty line"                      "\n"        2 1
info_case    "sa then empty line"              "sa\n\n"    2 1
info_case    "windows line ending (sa CR LF)"  "sa\r\n"    2 1

# =============================================================================
sec "3. NO ARGUMENTS"
# =============================================================================
expect_silent "no arguments, no input"         ""
expect_silent "no arguments, with instructions" "sa\npb\n"

# =============================================================================
sec "4. THE SCALE'S OWN TESTS"
# =============================================================================
expect_ko "scale false test: sa pb rrr on 0 9 1 8 2 7 3 6 4 5" "sa\npb\nrrr\n" 0 9 1 8 2 7 3 6 4 5
expect_ok "scale right test: 0 1 2 then Ctrl+D (no instruction)" "" 0 1 2
expect_ok "scale right test: pb ra pb ra sa ra pa pa on 0 9 1 8 2" "pb\nra\npb\nra\nsa\nra\npa\npa\n" 0 9 1 8 2
expect_ok "subject example: rra pb sa rra pa on 3 2 1 0" "rra\npb\nsa\nrra\npa\n" 3 2 1 0
expect_ko "subject example: sa rra pb on 3 2 1 0" "sa\nrra\npb\n" 3 2 1 0

# =============================================================================
sec "5. KO / OK LOGIC"
# =============================================================================
expect_ko "unsorted, no instructions"                  ""          2 1
expect_ok "sorted, no instructions"                    ""          1 2 3
expect_ko "sorted but b not empty (pb only)"           "pb\n"      1 2
expect_ok "pb then pa returns to sorted"               "pb\npa\n"  1 2
expect_ko "single number, pb leaves a empty and b full" "pb\n"     42
expect_ok "single number, nothing to do"               ""          42
expect_ok "single number, ra does nothing"             "ra\n"      42
expect_ok "extremes sorted"                            ""          -2147483648 2147483647
expect_ko "extremes unsorted"                          ""          2147483647 -2147483648
expect_ok "negative numbers fixed by sa"               "sa\n"      -1 -5
expect_ok "pa on empty b does nothing (sorted stays)"  "pa\n"      1 2 3
expect_ok "rb rrb sb on empty b do nothing"            "rb\nrrb\nsb\n" 1 2 3
expect_ok "ss on one-element stacks does nothing"      "ss\n"      7
expect_ko "sa twice undoes itself"                     "sa\nsa\n"  2 1
expect_ok "last instruction without newline"           "sa"        2 1

# =============================================================================
sec "6. EACH OF THE 11 INSTRUCTIONS (a sequence that only sorts if it works)"
# =============================================================================
expect_ok "sa"                          "sa\n"                               2 1
expect_ok "sb  (with)"                  "pb\npb\nsb\npa\npa\n"               2 1 3
expect_ko "sb  (without = control)"     "pb\npb\npa\npa\n"                   2 1 3
expect_ok "ss  (with)"                  "pb\npb\nss\npa\npa\n"               2 1 4 3
expect_ko "ss  (without = control)"     "pb\npb\npa\npa\n"                   2 1 4 3
expect_ok "pa / pb"                     "pb\npb\npa\npa\n"                   1 2
expect_ok "ra"                          "ra\n"                               3 1 2
expect_ok "rb"                          "pb\npb\npb\nrb\npa\npa\npa\n"       2 3 1
expect_ko "rb  (without = control)"     "pb\npb\npb\npa\npa\npa\n"           2 3 1
expect_ok "rr"                          "pb\npb\nrr\npa\npa\n"               2 1 4 3
expect_ko "rr  (without = control)"     "pb\npb\npa\npa\n"                   2 1 4 3
expect_ok "rra"                         "rra\n"                              2 3 1
expect_ok "rrb"                         "pb\npb\npb\nrrb\npa\npa\npa\n"       3 1 2
expect_ko "rrb (without = control)"     "pb\npb\npb\npa\npa\npa\n"           3 1 2
expect_ok "rrr"                         "pb\npb\nrrr\npa\npa\n"              2 1 4 3
expect_ko "rrr (without = control)"     "pb\npb\npa\npa\n"                   2 1 4 3

# =============================================================================
sec "7. ARGUMENT FORMS"
# =============================================================================
expect_ok "separate arguments"          "sa\n"   2 1 3
info_case "one quoted argument \"2 1 3\" (parsing is your choice)" "sa\n" "2 1 3"
info_case "quoted group + separate"     "sa\n"   "2 1" 3
expect_ok "plus sign"                   "sa\n"   +2 +1
expect_ok "leading zeros"               "sa\n"   02 01

# =============================================================================
sec "8. STREAMS (OK / KO on stdout, Error on stderr only)"
# =============================================================================
run "" 0 1 2
[ "$OUTV" = "OK" ] && [ -z "$ERRV" ] && ok "OK goes to stdout only" || bad "OK stream wrong (stdout='$OUTV' stderr='$ERRV')"
run "" 2 1
[ "$OUTV" = "KO" ] && [ -z "$ERRV" ] && ok "KO goes to stdout only" || bad "KO stream wrong (stdout='$OUTV' stderr='$ERRV')"
run "" 1 1
[ -z "$OUTV" ] && [ "$ERRV" = "Error" ] && ok "Error goes to stderr only" || bad "Error stream wrong (stdout='$OUTV' stderr='$ERRV')"
printf '' | "$CK" 0 1 2 | od -c | head -n 2 | grep -q '\\n' \
    && ok "OK is followed by a newline" || bad "OK is not followed by a newline"

# =============================================================================
sec "9. COMPARISON WITH THE OFFICIAL CHECKER ($CASES random cases)"
# =============================================================================
if [ "$HAVE_REF" -eq 1 ]; then
    cat > "$TMP/gen.py" <<'PYEOF'
import random, sys
seed = int(sys.argv[1]); outdir = sys.argv[2]; count = int(sys.argv[3])
random.seed(seed)
ops = "sa sb ss pa pb ra rb rr rra rrb rrr".split()
for i in range(count):
    n = random.randint(1, 7)
    nums = random.sample(range(-30, 30), n)
    L = random.randint(0, 25)
    seq = [random.choice(ops) for _ in range(L)]
    if random.random() < 0.08 and seq:
        seq[random.randrange(len(seq))] = random.choice(["xx", " sa", "sa ", "SA", "pc"])
    open(f"{outdir}/{i}.args", "w").write(" ".join(map(str, nums)))
    open(f"{outdir}/{i}.ops", "w").write("".join(s + "\n" for s in seq))
PYEOF
    mkdir -p "$TMP/cases"
    python3 "$TMP/gen.py" 12345 "$TMP/cases" "$CASES"
    diffs=0
    for i in $(seq 0 $((CASES - 1))); do
        args="$(cat "$TMP/cases/$i.args")"
        # shellcheck disable=SC2086
        "$CK"  $args < "$TMP/cases/$i.ops" > "$TMP/m_o" 2> "$TMP/m_e"
        # shellcheck disable=SC2086
        "$REF" $args < "$TMP/cases/$i.ops" > "$TMP/r_o" 2> "$TMP/r_e"
        mo="$(cat "$TMP/m_o")"; me="$(cat "$TMP/m_e")"
        ro="$(cat "$TMP/r_o")"; re="$(cat "$TMP/r_e")"
        # compare stdout exactly, and stderr as "empty / non-empty"
        mflag=0; [ -n "$me" ] && mflag=1
        rflag=0; [ -n "$re" ] && rflag=1
        if [ "$mo" != "$ro" ] || [ "$mflag" != "$rflag" ]; then
            diffs=$((diffs + 1))
            if [ "$diffs" -le 8 ]; then
                echo "    difference on case $i: args='$args' ops='$(tr '\n' ' ' < "$TMP/cases/$i.ops")'"
                echo "      yours:     stdout='$mo' stderr='${me:0:30}'"
                echo "      official:  stdout='$ro' stderr='${re:0:30}'"
            fi
        fi
    done
    [ "$diffs" -eq 0 ] && ok "all $CASES random cases agree with the official checker" \
                       || bad "$diffs of $CASES random cases differ from the official checker"
else
    note "official checker not found ($REF): comparison skipped"
fi

# =============================================================================
sec "10. PIPE WITH YOUR push_swap (the real use)"
# =============================================================================
if [ "$HAVE_PS" -eq 1 ]; then
    for n in 3 5 10 100 500; do
        for run_i in 1 2 3; do
            nums="$(shuf -i 1-5000 -n "$n" | tr '\n' ' ')"
            # shellcheck disable=SC2086
            "$PS" $nums > "$TMP/ps_ops" 2>/dev/null
            # shellcheck disable=SC2086
            v="$("$CK" $nums < "$TMP/ps_ops" 2>&1)"
            [ "$v" = "OK" ] && ok "n=$n run $run_i: push_swap | checker -> OK ($(wc -l < "$TMP/ps_ops") ops)" \
                            || bad "n=$n run $run_i: push_swap | checker -> '$v'"
            if [ "$HAVE_REF" -eq 1 ]; then
                # shellcheck disable=SC2086
                r="$("$REF" $nums < "$TMP/ps_ops" 2>&1)"
                [ "$v" = "$r" ] || bad "n=$n run $run_i: yours says '$v', official says '$r'"
            fi
        done
    done
    # damage the output: removing the last 'pa' must give KO
    nums="$(shuf -i 1-5000 -n 50 | tr '\n' ' ')"
    # shellcheck disable=SC2086
    "$PS" --simple $nums > "$TMP/ps_ops" 2>/dev/null
    if [ "$(tail -n 1 "$TMP/ps_ops")" = "pa" ]; then
        head -n -1 "$TMP/ps_ops" > "$TMP/ps_cut"
        # shellcheck disable=SC2086
        v="$("$CK" $nums < "$TMP/ps_cut" 2>&1)"
        [ "$v" = "KO" ] && ok "last pa removed -> KO" || bad "last pa removed -> '$v' (expected KO)"
    else
        note "damage test skipped (last operation is not pa)"
    fi
    # same input, different order of arguments must still be handled by the checker
    # shellcheck disable=SC2086
    v="$("$CK" $nums < /dev/null 2>&1)"
    [ "$v" = "KO" ] && ok "unsorted 50 numbers with no instructions -> KO" || bad "got '$v'"
else
    note "push_swap not found ($PS): pipe tests skipped"
fi

# =============================================================================
sec "11. MEMORY (valgrind)"
# =============================================================================
if command -v valgrind >/dev/null; then
    vg() {   # vg <label> <input> <args...>
        local label="$1" input="$2"; shift 2
        printf '%b' "$input" | valgrind -q --leak-check=full --show-leak-kinds=all \
            --errors-for-leak-kinds=all --log-file="$TMP/vg" "$CK" "$@" > /dev/null 2>&1
        if [ ! -s "$TMP/vg" ]; then ok "valgrind clean: $label"; else bad "valgrind problems: $label"; head -n 8 "$TMP/vg" | sed 's/^/      /'; fi
    }
    vg "OK case"                   "sa\n"                 2 1
    vg "KO case"                   ""                     2 1
    vg "no instruction, sorted"    ""                     1 2 3
    vg "many instructions"         "pb\npb\nrr\npa\npa\n" 2 1 4 3
    vg "no arguments"              ""
    vg "bad instruction"           "foo\n"                2 1
    vg "bad instruction after ops" "pb\nra\nzz\n"         3 2 1
    vg "bad argument"              ""                     1 two
    vg "duplicate"                 ""                     1 1
    vg "empty string argument"     ""                     ""
    vg "overflow"                  ""                     99999999999999999999
    vg "valid then invalid arg"    ""                     1 2 x
    vg "last line without newline" "sa"                   2 1
else
    note "valgrind is not installed: skipped"
fi

# =============================================================================
sec "SUMMARY"
# =============================================================================
echo "  passed: $PASS"
echo "  failed: $FAIL"
echo "  info (behaviors you chose): $INFO"
if [ "$FAIL" -gt 0 ]; then
    echo "  failing checks:"
    for l in "${FAILED_LABELS[@]}"; do echo "    - $l"; done
fi
echo
echo "Results saved in: $OUT"
