import json,subprocess,sys,os
from concurrent.futures import ThreadPoolExecutor
jobs=json.load(open(sys.argv[1])); T=sys.argv[2]; tag=sys.argv[3]; seed0=int(sys.argv[4]) if len(sys.argv)>4 else 1
os.makedirs('r/'+tag,exist_ok=True)
def run(i_o):
    i,o=i_o
    spec=(f"2x{o['m']}," if o['m'] else "")+f"3x{o['n']}" if 'spec' not in o else o['spec']
    name=f"N{o['m']}_{o['n']}_{o['d']}" if 'name' not in o else o['name']
    pre=f"r/{tag}/{name}"
    ng=os.environ.get("NG","0"); ms=os.environ.get("MS","2")
    cmd=[os.environ.get("BIN","./orb2"),spec,str(o["d"]),str(o["lb"]+1),T,str(seed0+i),"100000","20000",ng,pre,ms]
    r=subprocess.run(cmd,capture_output=True,text=True)
    lines=r.stdout.strip().split('\n')
    best=lines[-1]
    found=[l for l in lines if l.startswith('WROTE')]
    msg=f"{name} lb={o['lb']} ub={o['ub']} -> {best} {'*** '+' '.join(found) if found else ''}"
    print(msg,flush=True)
    with open(f"r/{tag}/summary.txt","a") as f: f.write(msg+"\n")
with ThreadPoolExecutor(4) as ex: list(ex.map(run,enumerate(jobs)))
