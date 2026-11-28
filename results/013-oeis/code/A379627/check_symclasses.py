# Checks the Burnside components printed by bboxarea2.py (area20.txt) against published OEIS
# symmetry-class counts (A001168, A000105, A006746, A006747, A006748, A056877, A056878, A142886, A144553;
# .seq files from the oeisdata mirror).
import ast
def seq(a):
    s=''.join(l[11:].strip() for l in open(a+'.seq') if l[:2] in ('%S','%T','%U'))
    off=int([l for l in open(a+'.seq') if l.startswith('%O')][0].split()[2].split(',')[0])
    return {i+off:int(x) for i,x in enumerate(s.split(','))}
S={a:seq(a) for a in ['A006746','A006747','A006748','A056877','A056878','A142886','A144553','A001168','A000105']}
out={}
for l in open('area20.txt'):
    if '[' in l: k,v=l.split(' ',1); out[k]=ast.literal_eval(v)
ok=True
for n in range(1,len(out['A000105'])+1):
    i=n-1
    exp=(4*S['A006747'][n]+2*S['A056877'][n]+2*S['A056878'][n]+2*S['A144553'][n]+S['A142886'][n],
         2*S['A144553'][n]+S['A142886'][n], 2*S['A006748'][n]+2*S['A056878'][n]+S['A142886'][n],
         4*S['A006746'][n]+4*S['A056877'][n]+2*S['A142886'][n], S['A001168'][n], S['A000105'][n])
    got=(out['fixed_r180'][i],out['fixed_r90'][i],out['fixed_d'][i],out['fixed_v+h'][i],out['fixed_id'][i],out['A000105'][i])
    if got!=exp: ok=False; print('MISMATCH',n,got,exp)
print('all symmetry-class checks ok' if ok else 'MISMATCH')
