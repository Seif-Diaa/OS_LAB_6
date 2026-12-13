#include "algorithms.hpp"

using namespace std;

void run_spn(const SimulationInput &input, SimulationResult &res)
{
    int n = (int)input.processes.size();
    vector<bool> finished(n, false);

    int time = 0;
    int done = 0;

    while (done < n)
    {
        int best = -1;

        // find the arrived process with the shortest service time
        for (int i = 0; i < n; i++)
        {
            if (!finished[i] && input.processes[i].arrival <= time)
            {
                if (best == -1)
                {
                    best = i;
                }
                else if (input.processes[i].service < input.processes[best].service)
                {
                    best = i;
                }
                else if (input.processes[i].service == input.processes[best].service &&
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

        // non-preemptive: run the chosen process all the way to completion
        int service = input.processes[best].service;
        for (int k = 0; k < service; k++)
        {
            if (time < input.last_instant)
            {
                res.timeline[best][time] = '*';
            }
            time++;
        }

        res.finish_time[best] = time;
        finished[best] = true;
        done++;
    }
}