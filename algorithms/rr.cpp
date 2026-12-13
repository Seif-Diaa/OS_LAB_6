#include "algorithms.hpp"
#include <algorithm>
#include <queue>

void run_rr(const SimulationInput &input, int quantum, SimulationResult &res)
{
    int n = (int)input.processes.size();
    std::vector<int> remaining(n);
    for (int i = 0; i < n; i++)
    {
        remaining[i] = input.processes[i].service;
    }

    std::vector<bool> done(n, false);
    std::queue<int> ready;

    std::vector<int> order(n);
    for (int i = 0; i < n; i++)
    order[i];

    std::sort(order.begin(), order.end(), [&](int a, int b) {
        if (input.processes[a].arrival != input.processes[b].arrival)
            return input.processes[a].arrival < input.processes[b].arrival;
        return a < b;
    });

    int time = 0;
    int completed = 0;
    int next = 0;

    while (next < n && input.processes[order[next]].arrival <= time)
    {
        ready.push(order[next]);
        next++;
    }

    while (completed < n && time < res.last_instant)
    {
        if (ready.empty())
        {
            time++;
            while (next < n && input.processes[order[next]].arrival <= time)
            {
                ready.push(order[next]);
                next++;
            }
            continue;
        }

        int current = ready.front();
        ready.pop();

        int slice = std::min(quantum, remaining[current]);
        for (int k = 0; k < slice && time < res.last_instant; k++)
        {
            res.timeline[current][time] = '*';
            remaining[current]--;
            time++;

            while (next < n && input.processes[order[next]].arrival <= time)
            {
                ready.push(order[next]);
                next++;
            }
        }

        if (remaining[current] == 0)
        {
            res.finish_time[current] = time;
            done[current] = true;
            completed++;
        }
        else
        {
            ready.push(current);  
        }
    }

    for (int i = 0; i < n; i++)
        if (!done[i])
            res.finish_time[i] = res.last_instant;
}