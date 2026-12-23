# Day 4: CPU Scheduling

## Read
- [ ] OSTEP ch 7–9 (Scheduling intro, MLFQ, Lottery/proportional share) *(optional reading; ch 7 covered in class)*
- [x] Linux CFS/EEVDF idea: run whoever has had the least CPU (weighted)
- [ ] CFS details: virtual runtime, red-black tree *(catch-up, light)*
- [ ] `man 7 sched`, `chrt` *(catch-up, light)*
- [x] `nice`

## Build
Mini-project `sched_sim.c`: read jobs from a file such as `jobs.txt`:
```
# name arrival burst
A 0 8
B 1 4
C 2 9
D 3 5
```
- [x] FIFO
- [ ] SJF *(done by hand, not in code)*
- [ ] STCF *(needs arrival times → catch-up)*
- [x] Round-Robin (quantum q)
- [ ] MLFQ *(catch-up)*
- [ ] Arrival times + reading jobs from a file *(catch-up)*
- [x] Timeline output and average turnaround/response time per policy

- [x] Stretch: run two CPU-bound processes with different `nice` values pinned to one core
(`taskset -c 0`) and check their CPU shares against the weight table. (90% / 9.6% ✅)

## Extra (not in README)
- [x] Time-sharing, the running/ready/sleeping states, seeing them in `top`

> Carried over: STCF, arrival times and MLFQ, to a later interview-review session (concept-level).

## Done when
- [ ] All 5 policies implemented, with results matching OSTEP's homework examples
- [x] You can explain why RR is good for response time and bad for turnaround time
