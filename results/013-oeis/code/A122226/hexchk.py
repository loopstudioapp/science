import sys
sys.path.insert(0,'/tmp/claude-0/oeis/geomB/v2')
from verify2 import enum_sets, ub2, nbrs
for n, val in [(5,15),(6,23),(9,53),(13,104),(18,203)]:
    sets = enum_sets('hex', n)
    bad = [S for S in sets if ub2('hex', S) > val]
    print(n, val, 'sets', len(sets), 'need check', [(len(S), ub2('hex',S)) for S in bad], flush=True)
