# Memory Management Simulation using FIFO with Reference Count

## Overview

This project simulates virtual memory management using a FIFO page replacement policy enhanced with reference counting.

The program processes a sequence of memory accesses and simulates page loading, page replacement, dirty page handling, and memory statistics.

## Features

- Virtual memory simulation
- FIFO page replacement
- Reference count based replacement
- Dirty page tracking
- Debug mode to display frame table
- Page fault statistics
- Disk write statistics

## Algorithm

- Every newly loaded page gets a reference count of 3.
- Every 4 memory accesses, all reference counts are decremented (minimum 0).
- On every page hit, the reference count is incremented (maximum 10).
- FIFO is used among pages whose reference count is 0.
- If no page has reference count 0, reference counts are decremented until one becomes 0.

## Project Structure

```
main.c
main.h
Makefile
README.md
.gitignore
sample_input.txt
```

## Compilation

```bash
make
```

or

```bash
gcc main.c -o prog04
```

## Execution

```bash
./prog04 20 12 5 sample_input.txt d
```

### Arguments

| Argument | Description |
|----------|-------------|
| VirtualMemory | Power of 2 for virtual memory |
| PageSize | Power of 2 for page size |
| PhysicalMemory | Number of frames |
| Input File | Memory trace |
| d/n | Debug or Normal mode |

## Sample Input

```
356780 r
354779 w
600710 r
800980 r
200679 w
100392 r
589370 r
355480 r
100561 w
200009 r
589680 w
801030 w
80001 r
5006 w
1008015 w
```

## Statistics

The program displays:

- Memory Accesses
- Page Faults
- Pages Written to Disk

## Concepts Used

- Virtual Memory
- Paging
- Frames
- FIFO Page Replacement
- Reference Counting
- Dirty Bit
- Dynamic Memory Allocation
- File Handling

## Language

C

## Platform

Linux (GCC)
