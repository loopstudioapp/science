# usage: checkall.py lat results.json kind   (kind: tri -> json[n]={q,s,cycle}; sq -> json[n]={value,wit{q,s,seq,closed}})
import sys, json, time
sys.path.insert(0, '/tmp/claude-0/oeis/geomB/v2')
from verify2 import check_witness, enum_sets, ub2
lat, fn = sys.argv[1], sys.argv[2]
d = json.load(open(fn))
for n in sorted(d, key=int):
    r = d[n]; t = time.time()
    if 'cycle' in r: q, s, seq, closed, claim = r['q'], r['s'], r['cycle'], True, r['npts']
    else:
        if r.get('wit') is None: print(n, 'no witness'); continue
        w = r['wit']; q, s, seq, closed, claim = w['q'], w['s'], w['seq'], w['closed'], r['value']
    segs = check_witness(lat, int(n), q, s, [tuple(p) for p in seq], closed)
    up = None
    if len(sys.argv) > 3:
        sets = enum_sets(lat, int(n)); up = max(ub2(lat, S) for S in sets)
    print(n, 'witness segments', segs, 'claimed', claim, 'indep UB', up, 'OK' if segs == claim and (up is None or up == claim) else 'MISMATCH', round(time.time()-t,1), flush=True)
