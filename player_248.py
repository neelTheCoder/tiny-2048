def f(b,d=0,*v):
 e=d or 4-str(b).count(' 0')//4
 for D in-5,-1,1,5:
  c=b|{}
  for p in[*b]*3:
   if c.get(p+D)in(0,c[p]):c[p+D]+=c[p];c[p]=0
  v+=(c!=b and sum(p*p*c[p]or e>1and f(c|{p:2},e-1)/str(c).count(' 0')for p in c),D),
 return max(v)[d<1]