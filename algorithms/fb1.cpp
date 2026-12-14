#include "algorithms.hpp"

#include <queue>

using namespace std;

void run_fb1(const SimulationInput &input, SimulationResult &res)
{
    int n = (int)input.processes.size();
    vector<int> rem(n);
    vector<bool> added(n, false);

    for (int i = 0; i < n; i++)
    {
        rem[i] = input.processes[i].service;
    }

    // queues[i] holds processes at priority level i (quantum = 1 for all levels)
    vector<queue<int>> queues(1);

    int time = 0;
    int done = 0;

    // add any processes arriving at t = 0
    for (int i = 0; i < n; i++)
    {
        if (!added[i] && input.processes[i].arrival <= time)
        {
            queues[0].push(i);
            added[i] = true;
        }
    }

    while (done < n)
    {
        // find the highest-priority (lowest index) non-empty queue
        int lvl = -1;
        for (int i = 0; i < (int)queues.size(); i++)
        {
            if (!queues[i].empty())
            {
                lvl = i;
                break;
            }
        }

        // cpu stays idle until a process arrives
        if (lvl == -1)
        {
            time++;
            for (int i = 0; i < n; i++)
            {
                if (!added[i] && input.processes[i].arrival <= time)
                {
                    queues[0].push(i);
                    added[i] = true;
                }
            }
            continue;
        }

        int cur = queues[lvl].front();
        queues[lvl].pop();

        // run for 1 time unit
        if (time < input.last_instant)
        {
            res.timeline[cur][time] = '*';
        }
        rem[cur]--;
        time++;

        // enqueue new arrivals into queue 0 before deciding demotion
        for (int i = 0; i < n; i++)
        {
            if (!added[i] && input.processes[i].arrival <= time)
            {
                queues[0].push(i);
                added[i] = true;
            }
        }

        if (rem[cur] == 0)
        {
            res.finish_time[cur] = time;
            done++;
        }
        else
        {
            // only demote if another process is waiting in any queue
            bool has_waiting = false;
            for (int i = 0; i < (int)queues.size(); i++)
            {
                if (!queues[i].empty())
                {
                    has_waiting = true;
                    break;
                }
            }

            int next_lvl = has_waiting ? (lvl + 1) : lvl;
            if (next_lvl >= (int)queues.size())
            {
                queues.push_back(queue<int>());
            }
            queues[next_lvl].push(cur);
        }
    }
}