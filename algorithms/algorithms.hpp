
#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP

#include "common.hpp"

/**
 * @brief First Come First Serve (non-preemptive).
 * @param input Parsed simulation input.
 * @param res Pre-initialized result to populate with '*' marks and finish times.
 */
void run_fcfs(const SimulationInput& input, SimulationResult& res);

/**
 * @brief Round Robin with a fixed time quantum.
 * @param input Parsed simulation input.
 * @param quantum Time slice allocated per turn.
 * @param res Pre-initialized result to populate with '*' marks and finish times.
 */
void run_rr(const SimulationInput& input, int quantum, SimulationResult& res);

/**
 * @brief Shortest Process Next (non-preemptive).
 * @param input Parsed simulation input.
 * @param res Pre-initialized result to populate with '*' marks and finish times.
 */
void run_spn(const SimulationInput& input, SimulationResult& res);

/**
 * @brief Shortest Remaining Time (preemptive).
 * @param input Parsed simulation input.
 * @param res Pre-initialized result to populate with '*' marks and finish times.
 */
void run_srt(const SimulationInput& input, SimulationResult& res);

/**
 * @brief Highest Response Ratio Next (non-preemptive).
 * @param input Parsed simulation input.
 * @param res Pre-initialized result to populate with '*' marks and finish times.
 */
void run_hrrn(const SimulationInput& input, SimulationResult& res);

/**
 * @brief Feedback scheduling with fixed quantum q = 1 at every queue level.
 * @param input Parsed simulation input.
 * @param res Pre-initialized result to populate with '*' marks and finish times.
 */
void run_fb1(const SimulationInput& input, SimulationResult& res);

/**
 * @brief Feedback scheduling with quantum q = 2^i at queue level i.
 * @param input Parsed simulation input.
 * @param res Pre-initialized result to populate with '*' marks and finish times.
 */
void run_fb2i(const SimulationInput& input, SimulationResult& res);

/**
 * @brief Xinu-style priority scheduling with aging.
 * @param input Parsed simulation input (uses each process's initial priority).
 * @param quantum Time interval between rescheduling steps.
 * @param res Pre-initialized result to populate with '*' marks up to last_instant.
 */
void run_aging(const SimulationInput& input, int quantum, SimulationResult& res);

#endif // ALGORITHMS_HPP