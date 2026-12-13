"""Run reproducible paired experiments, then generate summaries and graphs."""
import argparse
import json
import random
import re
import subprocess
import csv
from statistics import mean
import tempfile
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

ROOT = Path(__file__).resolve().parent
ITEMS = 10
DATASETS = (50, 500, 5000)

def make_input(seed):
    rng = random.Random(seed)
    points = [(0, 0)] + [(rng.randrange(100), rng.randrange(100)) for _ in range(ITEMS)]
    matrix = [[abs(a[0]-b[0])+abs(a[1]-b[1]) for b in points] for a in points]
    return str(ITEMS)+'\n'+'\n'.join(' '.join(map(str,row)) for row in matrix)+'\n'

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--analyse-only', action='store_true', help='Preserve existing raw results and regenerate charts')
    parser.add_argument('--workers', type=int, default=1, help='Concurrent tests (default 1 for controlled timing)')
    args = parser.parse_args()
    if args.workers < 1: parser.error('workers must be positive')
    if not args.analyse_only:
        with tempfile.TemporaryDirectory() as tmp:
            binaries = {name: Path(tmp)/name for name in ('Greedy','dp','bruteForce')}
            for name, binary in binaries.items():
                subprocess.run(['gcc','-O2',str(ROOT/(name+'.c')),'-o',str(binary)],check=True)
            def run(name, inp):
                output = subprocess.check_output([str(binaries[name])],input=inp,text=True)
                patterns = [r'(?:total picking|minimum) distance: (\d+)',r'execution time: ([\d.]+)',r'memory usage: ([\d.]+)']
                if name == 'bruteForce': return int(re.search(patterns[0],output,re.I).group(1))
                return [float(re.search(pattern,output,re.I).group(1)) for pattern in patterns]
            def task(seed):
                inp = make_input(seed)
                g, d = run('Greedy',inp), run('dp',inp)
                if g[0] < d[0]: raise RuntimeError(f'Greedy beats DP at seed {seed}')
                if seed < 10 and d[0] != run('bruteForce',inp):
                    raise RuntimeError(f'Brute Force validation failed at seed {seed}')
                return g,d
            records = []
            with ThreadPoolExecutor(max_workers=args.workers) as pool:
                for count, record in enumerate(pool.map(task,range(DATASETS[-1])),1):
                    records.append(record)
                    if count in DATASETS: print(f'Completed {count} paired test cases',flush=True)
            print('Brute Force validation: 10/10 matched')
            print('Unique orders: 5000; algorithm executions: 10010')
            (ROOT/'benchmark_results.json').write_text(json.dumps(records))
    analyse_results()

def analyse_results():
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    OUT = ROOT / 'Results'
    OUT.mkdir(exist_ok=True)
    records = json.loads((ROOT / 'benchmark_results.json').read_text())
    assert len(records) == 5000, 'Expected 5000 benchmark records'
    assert all(len(r)==2 and all(len(a)==3 and all(v>=0 for v in a) for a in r) and r[0][0]>=r[1][0]>0 for r in records), 'Invalid benchmark record'
    rows = []
    for count in (50, 500, 5000):
        batch = records[:count]
        for idx, name in enumerate(('Greedy', 'DP')):
            distance = mean(r[idx][0] for r in batch)
            picking = distance + 10 * 5  # 1 distance unit/s, 5 s/item
            rows.append(dict(instances=count, algorithm=name,
                mean_distance=distance,
                total_cpu_ms=sum(r[idx][1] for r in batch),
                mean_array_KiB=mean(r[idx][2] for r in batch),
                estimated_picking_seconds=picking,
                estimated_items_per_hour=36000/picking,
                optimal_rate_pct=100*mean(r[idx][0]==r[1][0] for r in batch),
                mean_gap_pct=100*mean((r[idx][0]-r[1][0])/r[1][0] for r in batch)))
    with (OUT/'summary.csv').open('w', newline='') as f:
        writer=csv.DictWriter(f, fieldnames=list(rows[0])); writer.writeheader(); writer.writerows(rows)
    for row in rows:
        print(' | '.join(f'{k}: {v:.3f}' if isinstance(v,float) else f'{k}: {v}' for k,v in row.items()))
    metrics = [('mean_distance','Average picking distance','Distance units','picking_distance'),('total_cpu_ms','Summed algorithm CPU time','Milliseconds','execution_time'),('mean_array_KiB','Calculated array memory','KiB','memory_usage'),('estimated_picking_seconds','Estimated picking time','Seconds per order','picking_time'),('estimated_items_per_hour','Estimated worker productivity','Items per hour','worker_productivity'),('mean_gap_pct','Mean optimality gap relative to DP','Percent','optimality_gap'),('optimal_rate_pct','Optimal route match rate','Percent','optimal_rate')]
    for key,title,ylabel,filename in metrics:
        fig,ax=plt.subplots(figsize=(8,4.8))
        for idx,name in enumerate(('Greedy','DP')):
            vals=[r[key] for r in rows if r['algorithm']==name]
            bars=ax.bar([i+(idx-.5)*.36 for i in range(3)],vals,.36,label=name)
            ax.bar_label(bars,fmt='%.2f',padding=3,fontsize=8)
        if key in ('total_cpu_ms','mean_array_KiB'): ax.set_yscale('log')
        ax.set_xticks(range(3),['50','500','5,000']); ax.set_xlabel('Number of orders (10 items each)'); ax.set_ylabel(ylabel); ax.set_title(title); ax.legend(); ax.margins(y=.22); fig.tight_layout(); fig.savefig(OUT/(filename+'.png'),dpi=180); plt.close(fig)
    print('Saved CSV and seven charts to', OUT)

if __name__ == '__main__': main()
