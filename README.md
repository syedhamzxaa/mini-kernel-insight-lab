# Mini Kernel Insight Lab

Operating Systems semester project (4th semester), done as a group project with classmates. It's a menu-driven C program that
simulates a few of the things an OS kernel does, so you can try them out from the terminal.

## Modules
1. **Memory manager** (`Memory/`) - a page table with allocate / free / print status. Allocation is all-or-nothing: if there aren't enough free pages, the pages already taken are rolled back. The table is saved to `memory.db`.
2. **File system** (`filesys/`) - a simple in-memory file table (create, delete, list) saved to `filesystem.db`.
3. **CPU scheduler** (`cpu_scheduling/`) - FCFS, SJF and Round Robin. You enter the PID, arrival time and burst time of each process.
4. **Process simulation** (`process/`) - uses `fork()` to create a child that asks the memory manager for pages, does some fake work, and exits.
5. **Thread simulation** (`thread/`) - starts a `pthread` that prints 5 ticks and exits.

## Build and run
It uses `fork()`, `wait()` and `pthread`, so it needs Linux (or WSL / macOS).

```
gcc main.c Memory/memory.c filesys/filesys.c process/process.c thread/thread.c cpu_scheduling/scheduler.c -o kernel -lpthread
./kernel
```

The `.db` files are created in the folder you run it from.

## Notes / limitations
- Everything is a simulation, nothing touches real memory or files
- Input is read with `scanf` without much checking, so typing letters where a number is expected will break it
- The process simulation doesn't free the child's pages when it exits (that line is commented out in `process.c`)
