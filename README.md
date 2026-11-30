*This project has been created as part of the 42 curriculum by mochoubi, midmhand.*

# push_swap

Sort a stack of integers using a second stack and a tiny set of instructions, producing the **fewest operations possible**.

## Description

`push_swap` reads a list of unique integers, places them in **stack a** (the first argument is the top), keeps an empty **stack b**, and prints on standard output the list of operations that leaves `a` sorted in ascending order (smallest on top) and `b` empty. It never prints the sorted numbers, only the moves.

| Operation | Effect |
|---|---|
| `sa` `sb` `ss` | swap the first two elements of a, of b, or of both |
| `pa` `pb` | move the top of b to a, or the top of a to b |
| `ra` `rb` `rr` | rotate up: the first element becomes the last |
| `rra` `rrb` `rrr` | rotate down: the last element becomes the first |

The goal of the project is to discover **algorithmic complexity** in a concrete way. The cost of an algorithm is the **number of push_swap operations it generates**, not CPU time, so a complexity class always refers to that count.

The binary embeds four strategies:

| Flag | Strategy | Class |
|---|---|---|
| `--simple` | selection sort adaptation | O(n²) |
| `--medium` | chunk sort (about √n chunks) | O(n√n) |
| `--complex` | radix sort (LSD) on ranks | O(n log n) |
| `--adaptive` (default) | chooses one of the three from the measured disorder | see [Adaptive](#adaptive) |

A bonus program, `checker`, reads a list of operations on its standard input, replays them on the given stack, and answers `OK` or `KO`.

### Implementation overview

- **Data structure:** each stack is a **doubly linked list**. `t_stack` holds `head`, `tail` and `size`; each `t_node` holds `data`, `index`, `prev` and `next`. Rotations, reverse rotations and pushes are O(1), and `pa`/`pb` move an existing node instead of allocating a new one, so the algorithms never allocate memory.
- **Layers:** the algorithms only call the 11 instruction functions. Those call core functions (`swap`, `push`, `rotate`, `reverse_rotate`) that change the lists, and update the counters used by `--bench`.
- **No global variables.** The counters live in a `t_state` structure passed by pointer.
- **Rank normalization:** before sorting, every value gets an `index` equal to the number of values smaller than it (0 to n-1). The algorithms work on this index, so negative numbers and large gaps do not matter.
- **Small inputs:** for 2 and 3 numbers, a hard-coded routine is used (`sa` for two numbers, `sort_three` for three). It costs a constant number of operations and does not change the class of any algorithm.

<!-- TODO: if you also hard-coded 4 and 5 numbers, say so in the line above. -->

## Instructions

### Compilation

```
make          # builds ./push_swap (flags: -Wall -Wextra -Werror)
make bonus    # builds ./checker
make clean    # removes object files
make fclean   # removes object files and both binaries
make re       # full rebuild
```

The Makefile does not relink when nothing changed.

### Usage

```
./push_swap [flags] <integers...>
```

Arguments can be separate or grouped in quotes, and flags may be given in any position, even inside a quoted group:

```
./push_swap 5 7 4 2 0
./push_swap "5 7 4" 2 0
./push_swap --simple 5 7 4 2 0
./push_swap "--simple 5 7 4" 2 0
./push_swap --bench --complex 5 7 4 2 0
```

| Flag | Meaning |
|---|---|
| `--simple` | force the O(n²) algorithm |
| `--medium` | force the O(n√n) algorithm |
| `--complex` | force the O(n log n) algorithm |
| `--adaptive` | choose by disorder (default when no strategy flag is given) |
| `--bench` | print statistics on **stderr** after sorting |

If several strategy flags are given, the **last one wins**.

### Output

- **stdout:** one operation per line, nothing else.
- **stderr, only with `--bench`:**

```
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 15
[bench] sa: 0 sb: 0 ss: 0 pa: 5 pb: 5
[bench] ra: 2 rb: 2 rr: 0 rra: 0 rrb: 1 rrr: 0
```

Because the statistics go to stderr, the operations can be piped to the checker without being polluted.

### Errors

`Error` followed by a newline is written on **stderr** (and nothing on stdout) for:

- an argument that is not an integer (`abc`, `12a`, `+`, `3.5`, an empty or blank string),
- a value outside the `int` range,
- a duplicate value (`1`, `+1` and `01` count as equal),
- an unknown `--flag`.

With no arguments, or with only flags, the program prints nothing. An already sorted input prints no operation.

### The checker (bonus)

```
./checker <integers...>
```

It reads the operations from standard input, one per line, executes them on the stack, and prints on stdout:

- `OK` if `a` is sorted and `b` is empty,
- `KO` otherwise.

It prints `Error` on stderr for invalid arguments (non integers, overflow, duplicates) and for an unknown or badly formatted instruction (an instruction with spaces around it is invalid). With no arguments it prints nothing.

```
$ ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
OK
$ ./checker 3 2 1 0
sa
rra
pb
KO
```

### Testing

```
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG     # OK / KO
./push_swap $ARG | wc -l                                         # number of operations

shuf -i 1-1000 -n 100 | tr '\n' ' ' > args.txt
./push_swap $(cat args.txt) | ./checker_linux $(cat args.txt)

valgrind --leak-check=full ./push_swap 5 4 3 2 1
```

We also used our own scripts (not part of the submission) to check every permutation of 2 to 5 numbers, inputs at several disorder levels, random inputs of 100 and 500 numbers, error cases, the `--bench` output and valgrind.

## Algorithms

### Preprocessing: ranks and disorder

**Ranks.** Each node's `index` is the count of values smaller than it. Since duplicates are rejected, the indices are exactly 0..n-1, and sorting the indices sorts the values. This costs O(n²) once, before any operation, so it is not part of the operation count.

**Disorder.** Before any move we compute the fraction of pairs that are out of order:

```
disorder = (number of pairs i < j with a[i] > a[j]) / (n(n-1)/2)
```

It is 0 for a sorted stack and 1 for a reversed one. For a random permutation each pair is out of order with probability 1/2, so the expected disorder is exactly **0.5**, with a standard deviation of about 3.4% for n = 100 and 1.5% for n = 500. Random inputs therefore fall close to the 0.5 threshold, on either side. This is computed once in O(n²) and never counted as an operation.

### Simple: selection sort, O(n²)

1. Find the smallest value left in `a`.
2. Bring it to the top with `ra` or `rra`, whichever is shorter.
3. `pb`.
4. Repeat until `a` is empty, then `pa` everything back.

*Complexity.* There are n pushes, and each needs at most n/2 rotations, so the cost is at most about n²/2 rotations plus 2n pushes and pulls: **O(n²)**. On average the element is at a random position, giving about n²/8 operations, which is what we measure (see below). *Space:* O(1) extra.

### Medium: chunk sort, O(n√n)

The ranks are split into k ≈ √n consecutive ranges (chunks) of size c = ⌈n / k⌉.

- **Phase 1 (a → b):** for each chunk in increasing order, scan `a`: if the top belongs to the current chunk, `pb`; otherwise `ra`. After the last chunk, `b` holds the chunks stacked in order, the biggest chunk on top, each chunk internally unordered.
- **Phase 2 (b → a):** repeat n times: find the biggest value in `b`, bring it to the top with `rb` or `rrb` (the shorter way), then `pa`. Taking the biggest first makes `a` end up ascending from the top.

*Complexity.* Phase 1 sweeps `a` once per chunk: at most k·n rotations plus n pushes. In phase 2 the next biggest value always sits inside the top chunk of `b`, so each of the n pulls costs at most about c = n/k rotations, giving n²/k. The total is at most

```
k·n + n²/k + 2n
```

which is minimized at k = √n, where both main terms equal n√n, so the cost is **O(n√n)**. Any k = constant × √n keeps the same class, which allows tuning the chunk count. *Space:* O(1) extra.

The bound is a worst case that proves the class; the measured counts are much lower.

<!-- TODO: if you implemented optimizations (rra in phase 1, a sliding window, rb to sink small values, rr/rrr merging, a tuned chunk count), describe them here and keep only what is true. -->

### Complex: radix sort (LSD), O(n log n)

It works on the ranks, one bit at a time, from the least significant bit. For each bit from 0 to ⌈log₂ n⌉ − 1:

1. Do n times: if that bit of the top element's rank is 0, `pb`; otherwise `ra`.
2. `pa` everything from `b` back to `a`.

*Correctness.* Each pass is a **stable partition** on one bit: pushing to `b` and pulling back reverses the order twice, so the relative order inside each group is kept. After the pass for bit k the stack is sorted by the lowest k+1 bits, so after the last bit it is fully sorted. A pass is skipped as soon as `a` is already sorted.

*Complexity.* There are ⌈log₂ n⌉ passes, each with n decisions (`pb` or `ra`) and at most n `pa`, so at most 2n operations per pass: at most 2n·⌈log₂ n⌉, which is **O(n log n)**. *Space:* O(1) extra.

Because the ranks are always exactly 0..n-1, the number of zero bits per pass never depends on the input order, so the operation count is the same for every random input of a given size.

### Adaptive

The disorder is measured before any move, then:

| Disorder | Method | Class |
|---|---|---|
| < 0.2 | simple (selection) | O(n²) |
| 0.2 to < 0.5 | medium (chunks) | O(n√n) |
| ≥ 0.5 | complex (radix) | O(n log n) |

*Rationale for the thresholds.* The 0.2 and 0.5 limits come from the subject. A stack with few misplaced elements (low disorder) needs few moves, so the quadratic method is acceptable there. A random stack has a disorder close to 0.5, and from that point on we use the method with a guaranteed O(n log n) cost whatever the input. The range in between uses the intermediate method.

*Upper bounds.* Measuring the disorder is a one-time O(n²) computation outside the operation count. In every regime the number of operations is bounded by the bound of the method chosen for that regime, which is the class the subject requires. The extra space is O(1) beyond the two stacks.

### Measured results

All figures are operation counts on random inputs (50 runs for each size), each run verified with the provided checker (50 out of 50 sorted correctly for every strategy).

| Strategy | n = 100 (min / avg / max) | tier | n = 500 (min / avg / max) | tier |
|---|---|---|---|---|
| `--simple` | 1241 / 1455 / 1591 | pass | 30421 / 32484 / 34674 | above the pass limit |
| `--medium` | 749 / 781 / 816 | good | 7226 / 7405 / 7521 | good |
| `--complex` | 1084 / 1084 / 1084 | good | 6784 / 6784 / 6784 | good |
| `--adaptive` | 752 / 908 / 1084 | good | 6784 / 6990 / 7496 | good |

Targets from the subject: for 100 numbers, under 2000 to pass, under 1500 for good and under 700 for excellent; for 500 numbers, under 12000 to pass, under 8000 for good and under 5500 for excellent.

Our default mode (`--adaptive`) reaches the **good** level for both sizes, in every run. We did not reach the excellent level: radix always costs 1084 and 6784 operations, and the chunk sort stays around 780 and 7400. `--simple` is a quadratic method meant for inputs with low disorder, so it is not expected to meet the random 500-number target.

**Effect of the disorder (n = 100, average operations):**

| Disorder | simple | medium | complex | adaptive uses |
|---|---|---|---|---|
| 5% | 494 | 598 | 1084 | simple (494) |
| 19% | 981 | 729 | 1084 | simple (981) |
| 30% | 1177 | 759 | 1084 | medium (759) |
| 49% | 1131 | 779 | 1084 | medium (779) |
| 50% | 1122 | 779 | 1084 | complex (1084) |
| 75% | 1079 | 768 | 1084 | complex (1084) |
| 100% | 297 | 825 | 1084 | complex (1084) |

The cost of the medium and complex strategies hardly depends on the disorder, while selection sort is only cheap when the input is nearly sorted (or exactly reversed, where each minimum sits at the bottom). We noticed that around 19% disorder our chunk sort is already cheaper than the selection sort, so the adaptive rule is a compromise imposed by the thresholds of the subject.

**Growth check** (random inputs, average operations):

| n | simple / n² | medium / (n√n) | complex / (n log₂ n) |
|---|---|---|---|
| 50 | 0.170 | 0.822 | 1.655 |
| 100 | 0.140 | 0.777 | 1.632 |
| 200 | 0.134 | 0.708 | 1.614 |
| 400 | 0.125 | 0.689 | 1.601 |
| 800 | 0.127 | 0.644 | 1.591 |

Each ratio stays bounded as n grows (flat for simple and complex, slowly decreasing for medium), which agrees with the claimed classes O(n²), O(n√n) and O(n log n).

### Limits and what we would improve

- The chunk sort does not reach the excellent level. Looking for the nearest chunk member from both ends of `a`, keeping `b` loosely ordered while pushing, and merging `rr`/`rrb` operations are the next optimizations to try.
- In the low-disorder regime, an insertion-style method that only moves the misplaced elements would beat both the selection and the chunk sort.

## Project structure

```
push_swap/
├── Makefile
├── README.md
├── includes/push_swap.h
├── libft/
├── ft_printf/
├── src/
│   ├── main.c
│   ├── parsing/    argument splitting, flags, validation, errors
│   ├── stack/      nodes, add front/back, clear, ranks, is_sorted
│   ├── ops/        core operations and the 11 push_swap instructions
│   ├── metrics/    disorder computation and --bench output
│   └── algos/      small cases, simple, medium, complex and the dispatcher
└── bonus/          checker (main, instruction execution, get_next_line)
```

## Contributions

<!-- TODO: fill this in honestly, one list per learner. Both learners must be able to explain every part of the code in the defense, and the list should match `git log`. -->

- **mochoubi:** TODO
- **midmhand:** TODO

We reviewed each other's code, and each of us can explain every file.

## Resources

### References

- push_swap subject (42 curriculum), version 1.2.
- Donald E. Knuth, *The Art of Computer Programming, Volume 3: Sorting and Searching*.
- Wikipedia: [Radix sort](https://en.wikipedia.org/wiki/Radix_sort), [Selection sort](https://en.wikipedia.org/wiki/Selection_sort), [Bucket sort](https://en.wikipedia.org/wiki/Bucket_sort), [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)), [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation).
- [Chunk-based sorting](https://deepwiki.com/nach131/push_swap/4.3-chunk-based-sorting) (DeepWiki page on an open-source push_swap), read to understand the chunk idea. Our implementation is our own.
- [COMP2401, Chapter 2: Data representation](https://people.scs.carleton.ca/~claurend/Courses/COMP2401/Notes/COMP2401_Ch2_DataRepresentation.pdf) (Carleton University), for binary representation and the bit operations used by radix sort.
- [Youcademy: data structures](https://youcademy.org/data-structures).
- Valgrind and GDB documentation.

### Tools

- NotebookLM, to turn the subject into mind maps and summaries.
- [Mermaid Live Editor](https://mermaid.live), to draw flowcharts and check our program flow.

### Use of AI

<!-- TODO: edit this section so that it states exactly how YOU used AI. The subject requires specifying for which tasks and which parts of the project. -->

AI (Claude) was used as a tutor and reviewer. We understand, tested and can explain everything below.

- **Understanding:** the project rules, the complexity classes (O(n²), O(n√n), O(n log n)), the disorder metric, radix sort and chunk sort.
- **Design:** the folder structure, the data structures (doubly linked list, `t_stack`, `t_state`), the parsing rules and the order of work.
- **Code review:** finding logic bugs in our argument parsing, linked-list operations, Makefile, sorting algorithms and bonus checker. We applied the fixes and re-tested them.
- **Generated or adapted code:** the `--bench` output code (writing to stderr), parts of the parsing helpers and the small-case routine, a test program for the stack operations, and the test scripts and input generators used to measure the results above.
- **Documentation:** Mermaid diagrams and a first draft of this README, which we reviewed and corrected.

Everything was checked by running it, with the provided checker and with valgrind.
