// Fast copy of the 336-byte player, written from its code. Boards are 16 nibbles (exponents), row by row.
#include <bits/stdc++.h>
#include <thread>
#include <atomic>
using namespace std; typedef uint64_t B; typedef uint16_t R; typedef double F;
static R Lf[65536],Rt[65536]; static F RS[4][65536],CS[65536];
static B T(B x){B a1=x&0xF0F00F0FF0F00F0FULL,a2=x&0x0000F0F00000F0F0ULL,a3=x&0x0F0F00000F0F0000ULL;B a=a1|(a2<<12)|(a3>>12);B b1=a&0xFF00FF0000FF00FFULL,b2=a&0x00FF00FF00000000ULL,b3=a&0x00000000FF00FF00ULL;return b1|(b2>>24)|(b3<<24);}
static B app(B b,R*t){return (B)t[b&65535]|(B)t[b>>16&65535]<<16|(B)t[b>>32&65535]<<32|(B)t[b>>48]<<48;}
static const int DS[4]={5,1,-1,-5}; // biggest first: max(v) breaks ties toward the biggest step
static B mv(B b,int D){return D==1?app(b,Rt):D==-1?app(b,Lf):D==5?T(app(T(b),Rt)):T(app(T(b),Lf));}
// for i in 0,0,1,0: walk the line starting from the far end, moving (i=0) or merging (i=1) into the next square
static R line(int r,int dir){int a[4];for(int i=0;i<4;i++)a[i]=r>>4*i&15;static const int I[4]={0,0,1,0};
 for(int i:I)for(int z=0;z<4;z++){int p=dir>0?3-z:z,n=p+dir;if(n<0||n>3)continue;if(i?(a[n]==a[p]):!a[n]){if(i){if(a[p]&&a[p]<15){a[n]++;a[p]=0;}}else{a[n]=a[p];a[p]=0;}}}
 return a[0]|a[1]<<4|a[2]<<8|a[3]<<12;}
struct E{B b;long d;F v;};static thread_local vector<E> C;static thread_local long W=0;
static int zeros(B c){int k=0;for(int i=0;i<16;i++)k+=!(c>>4*i&15);return k;}
static F f(B b,long d,int*step){W++;E*e=0;if(!step){e=&C[((b^d*0xff51afd7ed558ccdULL)*0x9E3779B97F4A7C15ULL)>>44];if(e->b==b&&e->d==d)return e->v;}
 F best=0;int g=0;bool any=false; // an unmoved board scores False, which is 0
 for(int D:DS){B c=mv(b,D);if(c==b)continue;int k=zeros(c);long q=d*(k+1);F s=0;
  if(q<1000){for(int i=0;i<16;i++)if(!(c>>4*i&15))s+=(4*f(c|(B)1<<4*i,q,0)+f(c|(B)2<<4*i,q*4,0))/k/5;}
  else{B t=T(c);for(int i=0;i<4;i++)s+=RS[i][c>>16*i&65535]+CS[t>>16*i&65535];}
  if(!any||s>best){best=s;g=D;any=true;}}
 if(step)*step=any?g:0;if(e)*e={b,d,best};return best;}
static B spawn(B b,mt19937_64&g){int k=g()%zeros(b),v=g()%10?1:2;for(int i=0;i<16;i++)if(!(b>>4*i&15)&&!k--)return b|(B)v<<4*i;return b;}
static int top(B b){int m=0;for(int i=0;i<16;i++)m=max<int>(m,b>>4*i&15);return m;}
int main(int ac,char**av){
 for(int r=0;r<65536;r++){Lf[r]=line(r,-1);Rt[r]=line(r,1);double t[4];for(int i=0;i<4;i++){int e=r>>4*i&15;t[i]=e?1<<e:0;}
  double n=0;for(int i=0;i<4;i++)n+=99*min(t[i],i<3?t[i+1]:t[i]);CS[r]=n; // min(t,c.get(p+q,t))
  for(int y=0;y<4;y++){RS[y][r]=n;for(int i=0;i<4;i++){int p=5*y+i+1;RS[y][r]+=p*p*t[i];}}}
 if(ac==2){C.assign(1<<20,{0,0,0});string l;while(getline(cin,l)){int s;f(strtoull(l.c_str(),0,16),1,&s);printf("%d\n",s);}return 0;}
 int N=atoi(av[1]);uint64_t seed=atoll(av[2]);if(ac>3){C.assign(1<<20,{0,0,0});int i=atoi(av[3]);mt19937_64 g(seed*1000003+i);B b=spawn(spawn(0,g),g);printf("0 %llx\n",(unsigned long long)b);while(top(b)<11){int s;f(b,1,&s);if(!s)break;b=spawn(mv(b,s),g);printf("%d %llx\n",s,(unsigned long long)b);}return 0;}
 atomic<int> ix{0},lost{0},done{0};atomic<long> wm{0},all{0},wk{0};mutex mu;vector<thread> th;auto t0=chrono::steady_clock::now();
 for(int t=0;t<4;t++)th.emplace_back([&]{C.assign(1<<20,{0,0,0});int i;while((i=ix++)<N){mt19937_64 g(seed*1000003+i);B b=spawn(spawn(0,g),g);long n=0;while(top(b)<11){int s;f(b,1,&s);if(!s)break;b=spawn(mv(b,s),g);n++;}
  if(top(b)<11){lost++;lock_guard<mutex> l(mu);printf("LOSS seed %lu game %d top %d after %ld moves\n",seed,i,1<<top(b),n);fflush(stdout);}else wm+=n;all+=n;done++;wk+=W;W=0;}});
 for(auto&x:th)x.join();printf("seed %lu: won %d of %d, moves to win %.1f, boards per move %ld, %.0fs\n",seed,(int)(done-lost),(int)done,(double)wm/max(1,(int)(done-lost)),(long)wk/(long)all,chrono::duration<double>(chrono::steady_clock::now()-t0).count());}
