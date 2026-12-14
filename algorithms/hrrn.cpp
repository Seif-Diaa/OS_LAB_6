#include "algorithms.hpp"

using namespace std;

void run_hrrn(const SimulationInput &input, SimulationResult &res)
{
    int n = (int)input.processes.size();
    vector<bool> finished(n, false);

    int time = 0;
    int done = 0;

    while (done < n)
    {
        int best = -1;
        double best_ratio = -1.0;

        // pick the arrived process with the highest response ratio
        for (int i = 0; i < n; i++)
        {
            if (!finished[i] && input.processes[i].arrival <= time)
            {
                int wait = time - input.processes[i].arrival;
                int service = input.processes[i].service;
                double ratio = (double)(wait + service) / service;

                if (best == -1 || ratio > best_ratio)
                {
                    best = i;
                    best_ratio = ratio;
                }
            }
        }

        // cpu stays idle until a process arrives
        if (best == -1)
        {
            time++;
            continue;
        }

        // non-preemptive: run the chosen process until it finishes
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