#!/usr/bin/env bash
# =============================================================================
# push_swap full test suite
#
# Usage (from your project root, where ./push_swap and ./checker_linux are):
#     chmod +x test_push_swap.sh
#     ./test_push_swap.sh                      # defaults
#     ./test_push_swap.sh ./push_swap ./checker_linux
#     RUNS=5 BIG_RUNS=20 ./test_push_swap.sh   # quicker run
#
# Everything is printed on the screen AND saved in push_swap_results.txt.
# Send that file back for the final README numbers.
#
# Needs: bash 4+, python3, awk, and your push_swap and checker binaries.
# valgrind is optional (leak tests are skipped if it is not installed).
# =============================================================================

PS="${1:-./push_swap}"
CK="${2:-./checker_linux}"
RUNS="${RUNS:-10}"          # runs per (size, disorder level, strategy)
BIG_RUNS="${BIG_RUNS:-50}"  # runs for the final random 100 / 500 benchmark
OUT="${OUT:-push_swap_results.txt}"

exec > >(tee "$OUT") 2>&1

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

PASS=0
FAIL=0
FAILED_LABELS=()

ok()  { PASS=$((PASS + 1)); echo "  [PASS] $1"; }
bad() { FAIL=$((FAIL + 1)); FAILED_LABELS+=("$1"); echo "  [FAIL] $1"; }
sec() { echo; echo "=============================================================="; echo "== $1"; echo "=============================================================="; }

# ---------------------------------------------------------------- prerequisites
for tool in python3 awk; do
    command -v "$tool" >/dev/null || { echo "missing tool: $tool"; exit 2; }
done
[ -x "$PS" ] || { echo "push_swap not found or not executable: $PS"; exit 2; }
[ -x "$CK" ] || { echo "checker not found or not executable: $CK"; exit 2; }

STRATS=(simple medium complex adaptive)

echo "push_swap test suite"
echo "date:     $(date)"
echo "machine:  $(uname -srm)"
echo "binary:   $PS"
echo "checker:  $CK"
echo "RUNS=$RUNS  BIG_RUNS=$BIG_RUNS"


# ---------------------------------------------------------------- input generator
cat > "$TMP/gen.py" <<'PYEOF'
import random, sys
n = int(sys.argv[1]); mode = sys.argv[2]; seed = int(sys.argv[3])
random.seed(seed)
if mode == "random":
    ranks = list(range(n))
    random.shuffle(ranks)
else:
    t = float(mode)
    flip = t > 0.5
    tt = 1 - t if flip else t
    ranks = list(range(n))
    need = int(round(tt * n * (n - 1) / 2))
    inv = 0
    while inv < need:
        i = random.randrange(n - 1)
        if ranks[i] < ranks[i + 1]:
            ranks[i], ranks[i + 1] = ranks[i + 1], ranks[i]
            inv += 1
    if flip:
        ranks.reverse()
vals = sorted(random.sample(range(-1000000, 1000000), n))
print(*[vals[r] for r in ranks])
PYEOF

gen() { python3 "$TMP/gen.py" "$1" "$2" "$3"; }

# ---------------------------------------------------------------- helpers
run_sort() {   # run_sort <flag-or-empty> <numbers>   -> sets OPS and VERDICT
    local flag="$1" nums="$2"
    # shellcheck disable=SC2086
    "$PS" $flag $nums > "$TMP/ops" 2>/dev/null
    OPS=$(wc -l < "$TMP/ops")
    # shellcheck disable=SC2086
    VERDICT=$("$CK" $nums < "$TMP/ops" 2>&1)
}

expect_error() {
    "$PS" "$@" > "$TMP/o" 2> "$TMP/e"
    if [ ! -s "$TMP/o" ] && [ "$(cat "$TMP/e")" = "Error" ]; then
        ok "Error for: [$*]"
    else
        bad "Error for: [$*]  (stdout='$(head -c 40 "$TMP/o")' stderr='$(head -c 60 "$TMP/e")')"
    fi
}

expect_silent() {
    "$PS" "$@" > "$TMP/o" 2> "$TMP/e"
    if [ ! -s "$TMP/o" ] && [ ! -s "$TMP/e" ]; then
        ok "prints nothing for: [$*]"
    else
        bad "prints nothing for: [$*]  (stdout='$(head -c 40 "$TMP/o")' stderr='$(head -c 60 "$TMP/e")')"
    fi
}

sort_case() {   # sort_case <label> <numbers-for-checker> <args...>
    local label="$1" nums="$2"; shift 2
    "$PS" "$@" > "$TMP/ops" 2>/dev/null
    # shellcheck disable=SC2086
    local v; v=$("$CK" $nums < "$TMP/ops" 2>&1)
    if [ "$v" = "OK" ]; then
        ok "$label  ($(wc -l < "$TMP/ops") ops)"
    else
        bad "$label  (checker says: $v)"
    fi
}

stats() {   # stats <file with one number per line>  -> "min avg max"
    awk 'NR==1{mn=$1;mx=$1} {s+=$1; if($1<mn)mn=$1; if($1>mx)mx=$1} END{if(NR==0)print "- - -"; else printf "%d %.1f %d", mn, s/NR, mx}' "$1"
}

tier() {   # tier <n> <max ops>
    local n="$1" m="$2"
    if [ "$n" -eq 100 ]; then
        if   [ "$m" -lt 700 ];  then echo "EXCELLENT"
        elif [ "$m" -lt 1500 ]; then echo "good"
        elif [ "$m" -lt 2000 ]; then echo "pass"
        else echo "FAIL"; fi
    elif [ "$n" -eq 500 ]; then
        if   [ "$m" -lt 5500 ];  then echo "EXCELLENT"
        elif [ "$m" -lt 8000 ];  then echo "good"
        elif [ "$m" -lt 12000 ]; then echo "pass"
        else echo "FAIL"; fi
    else
        echo "-"
    fi
}

# =============================================================================
sec "1. ERROR MANAGEMENT (Error on stderr, nothing on stdout)"
# =============================================================================
expect_error 1 two 3
expect_error 0 one 2 3
expect_error 12a
expect_error 3.5
expect_error -
expect_error +
expect_error +-3
expect_error 1 2 2
expect_error 3 2 3
expect_error 1 +1
expect_error 1 01
expect_error 2147483648
expect_error -2147483649
expect_error 99999999999999999999 1
expect_error ""
expect_error "   "
expect_error 1 "" 2
expect_error "1 2 2"
expect_error "1 2" 2
expect_error "1 two"
expect_error --fast 1 2
expect_error --simple 3 2 3
expect_error --adaptive 0 one 2 3
expect_error --

# =============================================================================
sec "2. NO OUTPUT CASES (no args, only flags, already sorted)"
# =============================================================================
expect_silent
expect_silent --bench 2>/dev/null
expect_silent --simple
expect_silent 42
expect_silent 2 3
expect_silent 0 1 2 3
expect_silent 0 1 2 3 4 5 6 7 8 9
expect_silent -5 -1 0 7 100
expect_silent --simple 0 1 2 3
expect_silent --medium 0 1 2 3
expect_silent --complex 0 1 2 3
expect_silent --adaptive 0 1 2 3

# =============================================================================
sec "3. ARGUMENT FORMS AND FLAGS (checker must say OK)"
# =============================================================================
sort_case "separate numbers"            "5 7 4 2 0" 5 7 4 2 0
sort_case "quoted group + separate"     "5 7 4 2 0" "5 7 4" 2 0
sort_case "flag inside quotes"          "5 7 4 2 0" "--simple 5 7 4" 2 0
sort_case "--bench --complex"           "5 7 4 2 0" --bench --complex 5 7 4 2 0
sort_case "flag after the numbers"      "5 4 3 2 1" 5 4 3 2 1 --simple
sort_case "flag between the numbers"    "5 4 3 2 1" 5 4 --medium 3 2 1
sort_case "extremes"                    "-2147483648 2147483647 0" -2147483648 2147483647 0
sort_case "signs and zero"              "+3 2 -1 0" +3 2 -1 0
sort_case "negative numbers only"       "-3 -9 -1 -7" -3 -9 -1 -7
sort_case "one number"                  "42" 42
sort_case "two numbers reversed"        "2 1" 2 1
for s in simple medium complex adaptive; do
    sort_case "--$s 5 4 3 2 1"          "5 4 3 2 1" "--$s" 5 4 3 2 1
done
sort_case "default (no flag) 5 4 3 2 1" "5 4 3 2 1" 5 4 3 2 1
sort_case "subject example"             "2 1 3 6 5 8" 2 1 3 6 5 8
sort_case "subject example 2"           "4 67 3 87 23" 4 67 3 87 23

echo "  -- last strategy flag wins (informational) --"
"$PS" --bench --simple --complex 5 4 3 2 1 2>&1 >/dev/null | grep -qi "complex" \
    && ok "'--simple --complex' used complex" \
    || bad "'--simple --complex' did not use complex (is your rule 'last wins'?)"

echo "  -- default is adaptive --"
"$PS" --bench 5 4 3 2 1 2>&1 >/dev/null | grep -qi "adaptive" \
    && ok "no strategy flag reports Adaptive in --bench" \
    || bad "no strategy flag does not report Adaptive in --bench"

# =============================================================================
sec "4. --bench MODE (stderr only, correct numbers)"
# =============================================================================
ARG="4 67 3 87 23"
# shellcheck disable=SC2086
"$PS" --bench $ARG > "$TMP/o_bench" 2> "$TMP/e_bench"
# shellcheck disable=SC2086
"$PS" $ARG > "$TMP/o_plain" 2> "$TMP/e_plain"

if cmp -s "$TMP/o_bench" "$TMP/o_plain"; then
    ok "stdout is identical with and without --bench"
else
    bad "stdout differs with --bench (bench text leaking to stdout?)"
fi
if grep -q "\[bench\]" "$TMP/o_bench"; then
    bad "[bench] lines found on STDOUT"
else
    ok "no [bench] line on stdout"
fi
if [ ! -s "$TMP/e_plain" ]; then
    ok "nothing on stderr without --bench"
else
    bad "stderr is not empty without --bench"
fi

echo "  ---- bench output for: $ARG ----"
sed 's/^/    /' "$TMP/e_bench"
echo "  ---------------------------------"

# The report separates fields with TABS: use [[:blank:]] (space or tab),
# never a literal space or \t inside a plain grep pattern.
if grep -Eq 'disorder:[[:blank:]]*40\.00%' "$TMP/e_bench"; then
    ok "disorder 40.00% for the subject example"
else
    bad "disorder is not 40.00% for '$ARG'"
fi
for key in "disorder" "strategy" "total_ops" "sa:" "pa:" "ra:" "rra:"; do
    if grep -q "$key" "$TMP/e_bench"; then
        ok "bench shows '$key'"
    else
        bad "bench is missing '$key'"
    fi
done

tot=$(sed -n 's/.*total_ops:[[:blank:]]*\([0-9][0-9]*\).*/\1/p' "$TMP/e_bench")
lines=$(wc -l < "$TMP/o_bench" | tr -d ' ')
if [ -n "$tot" ] && [ "$tot" = "$lines" ]; then
    ok "total_ops ($tot) equals the number of printed operations"
else
    bad "total_ops (${tot:-not found}) differs from printed operations ($lines)"
fi

counters=$(grep -E '^\[bench\] (sa|ra):' "$TMP/e_bench" \
    | grep -oE '[a-z]+:[[:blank:]]*[0-9]+')
nfields=$(printf '%s\n' "$counters" | grep -c .)
sum=$(printf '%s\n' "$counters" | awk -F':[ \t]*' '{s+=$2} END{print s+0}')
if [ "$nfields" = "11" ]; then
    ok "bench lists 11 operation counters"
else
    bad "bench lists $nfields operation counters (expected 11)"
fi
if [ "$sum" = "$lines" ]; then
    ok "sum of the 11 counters ($sum) equals total ops"
else
    bad "sum of counters ($sum) differs from total ops ($lines)"
fi

# each counter must equal the number of times that operation was printed
for op in sa sb ss pa pb ra rb rr rra rrb rrr; do
    want=$(grep -c "^$op\$" "$TMP/o_bench")
    got=$(grep -oE "(^|[^a-z])$op:[[:blank:]]*[0-9]+" "$TMP/e_bench" \
        | grep -oE '[0-9]+$')
    if [ "$got" = "$want" ]; then
        ok "counter $op ($got) matches stdout"
    else
        bad "counter $op (${got:-not found}) differs from stdout count ($want)"
    fi
done

# disorder on trivial inputs (the report must also appear for a sorted input)
if "$PS" --bench 1 2 3 4 5 2>&1 >/dev/null \
    | grep -Eq 'disorder:[[:blank:]]*0\.00%'; then
    ok "sorted input gives disorder 0.00%"
else
    bad "sorted input does not give 0.00% (no report printed?)"
fi
if "$PS" --bench 5 4 3 2 1 2>&1 >/dev/null \
    | grep -Eq 'disorder:[[:blank:]]*100\.00%'; then
    ok "reversed input gives disorder 100.00%"
else
    bad "reversed input does not give 100.00%"
fi

if "$PS" --bench --simple 5 4 3 2 1 2>/dev/null | "$CK" 5 4 3 2 1 | grep -q OK; then
    ok "--bench output piped to checker still gives OK"
else
    bad "--bench breaks the checker pipe"
fi

# =============================================================================
sec "5. ALL PERMUTATIONS OF 2, 3, 4, 5 NUMBERS (every strategy)"
# =============================================================================
echo "  rule of thumb from the scale: 3 numbers <= 3 ops good (<= 5 ok), 5 numbers <= 12 good (<= 15 ok)"
printf "  %-3s %-9s %6s %6s %8s %8s\n" "n" "strategy" "perms" "KO" "max_ops" "avg_ops"
for n in 2 3 4 5; do
    python3 -c "
import itertools,sys
n=int(sys.argv[1])
for p in itertools.permutations(range(1,n+1)):
    print(*[v*5-12 for v in p])" "$n" > "$TMP/perms_$n"
    for s in "${STRATS[@]}"; do
        : > "$TMP/pm_ops"; ko=0; cnt=0
        while read -r line; do
            run_sort "--$s" "$line"
            echo "$OPS" >> "$TMP/pm_ops"
            [ "$VERDICT" = "OK" ] || ko=$((ko + 1))
            cnt=$((cnt + 1))
        done < "$TMP/perms_$n"
        read -r mn avg mx <<< "$(stats "$TMP/pm_ops")"
        printf "  %-3s %-9s %6s %6s %8s %8s\n" "$n" "$s" "$cnt" "$ko" "$mx" "$avg"
        [ "$ko" -eq 0 ] && ok "n=$n --$s sorts all $cnt permutations" || bad "n=$n --$s: $ko KO out of $cnt"
        if [ "$s" = "adaptive" ] && [ "$n" -eq 3 ]; then
            [ "$mx" -le 3 ] && ok "n=3 adaptive max ops $mx (<= 3 good)" \
                || { [ "$mx" -le 5 ] && ok "n=3 adaptive max ops $mx (<= 5 acceptable)" || bad "n=3 adaptive max ops $mx (> 5)"; }
        fi
        if [ "$s" = "adaptive" ] && [ "$n" -eq 5 ]; then
            [ "$mx" -le 12 ] && ok "n=5 adaptive max ops $mx (<= 12 good)" \
                || { [ "$mx" -le 15 ] && ok "n=5 adaptive max ops $mx (<= 15 acceptable)" || bad "n=5 adaptive max ops $mx (> 15)"; }
        fi
    done
done

# =============================================================================
sec "6. DISORDER LEVELS: n=100 and n=500, every strategy, $RUNS runs per cell"
# =============================================================================
echo "  The same input is given to the four strategies, so the comparison is fair."
echo "  'measured' is the disorder that YOUR --bench printed for the first generated input."
LEVELS=(0.00 0.05 0.19 0.30 0.49 0.50 0.75 1.00 random)
for n in 100 500; do
    echo
    echo "  --- n = $n ---"
    printf "  %-7s %-9s %-9s %6s %9s %6s  %-7s %s\n" "level" "measured" "strategy" "min" "avg" "max" "OK/runs" "tier"
    for lvl in "${LEVELS[@]}"; do
        for s in "${STRATS[@]}"; do : > "$TMP/r_${n}_${lvl}_$s"; : > "$TMP/k_${n}_${lvl}_$s"; done
        measured="-"
        for run in $(seq 1 "$RUNS"); do
            nums=$(gen "$n" "$lvl" "$run")
            if [ "$run" -eq 1 ]; then
                # shellcheck disable=SC2086
                measured=$("$PS" --bench $nums 2>&1 >/dev/null | grep -o 'disorder: *[0-9.]*%' | grep -o '[0-9.]*%')
                [ -n "$measured" ] || measured="?"
            fi
            for s in "${STRATS[@]}"; do
                run_sort "--$s" "$nums"
                echo "$OPS" >> "$TMP/r_${n}_${lvl}_$s"
                [ "$VERDICT" = "OK" ] && echo 1 >> "$TMP/k_${n}_${lvl}_$s" || echo 0 >> "$TMP/k_${n}_${lvl}_$s"
            done
        done
        for s in "${STRATS[@]}"; do
            read -r mn avg mx <<< "$(stats "$TMP/r_${n}_${lvl}_$s")"
            good=$(awk '{s+=$1} END{print s+0}' "$TMP/k_${n}_${lvl}_$s")
            t="-"; [ "$lvl" = "random" ] && t=$(tier "$n" "$mx")
            printf "  %-7s %-9s %-9s %6s %9s %6s  %-7s %s\n" "$lvl" "$measured" "$s" "$mn" "$avg" "$mx" "$good/$RUNS" "$t"
            [ "$good" -eq "$RUNS" ] || bad "n=$n level=$lvl --$s: checker not OK on $((RUNS - good)) run(s)"
        done
    done
done

# =============================================================================
sec "7. FINAL BENCHMARK: random numbers, $BIG_RUNS runs (min / avg / MAX matter)"
# =============================================================================
echo "  thresholds: 100 -> <700 excellent, <1500 good, <2000 pass | 500 -> <5500 excellent, <8000 good, <12000 pass"
for n in 100 500; do
    echo
    echo "  --- n = $n random ---"
    printf "  %-9s %6s %9s %6s  %-8s %s\n" "strategy" "min" "avg" "max" "OK/runs" "tier(by max)"
    for s in "${STRATS[@]}"; do : > "$TMP/b_${n}_$s"; : > "$TMP/bk_${n}_$s"; done
    for run in $(seq 1 "$BIG_RUNS"); do
        nums=$(gen "$n" random $((1000 + run)))
        for s in "${STRATS[@]}"; do
            run_sort "--$s" "$nums"
            echo "$OPS" >> "$TMP/b_${n}_$s"
            [ "$VERDICT" = "OK" ] && echo 1 >> "$TMP/bk_${n}_$s" || echo 0 >> "$TMP/bk_${n}_$s"
        done
    done
    for s in "${STRATS[@]}"; do
        read -r mn avg mx <<< "$(stats "$TMP/b_${n}_$s")"
        good=$(awk '{s+=$1} END{print s+0}' "$TMP/bk_${n}_$s")
        printf "  %-9s %6s %9s %6s  %-8s %s\n" "$s" "$mn" "$avg" "$mx" "$good/$BIG_RUNS" "$(tier "$n" "$mx")"
        [ "$good" -eq "$BIG_RUNS" ] || bad "random n=$n --$s: checker not OK on $((BIG_RUNS - good)) run(s)"
    done
    # how many runs of each strategy are below each threshold
    for s in "${STRATS[@]}"; do
        if [ "$n" -eq 100 ]; then
            awk -v s="$s" '{if($1<700)e++; if($1<1500)g++; if($1<2000)p++} END{printf "    %-9s runs <700: %d   <1500: %d   <2000: %d   (of %d)\n", s, e, g, p, NR}' "$TMP/b_${n}_$s"
        else
            awk -v s="$s" '{if($1<5500)e++; if($1<8000)g++; if($1<12000)p++} END{printf "    %-9s runs <5500: %d   <8000: %d   <12000: %d   (of %d)\n", s, e, g, p, NR}' "$TMP/b_${n}_$s"
        fi
    done
done

# =============================================================================
sec "8. GROWTH CHECK (does the operation count grow like the claimed class?)"
# =============================================================================
echo "  random inputs, 3 runs per size. If a column stays roughly flat as n grows,"
echo "  the algorithm follows that class:  ops/n^2 (simple)  ops/(n*sqrt(n)) (medium)  ops/(n*log2 n) (complex)"
printf "  %-5s %-9s %10s %8s %12s %12s %12s\n" "n" "strategy" "avg_ops" "ops/n" "ops/(n log n)" "ops/(n sqrt n)" "ops/n^2"
for n in 50 100 200 400 800; do
    for s in simple medium complex; do
        : > "$TMP/g_ops"
        for run in 1 2 3; do
            nums=$(gen "$n" random $((500 + run)))
            run_sort "--$s" "$nums"
            echo "$OPS" >> "$TMP/g_ops"
        done
        awk -v n="$n" -v s="$s" '{t+=$1} END{a=t/NR; printf "  %-5d %-9s %10.0f %8.2f %12.3f %12.3f %12.4f\n", n, s, a, a/n, a/(n*log(n)/log(2)), a/(n*sqrt(n)), a/(n*n)}' "$TMP/g_ops"
    done
done

# =============================================================================
sec "9. SPEED (500 random numbers, one run each)"
# =============================================================================
nums=$(gen 500 random 4242)
for s in "${STRATS[@]}"; do
    t0=$(date +%s.%N)
    # shellcheck disable=SC2086
    "$PS" "--$s" $nums > /dev/null 2>&1
    t1=$(date +%s.%N)
    printf "  --%-9s %.3f s\n" "$s" "$(echo "$t1 - $t0" | awk '{print $1 - $3}' 2>/dev/null || echo 0)"
done

# =============================================================================
sec "10. MEMORY (valgrind)"
# =============================================================================
if command -v valgrind >/dev/null; then
    vg_case() {
        valgrind -q --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all \
            --log-file="$TMP/vg" "$PS" "$@" > /dev/null 2>&1
        if [ ! -s "$TMP/vg" ]; then ok "valgrind clean: [$*]"; else bad "valgrind reports problems: [$*]"; head -n 8 "$TMP/vg" | sed 's/^/      /'; fi
    }
    nums30=$(gen 30 random 77)
    vg_case
    vg_case 42
    vg_case 1 2 3
    vg_case 5 4 3 2 1
    vg_case "5 7 4" 2 0
    vg_case --bench --complex 5 7 4 2 0
    for s in simple medium complex adaptive; do
        # shellcheck disable=SC2086
        vg_case "--$s" $nums30
        vg_case "--$s" --bench 3 2 1
    done
    vg_case 1 two 3
    vg_case 1 1
    vg_case ""
    vg_case 99999999999999999999 1
    vg_case --fast 1 2
    vg_case "1 2" 3 x
else
    echo "  valgrind is not installed: skipped (install it, or run it by hand)"
fi

# =============================================================================
sec "SUMMARY"
# =============================================================================
echo "  passed: $PASS"
echo "  failed: $FAIL"
if [ "$FAIL" -gt 0 ]; then
    echo "  failing checks:"
    for l in "${FAILED_LABELS[@]}"; do echo "    - $l"; done
fi
echo
echo "Results saved in: $OUT."
