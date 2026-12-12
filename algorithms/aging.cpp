#include "algorithms.hpp"

using namespace std;

void run_aging(const SimulationInput &input, int quantum, SimulationResult &res)
{
    int n = (int)input.processes.size();
    vector<int> prio(n);
    vector<bool> added(n, false);

    for (int i = 0; i < n; i++)
    {
        prio[i] = input.processes[i].priority;
    }

    // ready list keeps waiting processes in fifo order for tie-breaking
    vector<int> ready;
    int time = 0;
    int cur = -1;

    // add any processes arriving at t = 0
    for (int i = 0; i < n; i++)
    {
        if (!added[i] && input.processes[i].arrival <= time)
        {
            ready.push_back(i);
            added[i] = true;
        }
    }

    while (time < input.last_instant)
    {
        // age every process currently waiting in the ready list
        for (int i = 0; i < (int)ready.size(); i++)
        {
            prio[ready[i]]++;
        }

        // reset the previously running process to its initial priority
        if (cur != -1)
        {
            prio[cur] = input.processes[cur].priority;
            ready.push_back(cur);
            cur = -1;
        }

        // cpu stays idle if nobody has arrived yet
        if (ready.empty())
        {
            time++;
            for (int i = 0; i < n; i++)
            {
                if (!added[i] && input.processes[i].arrival <= time)
                {
                    ready.push_back(i);
                    added[i] = true;
                }
            }
            continue;
        }

        // scan the whole ready list and pick the first highest-priority process
        int best_pos = 0;
        for (int i = 1; i < (int)ready.size(); i++)
        {
            if (prio[ready[i]] > prio[ready[best_pos]])
            {
                best_pos = i;
            }
        }

        cur = ready[best_pos];
        ready.erase(ready.begin() + best_pos);

        // run the chosen process for one quantum
        for (int k = 0; k < quantum && time < input.last_instant; k++)
        {
            res.timeline[cur][time] = '*';
            time++;

            for (int i = 0; i < n; i++)
            {
                if (!added[i] && input.processes[i].arrival <= time)
                {
                    ready.push_back(i);
                    added[i] = true;
                }
            }
        }
    }
}