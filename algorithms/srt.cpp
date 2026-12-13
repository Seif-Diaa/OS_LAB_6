#include "algorithms.hpp"

using namespace std;

void run_srt(const SimulationInput &input, SimulationResult &res)
{
    int n = (int)input.processes.size();
    vector<int> rem(n);

    for (int i = 0; i < n; i++)
    {
        rem[i] = input.processes[i].service;
    }

    int time = 0;
    int done = 0;

    while (done < n)
    {
        int best = -1;

        // find the arrived process with the smallest remaining time
        for (int i = 0; i < n; i++)
        {
            if (rem[i] > 0 && input.processes[i].arrival <= time)
            {
                if (best == -1)
                {
                    best = i;
                }
                else if (rem[i] < rem[best])
                {
                    best = i;
                }
                else if (rem[i] == rem[best] &&
                         input.processes[i].arrival < input.processes[best].arrival)
                {
                    // break ties using earlier arrival time
                    best = i;
                }
            }
        }

        // cpu stays idle until a process arrives
        if (best == -1)
        {
            time++;
            continue;
        }

        // run for 1 time unit so a shorter arrival can preempt on the next tick
        if (time < input.last_instant)
        {
            res.timeline[best][time] = '*';
        }
        rem[best]--;
        time++;

        if (rem[best] == 0)
        {
            res.finish_time[best] = time;
            done++;
        }
    }
}