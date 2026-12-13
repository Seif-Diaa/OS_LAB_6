#include "algorithms.hpp"
#include <algorithm>
#include <queue>

using namespace std;

void run_fb1(const SimulationInput &input, SimulationResult &res)
{
    int n = (int)input.processes.size();
    vector<int> remaining(n);
    for (int i = 0; i < n; i++)
    {
        remaining[i] = input.processes[i].service;
    }

    vector<bool> done(n, false);

    vector<queue<int>> ready;
    ready.emplace_back();

    vector<pair<int, int>> order(n);
    for (int i = 0; i < n; i++)
        order[i] = {input.processes[i].arrival, i};
    sort(order.begin(), order.end());

    int time = 0;
    int completed = 0;
    int next = 0;

    while (next < n && input.processes[order[next].second].arrival <= time)
    {
        ready[0].push(order[next].second);
        next++;
    }

    while (completed < n && time < res.last_instant)
    {
        int active = -1;
        for (int L = 0; L < (int)ready.size(); L++)
        {
            if (!ready[L].empty())
            {
                active = L;
                break;
            }
        }

        if (active == -1)
        {
            time++;
            while (next < n && input.processes[order[next].second].arrival <= time)
            {
                ready[0].push(order[next].second);
                next++;
            }
            continue;
        }

        int current = ready[active].front();
        ready[active].pop();

        res.timeline[current][time] = '*';
        remaining[current]--;
        time++;

        while (next < n && input.processes[order[next].second].arrival <= time)
        {
            ready[0].push(order[next].second);
            next++;
        }

        if (remaining[current] == 0)
        {
            res.finish_time[current] = time;
            done[current] = true;
            completed++;
        }
        else
        {
            int newLevel = active + 1;
            if (newLevel >= (int)ready.size())
                ready.emplace_back();
            ready[newLevel].push(current);
        }
    }

    for (int i = 0; i < n; i++)
        if (!done[i])
            res.finish_time[i] = res.last_instant;
}