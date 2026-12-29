def f(b,d=2e2,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for i in 0,0,1,0:
   for p in[*b][::-D//9|1]:
    if c.get(p+D)==i*c[p]:c[p+D]+=c[p];c[p]=0
  v+=(c!=b!=(q:=d/5/str(c).count(' 0'))and sum(c[p]<1 and f(c|{p:2},4*q)+f(c|{p:4},q)if q>1 else d*p*p*c[p]for p in c),D),
 return max(v)[d>199]