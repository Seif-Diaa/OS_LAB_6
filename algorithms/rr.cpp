#include "algorithms.hpp"
#include <algorithm>
#include <queue>

using namespace std;

#include <queue>

using namespace std;

void run_rr(const SimulationInput &input, int quantum, SimulationResult &res)
{
    int n = (int)input.processes.size();
    vector<int> rem(n);
    vector<bool> added(n, false);

    for (int i = 0; i < n; i++)
    {
        rem[i] = input.processes[i].service;
    }

    queue<int> ready;
    int time = 0;
    int done = 0;

    // add any processes arriving at t = 0
    for (int i = 0; i < n; i++)
    {
        if (!added[i] && input.processes[i].arrival <= time)
        {
            ready.push(i);
            added[i] = true;
        }
    }

    while (done < n)
    {
        // cpu stays idle until a process arrives
        if (ready.empty())
        {
            time++;
            for (int i = 0; i < n; i++)
            {
                if (!added[i] && input.processes[i].arrival <= time)
                {
                    ready.push(i);
                    added[i] = true;
                }
            }
            continue;
        }

        int cur = ready.front();
        ready.pop();

        int run_time = (rem[cur] < quantum) ? rem[cur] : quantum;

        // run for one quantum and enqueue new arrivals after each tick
        for (int k = 0; k < run_time; k++)
        {
            if (time < input.last_instant)
            {
                res.timeline[cur][time] = '*';
            }
            rem[cur]--;
            time++;

            for (int i = 0; i < n; i++)
            {
                if (!added[i] && input.processes[i].arrival <= time)
                {
                    ready.push(i);
                    added[i] = true;
                }
            }
        }

        if (rem[cur] == 0)
        {
            res.finish_time[cur] = time;
            done++;
        }
        else
        {
            // push back after any processes that arrived during this turn
            ready.push(cur);
        }
    }
}