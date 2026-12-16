# Warehouse Order Picking Optimization
Compare nearest-neighbour Greedy and recursive memoized Held–Karp DP on 5, 10 and 24 distinct pick locations, excluding depot 0. Both receive identical Manhattan distance matrices. 24 is the largest size DP completed within 60 seconds on the test MacBook (25 did not), so it is a practical limit for that computer, not a universal DP limit.

## Run
Requires Python 3, matplotlib and GCC (or macOS gcc/Clang).
```
python3 -m pip install matplotlib
python3 benchmark.py
```
The benchmark compiles C programs, verifies each route and checks DP against exhaustive search for 5 and 10 items. CPU times are medians of five runs for small datasets and three for 24. Memory is calculated array payload, excluding input matrix and recursion stack. `python3 benchmark.py --analyse-only` regenerates plots from saved results.

## Presentation demo
```
gcc -O2 Greedy.c -o greedy
gcc -O2 dp.c -o dp
./greedy < Results/dataset_5.txt
./dp < Results/dataset_5.txt
```
Input: number of picking locations, followed by the square distance matrix including depot. Greedy supports up to 5000 locations; DP is capped at 24 for this experiment. Dataset coordinates and raw timings are in benchmark_results.json. Results are from the execution environment recorded there, not the original Mac benchmark.

## Scalability probe
`Results/scalability_probe.csv` records the separately supplied MacBook preliminary tests for 18–25 locations. The 25-location run exceeded 60 seconds elapsed; completed runs report CPU time. These are not the main benchmark medians. The benchmark applies a 60-second elapsed timeout per subprocess run. Working-array memory is displayed in KiB (1024 bytes), excluding the distance matrix and recursion stack.
