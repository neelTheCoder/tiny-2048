def f(b,d=9,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for i in 0,0,1,0:
   for p in[*b][::-D//9|1]:
    if c.get(p+D)==i*c[p]:c[p+D]+=c[p];c[p]=0
  v+=(c!=b and sum(c[p]<1 and f(c|{p:2},q)+f(c|{p:4},q)if(q:=d/2/str(c).count(' 0'))>.006 else d*sum(p*p*c[p]/300+min(c[p],c.get(p+i,9e9))for i in(1,5))for p in c),D),
 return max(v)[d>8]