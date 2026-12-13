#include "algorithms.hpp"

using namespace std;

void run_fcfs(const SimulationInput &input, SimulationResult &res)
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

        while (remaining[picked] > 0 && time < res.last_instant)
        {
            res.timeline[picked][time] = '*';
            remaining[picked]--;
            time++;
        }

        done[picked] = true;
        completed++;
        res.finish_time[picked] = time;
    }
}