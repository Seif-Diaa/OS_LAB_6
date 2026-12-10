#ifndef COMMON_H
#define COMMON_H

#include <string>
#include <vector>

enum Mode { TRACE, STATS };

enum PolicyType {
  FCFS = 1,
  RR = 2,
  SPN = 3,
  SRT = 4,
  HRRN = 5,
  FB1 = 6,
  FB2I = 7,
  AGING = 8
};

/**
 * @brief Scheduling policy entry parsed from the input policy list.
 */
struct Policy {
  PolicyType type;
  int quantum; ///< Used by RR and Aging; 0 for policies without a quantum.
};

/**
 * @brief Input attributes for a single process.
 */
struct Process {
  int id; ///< 0-based input order index, used for tie-breaking.
  char name;
  int arrival;
  int service;  ///< Total CPU burst needed (policies 1-7).
  int priority; ///< Initial priority (policy 8 - Aging).
};

/**
 * @brief Complete simulation input read from stdin.
 */
struct SimulationInput {
  Mode mode;
  std::vector<Policy> policies;
  int last_instant;
  std::vector<Process> processes;
};

/**
 * @brief Holds the timeline grid and timing metrics produced by one policy run.
 */
struct SimulationResult {
  std::string policy_label;
  int last_instant;
  std::vector<Process> processes;
  std::vector<std::vector<char>>
      timeline; ///< timeline[i][t]: '*' running, '.' waiting, ' ' inactive.
  std::vector<int> finish_time;
  std::vector<int> turnaround;
  std::vector<double> norm_turn;
};

/**
 * @brief Reads and parses the mode, policies, timeline limit, and processes
 * from stdin.
 * @return Populated SimulationInput structure.
 */
SimulationInput parse_input();

/**
 * @brief Builds the header label for a policy (e.g., "FCFS", "RR-4", "Aging").
 * @param policy Policy specification.
 * @return Policy name string matching the required output format.
 */
std::string get_policy_label(const Policy &policy);

/**
 * @brief Initializes an empty SimulationResult sized to the input processes and
 * timeline.
 * @param input Parsed simulation input.
 * @param policy Policy being simulated.
 * @return SimulationResult with blank timeline slots and zeroed stats arrays.
 */
SimulationResult create_result(const SimulationInput &input,
                               const Policy &policy);

/**
 * @brief Fills ready-queue waiting slots ('.') for each process.
 * @param res Result already marked with '*' for running slots.
 * @param processes_finish False for Aging since processes do not terminate.
 */
void fill_waiting_dots(SimulationResult &res, bool processes_finish = true);

/**
 * @brief Computes turnaround and normalized turnaround times from finish times.
 * @param res Result with finish_time populated for all processes.
 */
void calculate_stats(SimulationResult &res);

/**
 * @brief Dispatches a single scheduling policy and finalizes its timeline and
 * stats.
 * @param input Parsed simulation input.
 * @param policy Policy to execute.
 * @return Completed SimulationResult ready for printing.
 */
SimulationResult dispatch_algorithm(const SimulationInput &input,
                                    const Policy &policy);

/**
 * @brief Prints the trace timeline table to stdout.
 * @param res Completed simulation result.
 */
void print_trace(const SimulationResult &res);

/**
 * @brief Prints the stats table and mean values to stdout.
 * @param res Completed simulation result.
 */
void print_stats(const SimulationResult &res);

/**
 * @brief Prints either the trace or stats output depending on the selected
 * mode.
 * @param res Completed simulation result.
 * @param mode Output mode (TRACE or STATS).
 */
void print_result(const SimulationResult &res, Mode mode);

#endif