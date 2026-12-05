# Memory Maps Analysis

> Note: no Makefile was provided in the repo, so I added a simple one in `programs/` (gcc -Wall -Wextra -pedantic -g).

Addresses below are illustrative (they change on every run). What matters is which pointers hold the same address.

## Stack vs Heap

| | Stack | Heap |
|---|---|---|
| Holds | local variables, pointer variables themselves | blocks from `malloc` |
| Lifetime | until the function returns | until `free()` (or program exit) |
| Freed by | automatic | the programmer |

A pointer variable (e.g. `int *first`) lives on the stack. The block it points to lives on the heap. They have different lifetimes.

## Program 1: stack_example.c

```c
int value;
printf("Value: %d\n", value);
```

| Step | Stack (main frame) | Heap |
|---|---|---|
| main entry | `value` = indeterminate (never written) | empty |
| printf | printf reads `value` | empty |
| return | frame destroyed, `value` ends | empty |

- `value` is stack memory, lifetime: from main entry to `return`.
- It was never initialized, so the output is whatever bytes were in that stack slot. Not guaranteed to be 0.
- No heap use, no aliasing.

## Program 2: heap_example.c

```c
int *numbers = malloc(10 * sizeof(int));
numbers[10] = 42;
return (0);
```

| Step | Stack | Heap |
|---|---|---|
| after malloc | `numbers` = 0xA000 | block at 0xA000, 40 bytes (indexes 0..9) |
| `numbers[10] = 42` | unchanged | writes 4 bytes at 0xA000 + 40, **outside** the block |
| return | `numbers` destroyed | block at 0xA000 **still allocated** |

- `numbers` (stack) lifetime: until `main` returns.
- The heap block should live until `free(numbers)`, but `free` is never called. After `return`, no pointer to 0xA000 exists, so it is a memory leak (40 bytes).
- Valid indexes are 0 to 9. Index 10 is one element past the end: invalid write of size 4.
- No aliasing: only `numbers` points to the block.

## Program 3: crash_example.c

```c
int *number = malloc(sizeof(int));
number[1] = 25;
free(number);
```

| Step | Stack | Heap |
|---|---|---|
| after malloc | `number` = 0xB000 | block at 0xB000, 4 bytes (index 0 only) |
| `number[1] = 25` | unchanged | writes 4 bytes at 0xB004, **outside** the block |
| after free | `number` = 0xB000 (dangling, not NULL) | block released |
| return | `number` destroyed | nothing leaked |

- Heap block lifetime: from `malloc` to `free(number)`.
- `number` (stack) still holds 0xB000 after `free`. `free` does not change the pointer.
- Only index 0 is valid. Index 1 is invalid write of size 4.

## Program 4: aliasing_example.c


```c
*first = 100;
alias = first;
free(first);
printf("Alias value: %d\n", *alias);
```

| Step | Stack | Heap |
|---|---|---|
| after malloc | `first` = 0xC000, `alias` uninitialized | block 0xC000 (4 bytes) |
| `*first = 100` | same | block holds 100 |
| `alias = first` | `first` = 0xC000, `alias` = 0xC000 | same block, now **two pointers** to it |
| `free(first)` | `first` = 0xC000, `alias` = 0xC000 (both dangling) | block released |
| `*alias` | reads 0xC000 | invalid read of size 4 (use-after-free) |

- Aliasing: `first` and `alias` are two different stack variables with the **same value**. Freeing through one invalidates the other.
- The heap block lifetime ends at `free(first)`. `alias` is not updated, so reading `*alias` afterwards is a use-after-free.

## AI Mistake Documented

**What the AI said:** for `crash_example.c`, the AI explained that `number[1] = 25` writes into a neighboring object and the program crashes with a segmentation fault. For `aliasing_example.c`, it said that after `free(first)` the pointer `alias` becomes NULL.

**Why it was wrong:**
1. `crash_example` does not necessarily crash. `malloc(4)` returns a block inside heap memory the process owns, so the write at offset 4 usually lands in mapped memory and the program exits normally. It is still undefined behavior, and Valgrind reports "Invalid write of size 4". Not crashing does not mean correct.
2. `free()` takes the pointer by value. It cannot change `first` or `alias`. Both keep the address 0xC000 and become dangling pointers.

**Correction:** I changed the maps so that after `free` both pointers still show 0xC000, marked dangling, and I described `crash_example` as an invalid write that may or may not crash.


## Ownership Summary
- `aliasing_example`: `first` owns the heap block and must free it exactly once. `alias` is a non-owning copy of the address. After `free(first)`, both are dangling.
- `crash_example`: `number` owns the 4-byte block and frees it correctly. The bug is the write past its end, not ownership.
- `heap_example`: `numbers` owns the 40-byte block, but `free` is never called. The owner is destroyed at return, so the block is leaked.
- `stack_example`: no heap memory. `value` lives in `main`'s stack frame and ends when `main` returns.
- Stack memory never survives function return: every local variable above ends at `return`.

## How AI Was Used
I used an AI tool to draft memory maps and interpret Valgrind output, then compared each claim with the code and my own runs. I treated its output as a hypothesis, not as authority.

## Ownership Summary
- `aliasing_example`: `first` owns the heap block and must free it exactly once. `alias` is a non-owning copy of the address. After `free(first)`, both are dangling.
- `crash_example`: `number` owns the 4-byte block and frees it correctly. The bug is the write past its end, not ownership.
- `heap_example`: `numbers` owns the 40-byte block, but `free` is never called. The owner is destroyed at return, so the block is leaked.
- `stack_example`: no heap memory. `value` lives in `main`'s stack frame and ends when `main` returns.
- Stack memory never survives function return: every local variable above ends at `return`.

## How AI Was Used
I used an AI tool to draft memory maps and interpret Valgrind output, then compared each claim with the code and my own runs. I treated its output as a hypothesis, not as authority.

## Ownership Summary
- `aliasing_example`: `first` owns the heap block and must free it exactly once. `alias` is a non-owning copy of the address. After `free(first)`, both are dangling.
- `crash_example`: `number` owns the 4-byte block and frees it correctly. The bug is the write past its end, not ownership.
- `heap_example`: `numbers` owns the 40-byte block, but `free` is never called. The owner is destroyed at return, so the block is leaked.
- `stack_example`: no heap memory. `value` lives in `main`'s stack frame and ends when `main` returns.
- Stack memory never survives function return: every local variable above ends at `return`.

## How AI Was Used
I used an AI tool to draft memory maps and interpret Valgrind output, then compared each claim with the code and my own runs. I treated its output as a hypothesis, not as authority.
