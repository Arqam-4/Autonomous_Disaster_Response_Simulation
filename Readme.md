# Autonomous Disaster Response Simulation

![A run of the simulation: requests are reported, then assigned to robots](docs/images/run-start.png)

A C++ simulation of rescue robots in a disaster-struck city. Robots travel
a road network that can be blocked and reopened. They manage battery
against charging stations that can go down. They get assigned to rescue
requests by urgency.

## Quickstart

```bash
git clone https://github.com/Arqam-4/Autonomous_Disaster_Response_Simulation.git
cd Autonomous_Disaster_Response_Simulation
mkdir -p Output
cmake -B build
cmake --build build
./build/rescue
```

The `Output` folder (capital O) is where the CSV log is written. Create it
before the first run, or the program prints a warning and runs without a log.

The run ends with a final statistics block. On the default scenario it
reports 60 requests completed, none failed and none pending:

![Final statistics of the default scenario](docs/images/final-stats.png)

## What is this?

This project simulates a fleet of rescue robots working a disaster zone.
Each step, the system fires scheduled events, such as a road blocking or
a station going down. It activates new rescue requests, moves robots, and
gives waiting requests to the nearest capable robot with enough battery.
It is for anyone studying graph pathfinding, priority scheduling, or
discrete event simulation. It replaces tracing these algorithms by hand
with a runnable, inspectable model.

## Key features

- Dijkstra pathfinding with a binary heap. It reroutes a robot the moment
  its planned road gets blocked.
- Battery-aware assignment. A robot is only given a request it can reach,
  finish, and still get to a charger after.
- Six ready-made scenario files. They range from a small working case to
  stress tests with up to 105 locations and 550 steps.
- A full CSV log of every step, plus final per-robot stats. A run can be
  checked or replayed later without rereading console output.

## Prerequisites

- A C++17 compiler. Run `g++ --version` (or `clang++ --version`). It
  should support C++17 (GCC 7+, Clang 5+).
- CMake 3.13 or newer. Run `cmake --version` to check.

## Installation

Build with CMake (shown above), or compile directly with g++:

```bash
g++ -std=c++17 -I src -o rescue src/main.cpp \
    src/File_I/*.cpp src/ENVIRONMENT/*.cpp src/DS/*.cpp src/SIMULATION/*.cpp
```

`-I src` is required: the headers include each other as `File_I/...`
and `ENVIRONMENT/...`. `src/main.cpp` is listed on its own. It is not
matched again by a wildcard. Compiling it twice causes a duplicate
`main()` linker error.

## Usage

Run the built binary:

```bash
./build/rescue
```

The program reads the scenario path set inside `src/main.cpp`. By
default this is `data/scenario_provided.txt`. That path, and the log path
`Output/test.csv`, are worked out from the location of `main.cpp` when the
program is compiled. Rebuild if you move the project folder.

The program runs the simulation to completion, prints a step-by-step log,
writes the same log to the CSV file, and prints final statistics at the
end. Each CSV row has the columns `step,category,id,detail`:

![First rows of the CSV log](docs/images/csv-log.png)

## Configuration

Simulation behavior is set by `PARAM` lines at the top of the scenario
file, not by command-line flags:

| Parameter | Meaning |
|---|---|
| `max_steps` | Hard limit on simulation steps |
| `speed` | Roads a robot moves per step |
| `battery_per_cost_unit` | Battery used per unit of road cost travelled |
| `battery_per_work_step` | Battery used per step while performing a request |
| `recharge_per_step` | Battery gained per step while recharging |

To run a different scenario, change the file path in `src/main.cpp` to
point at another file in `data/`, then rebuild.

## Examples

Six scenario files ship in `data/`, growing from a minimum working case to
two stress tests:

| File | Locations | Roads | Robots | Requests | Events | Step limit |
|---|---|---|---|---|---|---|
| `scenario_provided.txt` | 56 | 117 | 12 | 60 | 20 | 250 |
| `scenario_1.txt` | 60 | 130 | 14 | 75 | 22 | 300 |
| `scenario_2.txt` | 68 | 150 | 16 | 85 | 26 | 350 |
| `scenario_3.txt` | 78 | 170 | 18 | 95 | 30 | 420 |
| `scenario_4.txt` | 100 | 200 | 20 | 110 | 30 | 500 |
| `scenario_5.txt` | 105 | 222 | 22 | 120 | 38 | 550 |

Scenario file format, in order: `PARAM`, `LOCATIONS`, `CONNECTIONS`,
`ROBOTS`, `REQUESTS`, `EVENTS`, then `END`. Lines starting with `#` and
blank lines are ignored. This is the start of `scenario_provided.txt`:

![The start of the default scenario file](docs/images/scenario-input.png)

## How it works

- **Map:** the city is a graph stored as an adjacency list
  (`src/ENVIRONMENT`). Road status lives in one shared table. A block
  event updates both directions at once.
- **Pathfinding:** Dijkstra's algorithm with a binary min-heap finds the
  cheapest route. It runs again whenever a robot's planned road gets
  blocked.
- **Requests:** pending requests sit in a min-heap. They are ordered by
  urgency, then report time, then id. The most urgent request is always
  served next.
- **Assignment:** each step, every pending request is matched to the
  nearest available robot. That robot must have the right skill and
  enough battery for the trip plus a return to a charger.
- **Step loop:** each step applies due events, activates new requests,
  moves and works and recharges robots, completes finished work, assigns
  pending requests, and updates batteries. This order is fixed.

Project layout:

```
src/
  File_I/       input parsing and validation
  DS/           PathStack, MinHeap, ReqArr
  ENVIRONMENT/  map, graph, Dijkstra, reachability
  SIMULATION/   step loop, dispatcher, state manager, logging
  main.cpp      entry point
data/           scenario input files
Output/         CSV log written by each run (create it first)
```

## Troubleshooting

- **`Warning: the log file ... Output/test.csv could not be opened`:** the
  `Output` folder does not exist. Create it with `mkdir -p Output`. On
  Linux and macOS the name is case-sensitive, so `output` will not work.
  The simulation still runs, but writes no CSV.
- **`fatal error: File_I/...: No such file or directory`:** you compiled
  with g++ and left out `-I src`. Use the build command under
  Installation.
- **Duplicate `main()` linker error:** you compiled `src/main.cpp` twice,
  usually by adding a `src/*.cpp` wildcard alongside it. Use the build
  command above, which lists `main.cpp` once.
- **"Terminated" printed immediately:** the scenario file failed
  validation (bad counts, non-contiguous ids, unknown references, or a
  missing `END` line). Check the console message printed just above it.
- **CMake fails below version 3.13:** update CMake, or compile directly
  with the g++ command under Installation instead.

## Roadmap

- Command-line flag to pick a scenario file instead of editing
  `src/main.cpp`.
- Optional visual/GUI view of the simulation (currently console-only by
  design).

## Contributing

Issues and pull requests are welcome. Keep new code inside the existing
`src/` module boundaries (`File_I`, `DS`, `ENVIRONMENT`, `SIMULATION`) and
match the project's C++17 style.

## License

Released under the [MIT License](LICENSE).
