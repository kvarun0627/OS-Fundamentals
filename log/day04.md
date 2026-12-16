# Day 4: CPU Scheduling

## Built
- `sched.c`: a scheduler simulator (all jobs arrive at time 0). It runs FIFO and
  Round Robin (any time slice), prints a letter timeline (`ABCABC...`), and reports each
  job's response and turnaround times plus the averages.

## Did
- `spin.c` (an endless loop) pinned to one core with `taskset -c 0`: 2 spins → 50% each,
  3 → 33% each (seen in `top`). An unpinned spin got its own whole core (100%), because
  I have 12 cores.
- `nice -n 10`: a normal spin vs a nice spin on one core → **90% vs 9.6%**.

## Learned
- One core runs one process at a time. With more runnable processes than cores, the
  kernel **time-slices**: run one for a few ms, pause it, save its state, load another.
  Switching = **context switch**. The code that picks who runs next = **scheduler**.
  That's why output order after fork is unpredictable.
- Process states: **running** (on a CPU), **ready** (waiting for a turn), **sleeping/
  blocked** (waiting for a timer, keyboard, disk...). Most processes sleep most of the time
  (`top`: 63 tasks, 4 running).
- Measures: **turnaround** = finish − arrival (when is it done?), **response** =
  first run − arrival (how fast does it react?).
- **FIFO**: simple, but a long job in front makes everyone wait (**convoy effect**).
  A=100, B=10, C=10 → avg turnaround 110.
- **SJF** (shortest first): best avg turnaround (50 for the same jobs), but it needs to
  know each job's length in advance, which real kernels can't.
- **Round Robin**: everyone gets a short slice in turn → great response, worse
  turnaround (A, B, C = 5 each: SJF resp 5 / turn 10, RR resp 1 / turn 14).
  Smaller slice → better response, worse turnaround, and more context-switch overhead.
  That's why real slices are a few ms, not microseconds.
- **Linux (CFS → EEVDF)**: track how much CPU each process has had, and run the one
  that's furthest behind (fairness). Interactive programs sleep a lot, so they're
  "behind" when they wake → instant response without knowing the future.
- **nice** (-20 greedy ... 19 very nice) sets a weight: nice 0 = 1024, nice 10 = 110 →
  1024/(1024+110) ≈ 90% vs 10%. Nice processes get less, but are never starved.

## Interview Qs I can answer
1. How does an OS run many processes on few CPUs? What is a context switch?
2. Why not make time slices extremely small?
3. FIFO vs SJF vs Round Robin: the trade-offs? Why can't a real OS do SJF?
4. Turnaround vs response time: which matters for which kind of program?
5. How does the Linux scheduler decide who runs next? What does `nice` do?
