#include <stdio.h>

//here every job was added at the time zero only!
int min(int a,int b)
{
    if(a>b)
    {
        return b;
    }
    return a;
}

struct job {
    char name;
    int burst;       // total time it needs
    int remaining;   // time it still needs
    int first_run;   // when it first got the CPU (-1 = not yet)
    int finish;      // when it finished
};

// Put every job back to "not started yet"
void reset(struct job jobs[], int n) {
    for (int i = 0; i < n; i++) {
        jobs[i].remaining = jobs[i].burst;
        jobs[i].first_run = -1;
        jobs[i].finish = 0;
    }
}

// Print each job's numbers and the averages
void report(struct job jobs[], int n) {
    double total_resp = 0, total_turn = 0;
    for (int i = 0; i < n; i++) {
        printf("  %c: response %d, turnaround %d\n", jobs[i].name, jobs[i].first_run, jobs[i].finish);
        total_resp += jobs[i].first_run;
        total_turn += jobs[i].finish;
    }
    printf("  avg response %.1f, avg turnaround %.1f\n", total_resp / n, total_turn / n);
}

// FIFO: run each job fully, in order. (Already done, so read it to understand.)
void fifo(struct job jobs[], int n) {
    int time = 0;
    printf("  timeline: ");
    for (int i = 0; i < n; i++) {
        jobs[i].first_run = time;
        for (int t = 0; t < jobs[i].burst; t++)
            printf("%c", jobs[i].name);      // one letter per time unit
        time += jobs[i].burst;
        jobs[i].finish = time;
    }
    printf("\n");
}

// Round Robin: each job runs for at most 'slice' units, then the next one goes
void rr(struct job jobs[], int n, int slice) {
    int time = 0;
    int done = 0;                    // how many jobs have finished
    printf("  timeline: ");
    while (done < n) 
    {               // keep going round until all are done
        for (int i = 0; i < n; i++) 
        {
            if (jobs[i].remaining == 0)
                continue;            // already finished, skip it

            // TODO 1: if this job has never run before (first_run is -1),
            //         record that it first ran at 'time'
            if(jobs[i].first_run == -1)
            {
                jobs[i].first_run = time;
            }

            // TODO 2: decide how long it runs this turn: 'slice' units,
            //         OR less if it needs less than a slice to finish.
            //         Then: print its name once per unit, add that to 'time',
            //         and subtract it from 'remaining'.
            int rem_time = min(slice,jobs[i].remaining);
            for (int t = 0; t < rem_time; t++)
                printf("%c", jobs[i].name);

            jobs[i].remaining -= rem_time;
            time += rem_time;
            
            // TODO 3: if 'remaining' is now 0, the job is finished:
            //         record its finish time and increase 'done'
            if(jobs[i].remaining == 0)
            {
                done++;
                jobs[i].finish = time;
            }
        }
    }
    printf("\n");
}

int main(void) {
    struct job jobs[] = { {.name = 'A', .burst = 100},
                      {.name = 'B', .burst = 10},
                      {.name = 'C', .burst = 10} };
    int n = 3;

    printf("FIFO\n");
    reset(jobs, n);
    fifo(jobs, n);
    report(jobs, n);

    printf("RR (slice 1)\n");
    reset(jobs, n);
    rr(jobs, n, 1);
    report(jobs, n);

    return 0;
}