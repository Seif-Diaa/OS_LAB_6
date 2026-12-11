#include "algorithms.hpp"

void run_fcfs(const SimulationInput &input, SimulationResult &result)
{
    int n = (int)input.processes.size();
    std::vector<int> remaining(n);
    for (int i = 0; i < n; i++)
    {
        remaining[i] = input.processes[i].service;
    }

    std::vector<bool> done(n, false);
    int time = 0;
    int completed = 0;

    while (completed < n && time < result.last_instant)
    {
        int picked = -1;
        for (int i = 0; i < n; i++)
        {
            if (done[i] || input.processes[i].arrival > time)
                continue;

            if (picked == -1 || input.processes[i].arrival < input.processes[picked].arrival ||
                (input.processes[i].arrival == input.processes[picked].arrival && i < picked))
                picked = i;
        }

        if (picked == -1)
        {
            time++;
            continue;
        }

        while (remaining[picked] > 0 && time < result.last_instant)
        {
            result.timeline[picked][time] = '*';
            remaining[picked]--;
            time++;
        }

        done[picked] = true;
        completed++;
        result.finish_time[picked] = time;
    }
}