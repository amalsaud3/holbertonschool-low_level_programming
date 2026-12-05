# Valgrind Analysis

Command used: `valgrind --leak-check=full --track-origins=yes ./programs/<name>`

## 1. aliasing_example
- **Error:** Invalid read of size 4 (use-after-free).
- **Object:** the 4-byte heap block from `malloc(sizeof(int))` (line 11), pointed to by `first` and `alias`.
- **Cause:** `free(first)` ended the block's lifetime. `alias` still held the same address (`free` does not change pointers), so `*alias` read freed memory (dangling pointer). Output was garbage (`1642134007`), not 100.

## 2. crash_example
- **Error:** Invalid write of size 4 (heap buffer overflow).
- **Object:** the 4-byte block allocated at crash_example.c:7.
- **Cause:** Valgrind says the address is "0 bytes after a block of size 4". `number[1]` is bytes 4..7, one int past the end of a block that only has index 0. The block was freed correctly, so there is no leak. The program exited with code 0, so no crash does not mean no bug.

## 3. heap_example
- **Error 1:** Invalid write of size 4 at heap_example.c:11. The address is "0 bytes after a block of size 40". `numbers[10]` is one element past the valid range 0..9.
- **Error 2:** 40 bytes in 1 block definitely lost. **Leak due to lost ownership:** `free(numbers)` is never called, and when `main` returns the only pointer (`numbers`, on the stack) is destroyed, so no pointer to the block remains.

## 4. stack_example
- **Error:** Conditional jump or move depends on uninitialised value(s), plus "Use of uninitialised value of size 8" (5 errors total).
- **Object:** the local variable `value` (stack, `main` frame), declared at line 4 and never written. `--track-origins=yes` points to it.
- **Cause:** `printf("%d", value)` reads it. The errors appear inside printf internals (`__vfprintf_internal`, `_itoa_word`) because that is where the uninitialised value is used in branches. All 5 errors come from the one variable. There is no heap use here.

## AI explanation that was incorrect
(Edit this section with what the AI actually said.)
- **What the AI said:** the 5 errors in stack_example mean 5 different bugs, or that there is a bug inside printf.
- **Why it is wrong:** there is one bug, one uninitialised variable `value`. printf only reports where the bad value is used.
- **Correction:** one root cause (line 4), five reports.
