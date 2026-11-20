*This project has been created as part of the 42 curriculum by mochoubi.*

# Libft — Your very first own library

## Description

**Libft** is the first project of the 42 curriculum. The goal is to build, from scratch, a static C library (`libft.a`) that reimplements a set of standard C library functions and adds a few extra utilities (string manipulation, file descriptor output, and linked lists). The library is then reused in later 42 projects, so it has to be correct, norm-compliant, and free of memory leaks.

The project is split into three parts:

1. **Libc functions**: re-creation of standard functions with the same prototypes and behavior as described in their man pages, prefixed with `ft_`.
2. **Additional functions**: useful functions that are not in the libc, or exist in a different form (`ft_substr`, `ft_split`, `ft_itoa`, etc.).
3. **Linked list**: a small API built around the `t_list` structure to manipulate singly linked lists.

Through this project I practiced pointers, memory management (`malloc`/`free`), overlapping memory handling, `char` vs `unsigned char` casting, file descriptors and the `write` system call, function pointers, Makefiles, and the use of `ar` to build a static library.

## Instructions

### Requirements

- A C compiler (`cc`, `gcc` or `clang`)
- `make`
- `ar` (the use of `libtool` is forbidden)

### Compilation

Every `.c` file is compiled with `-Wall -Wextra -Werror`. The library `libft.a` is created at the root of the repository.

```bash
make          # builds libft.a
make clean    # removes the object files
make fclean   # removes the object files and libft.a
make re       # fclean + all
```

### Usage in your own project

1. Include the header in your source file:

```c
#include "libft.h"
```

2. Compile your program and link it with the library:

```bash
cc -Wall -Wextra -Werror main.c -L. -lft -o my_program
```

### Example

```c
#include "libft.h"

int main(void)
{
    char    **words;
    int     i;

    words = ft_split("Hello 42 world", ' ');
    if (!words)
        return (1);
    i = 0;
    while (words[i])
    {
        ft_putendl_fd(words[i], 1);
        free(words[i]);
        i++;
    }
    free(words);
    return (0);
}
```

### Testing against the system functions

Some functions (`strlcpy`, `strlcat`, `bzero`) are not included by default in glibc. To compare them with the system version on Linux, include `<bsd/string.h>` and compile with `-lbsd`.

## Technical choices

- No global variables.
- Helper functions are declared `static` to restrict their scope to their own file.
- All files are at the root of the repository, and no unused file is submitted.
- The library is built with `ar`, never with `libtool`.
- The `restrict` qualifier is not used in prototypes, and `-std=c99` is not used.
- `ft_calloc`: if `nmemb` or `size` is `0`, a unique pointer that can be passed to `free()` is returned.
- Character classification functions (`ft_isalpha`, `ft_isdigit`, `ft_isalnum`, `ft_isascii`, `ft_isprint`) return `1` if the character matches and `0` otherwise.
- `ft_memmove` handles overlapping memory areas by copying forwards or backwards depending on the addresses, while `ft_memcpy` does not.
- Bytes are handled as `unsigned char` in the `mem*` functions and comparisons, to avoid sign problems.

## Library description

### Part 1: Libc functions

| Function | Description |
|---|---|
| `ft_isalpha` | Checks for an alphabetic character |
| `ft_isdigit` | Checks for a digit (0 to 9) |
| `ft_isalnum` | Checks for an alphanumeric character |
| `ft_isascii` | Checks whether the value fits in the ASCII set |
| `ft_isprint` | Checks for a printable character |
| `ft_strlen` | Computes the length of a string |
| `ft_memset` | Fills a memory area with a constant byte |
| `ft_bzero` | Sets a memory area to zero |
| `ft_memcpy` | Copies a memory area (no overlap) |
| `ft_memmove` | Copies a memory area (overlap safe) |
| `ft_strlcpy` | Size-bounded string copy |
| `ft_strlcat` | Size-bounded string concatenation |
| `ft_toupper` | Converts a letter to uppercase |
| `ft_tolower` | Converts a letter to lowercase |
| `ft_strchr` | Finds the first occurrence of a character in a string |
| `ft_strrchr` | Finds the last occurrence of a character in a string |
| `ft_strncmp` | Compares two strings up to `n` characters |
| `ft_memchr` | Finds a byte in a memory area |
| `ft_memcmp` | Compares two memory areas |
| `ft_strnstr` | Finds a substring within the first `len` characters of a string |
| `ft_atoi` | Converts a string to an integer |
| `ft_calloc` | Allocates zero-initialized memory (uses `malloc`) |
| `ft_strdup` | Duplicates a string (uses `malloc`) |

### Part 2: Additional functions

| Function | Description | External functions |
|---|---|---|
| `ft_substr` | Returns a substring of `s` starting at `start`, with a maximum length `len` | `malloc` |
| `ft_strjoin` | Returns the concatenation of `s1` and `s2` as a new string | `malloc` |
| `ft_strtrim` | Returns a copy of `s1` without the characters of `set` at the beginning and the end | `malloc` |
| `ft_split` | Splits `s` using `c` as a delimiter; returns a NULL-terminated array of strings | `malloc`, `free` |
| `ft_itoa` | Converts an integer to a string (negative numbers handled) | `malloc` |
| `ft_strmapi` | Applies `f(index, char)` to each character and returns the new string | `malloc` |
| `ft_striteri` | Applies `f(index, &char)` to each character of a string | None |
| `ft_putchar_fd` | Writes a character to a file descriptor | `write` |
| `ft_putstr_fd` | Writes a string to a file descriptor | `write` |
| `ft_putendl_fd` | Writes a string followed by a newline to a file descriptor | `write` |
| `ft_putnbr_fd` | Writes an integer to a file descriptor | `write` |

### Part 3: Linked list

The following structure is declared in `libft.h`:

```c
typedef struct s_list
{
    void            *content;
    struct s_list   *next;
} t_list;
```

| Function | Description | External functions |
|---|---|---|
| `ft_lstnew` | Creates a new node with the given content | `malloc` |
| `ft_lstadd_front` | Adds a node at the beginning of the list | None |
| `ft_lstsize` | Counts the number of nodes in the list | None |
| `ft_lstlast` | Returns the last node of the list | None |
| `ft_lstadd_back` | Adds a node at the end of the list | None |
| `ft_lstdelone` | Frees the content of a node with `del`, then frees the node (not the next one) | `free` |
| `ft_lstclear` | Deletes and frees a node and all its successors, then sets the list pointer to NULL | `free` |
| `ft_lstiter` | Applies `f` to the content of each node | None |
| `ft_lstmap` | Creates a new list by applying `f` to each node's content; uses `del` if an allocation fails | `malloc`, `free` |

### Files

```
.
├── Makefile
├── README.md
├── libft.h
└── ft_*.c
```

## Resources

### Official documentation

- [The GNU C Library Reference Manual](https://sourceware.org/glibc/manual/2.42/html_mono/libc.html): official glibc documentation
- [Linux man pages: memmove(3)](https://linux.die.net/man/3/memmove)
- [Wikipedia](https://en.wikipedia.org/wiki/Main_Page): general reference for concepts
- [Makefile Tutorial By Example](https://makefiletutorial.com/#getting-started)

### Articles, tutorials and discussions

**Memory and overlap**
- [Memory overlap in C: CS50 Stack Exchange](https://cs50.stackexchange.com/questions/14615/memory-overlap-in-c)
- [How is memcpy.c supposed to react to memory overlap? : Stack Overflow](https://stackoverflow.com/questions/77324340/how-is-memcpy-c-supposed-to-react-to-memory-overlap)
- [C memmove Tutorial: Safe Memory Moving with Practical Examples : ZetCode](https://zetcode.com/clang/memmove/)
- [C memchr() Function : CodeToFun](https://codetofun.com/c/string/function/memchr)
- [COMP2401: Pointers and Memory Management (Carleton University)](https://people.scs.carleton.ca/~claurend/Courses/COMP2401/Notes/COMP2401_Ch3_PointersAndMemoryManagement.pdf)

**Types and casting**
- [Differences in Casting: char vs. unsigned char : Stack Overflow](https://stackoverflow.com/questions/77666908/differences-in-casting-char-vs-unsigned-char)
- [Safe Type Casting: Unsigned Char to Char in C : DEV Community](https://dev.to/paradane/safe-type-casting-unsigned-char-to-char-in-c-paradane-204c)
- [_Generic in C : DEV Community](https://dev.to/pauljlucas/generic-in-c-i48)

**Strings**
- [CS107 Lecture 04: Strings (Stanford)](https://web.stanford.edu/class/archive/cs/cs107/cs107.1224/lectures/04/04-Strings.pdf)
- [C library function strncpy : TutorialsPoint](https://www.tutorialspoint.com/c_standard_library/c_function_strncpy.htm)

**File descriptors and system calls**
- [What are file descriptors, explained in simple terms? : Stack Overflow](https://stackoverflow.com/questions/5256599/what-are-file-descriptors-explained-in-simple-terms)
- [System Calls in Operating System Explained : phoenixNAP KB](https://phoenixnap.com/kb/system-call)

**Debugging**
- [Debugging Tools : C Tutorial (Swiftorial)](https://www.swiftorial.com/tutorials/programming_languages/c/debugging/debugging_tools/)
- [Segmentation Fault (SIGSEGV) vs Bus Error (SIGBUS) : GeeksforGeeks](https://www.geeksforgeeks.org/c/segmentation-fault-sigsegv-vs-bus-error-sigbus/)

**Tools**
- [Excalidraw](https://excalidraw.com/): used to draw diagrams of memory and linked lists

### Use of AI

AI was used as a learning and support tool, not to write the project's code for me. It was used for:

- Understanding concepts (memory overlap, `char` vs `unsigned char`, file descriptors, linked list pointer handling)
- Explaining compiler errors and debugging approaches
- Drafting and structuring this README

All the code of the library was written, tested, and understood by me.
