# Crash Report: crash_example.c

## Description
`crash_example` allocates 4 bytes and writes to `number[1]`, outside the block. When I ran it, it exited with code 0 (no segmentation fault). Valgrind reports "Invalid write of size 4 ... 0 bytes after a block of size 4 alloc'd" at crash_example.c:7. So the program is faulty even though it does not visibly crash on my machine.

## Memory involved
Heap memory. `number` (stack) holds the address of a 4-byte heap block. Only index 0 is valid.

## Root cause
`malloc(sizeof(int))` gives 4 bytes (indexes 0 only). `number[1] = 25` writes 4 bytes at offset +4, which is past the end of the block. Category of undefined behavior: out-of-bounds write (heap buffer overflow).

## Causal chain
1. `malloc(4)` returns pointer P to a 4-byte block.
2. `number[1]` is `*(P + 1)`, i.e. address P + 4.
3. P + 4 is outside the allocation, so the write is invalid by the C standard.
4. The write may land in allocator padding or the next chunk's metadata. That corrupts memory silently.
5. A segmentation fault happens only if the address is unmapped. Here the address is inside the mapped heap, so the CPU allowed it and the process did not crash. A crash would come later (for example in `free`, if allocator metadata was corrupted) or not at all.

## Why the access is invalid
The pointer arithmetic leaves the object's lifetime/bounds. The allocator only guarantees the 4 requested bytes. Writing beyond them is undefined behavior regardless of whether it crashes.

## AI suggestions evaluated
- Correct: "out-of-bounds write on the heap".
- Incorrect/misleading: any claim that this always causes a segmentation fault. It did not here (exit code 0). Segfault is not guaranteed for UB.
- Speculative: "it overwrites a neighboring variable". The neighbor is allocator metadata or padding, not a named variable.
(Edit this section to match what the AI you used actually said.)

## Suggested fix (optional)
Allocate enough space: `malloc(2 * sizeof(int))`, or only use `number[0]`.

## Why a segfault is deterministic
A segmentation fault is not random. The CPU raises it when an access touches an address with no valid page mapping (or wrong permissions). Given the same address and the same page table, the result is always the same. Here the address P + 4 lies in a mapped heap page, so no fault occurs. Writing far beyond the heap, or through a corrupted pointer, would fault every time.

## Why a segfault is deterministic
A segmentation fault is not random. The CPU raises it when an access touches an address with no valid page mapping (or wrong permissions). Given the same address and the same page table, the result is always the same. Here the address P + 4 lies in a mapped heap page, so no fault occurs. Writing far beyond the heap, or through a corrupted pointer, would fault every time.

## Why a segfault is deterministic
A segmentation fault is not random. The CPU raises it when an access touches an address with no valid page mapping (or wrong permissions). Given the same address and the same page table, the result is always the same. Here the address P + 4 lies in a mapped heap page, so no fault occurs. Writing far beyond the heap, or through a corrupted pointer, would fault every time.
