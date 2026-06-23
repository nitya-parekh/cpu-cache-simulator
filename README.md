# CPU Scheduler and Cache Hierarchy Simulator

This project is a C++ simulator that shows how a CPU scheduler works together with a multi-level memory system. It combines Shortest Job First (SJF) scheduling with a 4-tier cache hierarchy made up of L1, L2, L3, and RAM to demonstrate how task execution and memory access affect system performance.

## Features
* **SJF Scheduling:** Automatically sorts incoming tasks to minimize average wait time.
* **Cache Cascade:** Simulates real-time memory lookups from L1 down to RAM with distinct latency penalties.
* **FIFO Eviction:** Enforces strict First-In-First-Out eviction and memory promotion.
* **Live Visualization:** Prints the cycle-by-cycle state of the L1 cache directly to the terminal.

## Architecture & Constraints
* **Language:** C++ (Standard Library only, no external simulation frameworks).
* **L1 Cache:** 32 slots, 4-cycle latency.
* **L2 Cache:** 128 slots, 12-cycle latency.
* **L3 Cache:** 512 slots, 40-cycle latency.
* **RAM:** Unlimited, 200-cycle latency.

## How to Run
This program requires no external dependencies. The input data must be provided in a plain text file named `input.txt` located in the same directory as the source code.