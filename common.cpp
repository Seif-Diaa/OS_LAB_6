#include "common.hpp"
#include "algorithms.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

static string trim(const string &s)
{
    int start = 0;
    int end = (int)s.size();

    while (start < end && isspace((unsigned char)s[start]))
    {
        start++;
    }
    while (end > start && isspace((unsigned char)s[end - 1]))
    {
        end--;
    }

    return s.substr(start, end - start);
}

static vector<string> split(const string &line, char seprator)
{
    vector<string> parts;
    stringstream ss(line);
    string item;

    while (getline(ss, item, seprator))
    {
        parts.push_back(trim(item));
    }

    return parts;
}

SimulationInput parse_input()
{
    SimulationInput input;
    string line;

    // Line 1: output mode ("trace" or "stats")
    getline(cin, line);
    input.mode = (trim(line) == "trace") ? TRACE : STATS;

    // Line 2: comma-separated policies, optionally with "-quantum"
    getline(cin, line);
    vector<string> policy_tokens = split(line, ',');
    for (int i = 0; i < (int)policy_tokens.size(); i++)
    {
        string token = policy_tokens[i];
        if (token.empty())
        {
            continue;
        }

        Policy p;
        size_t dash = token.find('-');
        if (dash == string::npos)
        {
            p.type = (PolicyType)stoi(token);
            p.quantum = 0;
        }
        else
        {
            p.type = (PolicyType)stoi(token.substr(0, dash));
            p.quantum = stoi(token.substr(dash + 1));
        }
        input.policies.push_back(p);
    }

    // Line 3: simulation end instant
    getline(cin, line);
    input.last_instant = stoi(trim(line));

    // Line 4: number of processes
    getline(cin, line);
    int num_processes = stoi(trim(line));

    // Lines 5+: name,arrival,service_or_priority
    for (int i = 0; i < num_processes; i++)
    {
        getline(cin, line);
        vector<string> fields = split(line, ',');

        Process proc;
        proc.id = i;
        proc.name = fields[0][0];
        proc.arrival = stoi(fields[1]);
        proc.service = stoi(fields[2]);
        proc.priority = proc.service; // Third field represents initial priority in Aging
        input.processes.push_back(proc);
    }

    return input;
}

string get_policy_label(const Policy &policy)
{
    switch (policy.type)
    {
    case FCFS:
        return "FCFS";
    case RR:
        return "RR-" + to_string(policy.quantum);
    case SPN:
        return "SPN";
    case SRT:
        return "SRT";
    case HRRN:
        return "HRRN";
    case FB1:
        return "FB-1";
    case FB2I:
        return "FB-2i";
    case AGING:
        return "Aging";
    }
    return "";
}

SimulationResult create_result(const SimulationInput &input, const Policy &policy)
{
    int n = (int)input.processes.size();

    SimulationResult res;
    res.policy_label = get_policy_label(policy);
    res.last_instant = input.last_instant;
    res.processes = input.processes;
    res.timeline.assign(n, vector<char>(input.last_instant, ' '));
    res.finish_time.assign(n, 0);
    res.turnaround.assign(n, 0);
    res.norm_turn.assign(n, 0.0);

    return res;
}

void fill_waiting_dots(SimulationResult &res, bool processes_finish)
{
    int n = (int)res.processes.size();

    for (int i = 0; i < n; i++)
    {
        int start = res.processes[i].arrival;
        if (start < 0)
        {
            start = 0;
        }

        int end = res.last_instant;
        if (processes_finish && res.finish_time[i] > 0 && res.finish_time[i] < end)
        {
            end = res.finish_time[i];
        }

        for (int t = start; t < end; t++)
        {
            if (res.timeline[i][t] == ' ')
            {
                res.timeline[i][t] = '.';
            }
        }
    }
}

void calculate_stats(SimulationResult &res)
{
    int n = (int)res.processes.size();

    for (int i = 0; i < n; i++)
    {
        res.turnaround[i] = res.finish_time[i] - res.processes[i].arrival;
        if (res.processes[i].service > 0)
        {
            res.norm_turn[i] = (double)res.turnaround[i] / res.processes[i].service;
        }
    }
}

SimulationResult dispatch_algorithm(const SimulationInput &input, const Policy &policy)
{
    SimulationResult res = create_result(input, policy);

    switch (policy.type)
    {
    case FCFS:
        run_fcfs(input, res);
        break;
    case RR:
        run_rr(input, policy.quantum, res);
        break;
    case SPN:
        run_spn(input, res);
        break;
    case SRT:
        run_srt(input, res);
        break;
    case HRRN:
        run_hrrn(input, res);
        break;
    case FB1:
        run_fb1(input, res);
        break;
    case FB2I:
        run_fb2i(input, res);
        break;
    case AGING:
        run_aging(input, policy.quantum, res);
        break;
    }

    if (policy.type == AGING)
    {
        fill_waiting_dots(res, false);
    }
    else
    {
        fill_waiting_dots(res, true);
        calculate_stats(res);
    }

    return res;
}

void print_trace(const SimulationResult &res)
{
    int n = (int)res.processes.size();
    string divider(2 * res.last_instant + 8, '-');

    // Policy label padded to 6 chars, followed by repeating 0..9 time markers
    cout << left << setw(6) << res.policy_label << right;
    for (int t = 0; t <= res.last_instant; t++)
    {
        cout << (t % 10) << ' ';
    }
    cout << '\n'
         << divider << '\n';

    for (int i = 0; i < n; i++)
    {
        cout << res.processes[i].name << "     ";
        for (int t = 0; t < res.last_instant; t++)
        {
            cout << '|' << res.timeline[i][t];
        }
        cout << "| \n";
    }

    cout << divider << "\n\n";
}

void print_stats(const SimulationResult &res)
{
    int n = (int)res.processes.size();
    double sum_turnaround = 0.0;
    double sum_norm_turn = 0.0;

    for (int i = 0; i < n; i++)
    {
        sum_turnaround += res.turnaround[i];
        sum_norm_turn += res.norm_turn[i];
    }

    double mean_turnaround = (n > 0) ? (sum_turnaround / n) : 0.0;
    double mean_norm_turn = (n > 0) ? (sum_norm_turn / n) : 0.0;

    cout << res.policy_label << '\n';

    cout << "Process    |";
    for (int i = 0; i < n; i++)
    {
        cout << "  " << res.processes[i].name << "  |";
    }
    cout << '\n';

    cout << "Arrival    |";
    for (int i = 0; i < n; i++)
    {
        cout << setw(3) << res.processes[i].arrival << "  |";
    }
    cout << '\n';

    cout << "Service    |";
    for (int i = 0; i < n; i++)
    {
        cout << setw(3) << res.processes[i].service << "  |";
    }
    cout << " Mean|\n";

    cout << "Finish     |";
    for (int i = 0; i < n; i++)
    {
        cout << setw(3) << res.finish_time[i] << "  |";
    }
    cout << "-----|\n";

    cout << "Turnaround |";
    for (int i = 0; i < n; i++)
    {
        cout << setw(3) << res.turnaround[i] << "  |";
    }
    cout << fixed << setprecision(2) << setw(5) << mean_turnaround << "|\n";

    cout << "NormTurn   |";
    for (int i = 0; i < n; i++)
    {
        cout << fixed << setprecision(2) << setw(5) << res.norm_turn[i] << '|';
    }
    cout << fixed << setprecision(2) << setw(5) << mean_norm_turn << "|\n\n";
}

void print_result(const SimulationResult &res, Mode mode)
{
    if (mode == TRACE)
    {
        print_trace(res);
    }
    else
    {
        print_stats(res);
    }
}