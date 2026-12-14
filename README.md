# OS Lab 6 — CPU Scheduling Simulator

A C++17 simulator for eight classic CPU scheduling algorithms, supporting both timeline visualization (`trace`) and performance metrics (`stats`).

## Implemented Algorithms

| ID | Policy | Type | Notes |
|----|--------|------|-------|
| 1 | **FCFS** (First Come First Serve) | Non-preemptive | Ties broken by arrival/input order |
| 2 | **RR** (Round Robin) | Preemptive | Requires quantum `q` (`2-q`) |
| 3 | **SPN** (Shortest Process Next) | Non-preemptive | Selects shortest service time |
| 4 | **SRT** (Shortest Remaining Time) | Preemptive | Preempts on shorter remaining time |
| 5 | **HRRN** (Highest Response Ratio Next) | Non-preemptive | Ratio = `(waiting + service) / service` |
| 6 | **FB-1** (Feedback, `q = 1`) | Preemptive | Multi-level queues; demotes only if another process is waiting |
| 7 | **FB-2i** (Feedback, `q = 2^i`) | Preemptive | Level `i` uses quantum `2^i` |
| 8 | **Aging** | Preemptive | Xinu-style priority aging; requires quantum `q` (`8-q`), `trace` mode only |

## Project Structure

```text
OS_LAB_6/
├── main.cpp                  # Entry point (parse -> dispatch -> print)
├── common.hpp                # Shared structs and helper declarations
├── common.cpp                # Input parser, dispatcher, stats & output printers
├── algorithms/
│   ├── algorithms.hpp        # Declarations for all 8 scheduling functions
│   ├── fcfs.cpp
│   ├── rr.cpp
│   ├── spn.cpp
│   ├── srt.cpp
│   ├── hrrn.cpp
│   ├── fb1.cpp
│   ├── fb2i.cpp
│   └── aging.cpp
├── testcases/                # Provided input/output test files
├── Makefile
└── README.md
```

## Build & Run

### Build
```bash
make
```
*(On Windows with MinGW, run `mingw32-make` instead.)*

To clean build artifacts:
```bash
make clean
```

### Run
The program reads from `stdin` and prints to `stdout`:
```bash
./lab6 < testcases/01a-input.txt
```

## Input Format

1. **Mode:** `trace` or `stats`
2. **Policies:** Comma-separated policy IDs, with `-q` for RR and Aging (e.g., `1,2-4,6,8-1`)
3. **Last instant:** Total simulation timeline length
4. **Process count:** Number of processes `N`
5. **Processes (`N` lines):** `<name>,<arrival_time>,<service_time_or_initial_priority>`

## Output Modes

* **`trace`:** Displays each process's timeline from `0` to `last_instant - 1`:
  * `*` — Running on CPU
  * `.` — Waiting in ready queue
  * ` ` — Not yet arrived or already finished
* **`stats`:** Prints `Finish`, `Turnaround`, and `NormTurn` for each process along with the mean `Turnaround` and mean `NormTurn`.

## Testing

Run all test cases in `testcases/` against their expected outputs:

```bash
for infile in testcases/*-input.txt; do
    outfile="${infile%-input.txt}-output.txt"
    name=$(basename "$infile" -input.txt)
    if ./lab6 < "$infile" | diff --strip-trailing-cr -u "$outfile" - > /dev/null; then
        echo "[PASS] $name"
    else
        echo "[FAIL] $name"
    fi
done
```