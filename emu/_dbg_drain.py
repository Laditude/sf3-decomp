import sys; sys.path.insert(0,'.')
import ext_spells_behaviour_test as T
rig=T.Rig(); rec=T.rec_of(rig)
rows=T.Rows([dict(rec=16)],rec)
pl=T.units_plant()
rig.setup(rows,0,[T.action(16,2,[31,6])]+pl); ro=rig.run('X013','orig',T.X013_ACTION,(3,T.CA))
rig.setup(rows,0,[T.action(16,2,[31,6])]+pl); rg=rig.run('X013','on',T.X013_ACTION,(3,T.CA))
mo,mg=ro[1][0],rg[1][0]
for a in sorted(set(mo)|set(mg)):
    if mo.get(a)!=mg.get(a): print(hex(a),mo.get(a),mg.get(a))
co,cg=ro[2],rg[2]
print(len(co),len(cg))
import itertools
for i,(x,y) in enumerate(itertools.zip_longest(co,cg)):
    if x!=y: print(i,x,y); break
print('--- unit spells g=17 kind 0')
rows=T.Rows([dict(rec=5),dict(rec=17),dict(rec=1)],rec)
U=T.REC(3)+0x24; out=0x060E0100
rig.setup(rows,0,[(U,bytes([17,2,0,0,0,0]))]); a=rig.run('X012','orig',T.X012_UNIT_SPELLS,(3,0,out))
rig.setup(rows,0,[(U,bytes([78,2,0,0,0,0]))]); b=rig.run('X012','on',T.X012_UNIT_SPELLS,(3,0,out))
for nm,r in (('o',a),('h',b)):
    print(nm,r[0],[(hex(t),[hex(x) for x in ar]) for t,ar in r[2]], {hex(k):v for k,v in r[1][0].items()})
