import subprocess as s,random,re,json,concurrent.futures as cf
from pathlib import Path
import sys
p=Path(sys.argv[1]) if len(sys.argv)>1 else Path('.')
for f in ['Greedy','dp','bruteForce']:s.run(['gcc','-O2',str(p/(f+'.c')),'-o','/tmp/'+f],check=True)
def run(f,inp):
 o=s.check_output(['/tmp/'+f],input=inp.encode()).decode();return [float(re.search(k,o,re.I).group(1)) for k in [r'(?:total picking|minimum) distance: (\d+)',r'execution time: ([\d.]+)',r'memory usage: ([\d.]+)']] if f!='bruteForce' else int(re.search(r'Minimum Distance: (\d+)',o).group(1))
def task(i):
 r=random.Random(i);n=10;xy=[(0,0)]+[(r.randrange(100),r.randrange(100)) for _ in range(n)];d=[[sum(abs(x-y) for x,y in zip(a,b)) for b in xy] for a in xy];inp=str(n)+'\n'+'\n'.join(' '.join(map(str,row)) for row in d)+'\n';g=run('Greedy',inp);b=run('dp',inp)
 if i<10:assert b[0]==run('bruteForce',inp)
 return g,b
with cf.ThreadPoolExecutor(8) as e:out=list(e.map(task,range(5000)))
json.dump(out,open('benchmark_results.json','w'))
