#include "algorithms.hpp"
#include <queue>

using namespace std;

void run_hrrn(const SimulationInput &input, SimulationResult &res)
{
    int n = (int)input.processes.size();
    vector<int> remaining(n);
    for (int i = 0; i < n; i++)
    {
        remaining[i] = input.processes[i].service;
    }

    vector<bool> done(n, false);

    int time = 0;
    int completed = 0;

    while (completed < n && time < res.last_instant)
    {
        int current = -1;
        double best_ratio = -1.0;

        for (int i = 0; i < n; i++)
        {
            if (done[i] || input.processes[i].arrival > time)
                continue;

            double wait = (double)(time - input.processes[i].arrival);
            double ratio = (wait + input.processes[i].service) / input.processes[i].service;

            if (current == -1 || ratio > best_ratio)
            {
                current = i;
                best_ratio = ratio;
            }
        }

        if (current == -1)
        {
            time++;
            continue;
        }

        while (remaining[current] > 0 && time < res.last_instant)
        {
            res.timeline[current][time] = '*';
            remaining[current]--;
            time++;
        }

        done[current] = true;
        completed++;
        res.finish_time[current] = time;
    }

    for (int i = 0; i < n; i++)
        if (!done[i])
            res.finish_time[i] = res.last_instant;
}