# Warehouse-Order-Picking-Optimization

## Dynamic Programming (Held Karp Algorithm)

Example input:

```bash
8
0 37 20 13 13 7 24 16 27
37 0 17 24 24 30 13 21 10
20 17 0 7 9 13 4 6 7
13 24 7 0 6 14 11 3 14
13 24 9 6 0 20 11 3 16
7 30 13 14 20 0 17 17 20
24 13 4 11 11 17 0 8 9
16 21 6 3 3 17 8 0 13
27 10 7 14 16 20 9 13 0
```

Output:

```bash
Minimum distance: 80
Optimal route: 0 -> 5 -> 2 -> 8 -> 1 -> 6 -> 7 -> 4 -> 3 -> 0
```

Explanation:

```bash
8 - Number of location

Distance Matrix 9x9
0 37 20 13 13 7 24 16 27  - 0 Starting
37 0 17 24 24 30 13 21 10 - 1
20 17 0 7 9 13 4 6 7      - 2
13 24 7 0 6 14 11 3 14    - 3
13 24 9 6 0 20 11 3 16    - 4
7 30 13 14 20 0 17 17 20  - 5
24 13 4 11 11 17 0 8 9    - 6
16 21 6 3 3 17 8 0 13     - 7
27 10 7 14 16 20 9 13 0   - 8
```

## Brute Force

Example input:

```bash
Enter number of locations: 8
Enter distance matrix:
0 37 20 13 13 7 24 16 27
37 0 17 24 24 30 13 21 10
20 17 0 7 9 13 4 6 7
13 24 7 0 6 14 11 3 14
13 24 9 6 0 20 11 3 16
7 30 13 14 20 0 17 17 20
24 13 4 11 11 17 0 8 9
16 21 6 3 3 17 8 0 13
27 10 7 14 16 20 9 13 0
```

Output:

```bash
===== BRUTE FORCE RESULT =====
Minimum Distance: 80
Optimal Route: 0 -> 3 -> 4 -> 7 -> 6 -> 1 -> 8 -> 2 -> 5 -> 0-> 0
```

## Reproduce the experiment

Install Python 3, a C compiler (gcc or Apple Clang), and matplotlib:

```sh
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install matplotlib
python3 benchmark.py --analyse-only
```

This preserves the supplied MacBook results and generates `Results/summary.csv` and seven PNG charts. To run fresh experiments, use `python3 benchmark.py` (overwrites raw results; timing will change). Default is one worker; `--workers 8` enables concurrent tests. The 50/500/5000 datasets are nested prefixes of 5000 unique orders, each with ten items. Both algorithms receive identical inputs. First ten orders are independently checked with Brute Force. Picking time and productivity are estimates (one distance unit/s, five seconds/item); memory is calculated array payload, not peak RAM. CPU time is summed algorithm CPU time, not wall-clock time. DP is the reference for optimality rates and gaps.

All experiment and analysis functions are contained in benchmark.py. No separate analysis script or requirements file is needed.
