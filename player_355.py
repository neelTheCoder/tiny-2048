def f(b,d=0,*v):
 e=d or 5-str(b).count(' 0')//3
 for D in-5,-1,1,5:
  c=b|{}
  for i in 0,0,1,0:
   for p in[*b][::D<0 or-1]:
    if c.get(p+D)==i*c[p]:c[p+D]+=c[p];c[p]=0
  v+=(c!=b and sum(c[p]<1 and(4*f(c|{p:2},e-1)+f(c|{p:4},e-1))/str(c).count(' 0')if e>1 else p*p*c[p]+99*sum(min(c[p],c.get(p+q,9e9))for q in(1,5))for p in c),D),
 return max(v)[d<1]