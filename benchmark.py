"""Paired TSP experiments: unique locations, identical input, verified routes."""
import csv, json, random, re, subprocess, tempfile, platform, argparse
from pathlib import Path
from statistics import median
ROOT=Path(__file__).resolve().parent
SIZES=(5,10,24)
def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--analyse-only',action='store_true')
    args=parser.parse_args()
    out=ROOT/'Results';out.mkdir(exist_ok=True)
    if not args.analyse_only:
        points=[(0,0)]+[(1,2),(3,5),(4,1),(6,4),(7,2)]
        rng=random.Random(42)
        while len(points)<max(SIZES)+1:
            p=(rng.randrange(100),rng.randrange(100))
            if p not in points: points.append(p)
        rows=[]; datasets=[]
        with tempfile.TemporaryDirectory() as tmp:
            bins={a:Path(tmp)/a for a in ('Greedy','dp','bruteForce')}
            for a,b in bins.items(): subprocess.run(['gcc','-O2','-std=c11',str(ROOT/(a+'.c')),'-o',str(b)],check=True)
            for n in SIZES:
                pts=points[:n+1]; matrix=[[abs(x-u)+abs(y-v) for u,v in pts] for x,y in pts]
                inp=str(n)+'\n'+'\n'.join(' '.join(map(str,r)) for r in matrix)+'\n'
                (out/f'dataset_{n}.txt').write_text(inp)
                datasets.append(dict(items=n,coordinates=pts,matrix=matrix))
                pair=[]
                for a in ('Greedy','dp'):
                    times=[]
                    for _ in range(5 if n<=10 else 3):
                        s=subprocess.check_output([str(bins[a])],input=inp,text=True,timeout=60)
                        cost=int(re.search(r'(?:total picking|minimum) distance: (\d+)',s,re.I)[1]); times.append(float(re.search(r'Execution Time: ([\d.]+)',s)[1]))
                        memory=int(re.search(r'\((\d+) bytes\)',s)[1]); route=list(map(int,re.search(r'(?:Greedy|Optimal) route: ([\d >-]+)',s,re.I)[1].split(' -> ')))
                        assert route[0]==route[-1]==0 and sorted(route[1:-1])==list(range(1,n+1)) and sum(matrix[i][j] for i,j in zip(route,route[1:]))==cost
                    pair.append(dict(items=n,algorithm=a,distance=cost,cpu_ms=median(times),array_bytes=memory,route=route,timings_ms=times))
                assert pair[0]['distance']>=pair[1]['distance']
                if n<=10:
                    s=subprocess.check_output([str(bins['bruteForce'])],input=inp,text=True,timeout=60)
                    assert int(re.search(r'Minimum Distance: (\d+)',s)[1])==pair[1]['distance']
                for r in pair:r['gap_pct']=100*(r['distance']-pair[1]['distance'])/pair[1]['distance']
                rows.extend(pair);print(n,pair,flush=True)
        (ROOT/'benchmark_results.json').write_text(json.dumps(dict(environment=platform.platform(),compiler=subprocess.check_output(['gcc','--version'],text=True).splitlines()[0],datasets=datasets,results=rows),indent=2))
    data=json.loads((ROOT/'benchmark_results.json').read_text());rows=data['results']
    with (out/'summary.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
    import matplotlib;matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    for key,title,unit,name in [('distance','Picking distance','Distance units','picking_distance'),('cpu_ms','Median CPU time','Milliseconds','execution_time'),('array_bytes','Working-array memory','Bytes','memory_usage'),('gap_pct','Optimality gap','Percent','optimality_gap')]:
        fig,ax=plt.subplots(figsize=(7,3.5))
        for i,a in enumerate(('Greedy','dp')):
            vals=[r[key] for r in rows if r['algorithm']==a]; bars=ax.bar([j+(i-.5)*.36 for j in range(3)],vals,.36,label=a.upper() if a=='dp' else a);ax.bar_label(bars,fmt='%.3g',padding=3,fontsize=8)
        if key=='array_bytes':ax.set_yscale('log')
        if key=='cpu_ms':ax.set_yscale('symlog',linthresh=.001)
        ax.set_xticks(range(3),SIZES);ax.set_xlabel('Picking locations (excluding depot)');ax.set_ylabel(unit);ax.set_title(title);ax.legend();ax.margins(y=.25);fig.tight_layout();fig.savefig(out/(name+'.png'),dpi=160);plt.close(fig)
if __name__=='__main__':main()
