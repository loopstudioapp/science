u1,u,v=1,0,1; out=[1,1]
for n in range(2,31):
    u1,u,v=u1,u1+3*u+v,u1+u+v; out.append(u1+u)
print(out)
