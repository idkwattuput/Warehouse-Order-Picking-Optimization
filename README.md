# Warehouse Order Picking Optimization
Compare nearest-neighbour Greedy and recursive memoized Held–Karp DP on 5, 10 and 18 distinct pick locations, excluding depot 0. Both receive identical Manhattan distance matrices. The 22-item trial exceeded the available experiment time, so 18 is the tested cap, not a universal DP limit.

## Run
Requires Python 3, matplotlib and GCC (or macOS gcc/Clang).
```
python3 -m pip install matplotlib
python3 benchmark.py
```
The benchmark compiles C programs, verifies each route and checks DP against exhaustive search for 5 and 10 items. CPU times are medians of five runs for small datasets and three for 18. Memory is calculated array payload, excluding input matrix and recursion stack. `python3 benchmark.py --analyse-only` regenerates plots from saved results.

## Presentation demo
```
gcc -O2 Greedy.c -o greedy
gcc -O2 dp.c -o dp
./greedy < Results/dataset_5.txt
./dp < Results/dataset_5.txt
```
Input: number of picking locations, followed by the square distance matrix including depot. Greedy supports up to 5000 locations; DP is capped at 18 for this experiment. Dataset coordinates and raw timings are in benchmark_results.json. Results are from the execution environment recorded there, not the original Mac benchmark.
