# Day 4: CPU Scheduling

## Read
- OSTEP ch 7–9 (Scheduling intro, MLFQ, Lottery/proportional share)
- Linux CFS (virtual runtime, red-black tree), and **EEVDF**, the default since kernel 6.6
- `man 7 sched`, `chrt`, `nice`

## Build
Mini-project `sched_sim.c`: read jobs from a file such as `jobs.txt`:
```
# name arrival burst
A 0 8
B 1 4
C 2 9
D 3 5
```
Simulate **FIFO, SJF, STCF, Round-Robin (quantum q), MLFQ**. Output an ASCII Gantt chart and
the average turnaround and response time for each policy, e.g. `./bin/sched_sim rr 2 jobs.txt`.

Stretch: run two CPU-bound processes with different `nice` values pinned to one core
(`taskset -c 0`) and check that their CPU shares match the CFS/EEVDF weight table.

## Done when
- [ ] All 5 policies implemented, with results matching OSTEP's homework examples
- [ ] You can explain why RR is good for response time and bad for turnaround time
