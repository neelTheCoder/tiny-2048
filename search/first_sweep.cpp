// research engine: many small-player designs on a bitboard
#include <bits/stdc++.h>
#include <thread>
#include <atomic>
using namespace std; typedef uint64_t B; typedef uint16_t R;
static R L[65536],Rr[65536]; static R CL[65536]; // exact, chained
static void init(){ for(int r=0;r<65536;r++){int a[4];for(int i=0;i<4;i++)a[i]=r>>(4*i)&15;
  int o[4]={0},n=0,p=0;for(int i=0;i<4;i++)if(a[i]){if(p==a[i]&&p<15){o[n-1]++;p=0;}else{o[n++]=a[i];p=a[i];}}
  int q=0;for(int i=0;i<4;i++)q|=o[i]<<(4*i);L[r]=q;}
 auto rev=[](int r){return (r>>12)|((r>>4)&0xF0)|((r<<4)&0xF00)|((r<<12)&0xF000);};
 for(int r=0;r<65536;r++)Rr[rev(r)]=rev(L[r]);}
static inline B T(B x){B a1=x&0xF0F00F0FF0F00F0FULL,a2=x&0x0000F0F00000F0F0ULL,a3=x&0x0F0F00000F0F0000ULL;B a=a1|(a2<<12)|(a3>>12);
 B b1=a&0xFF00FF0000FF00FFULL,b2=a&0x00FF00FF00000000ULL,b3=a&0x00000000FF00FF00ULL;return b1|(b2>>24)|(b3<<24);}
static inline B app(B b,R*t){return (B)t[b&65535]|(B)t[b>>16&65535]<<16|(B)t[b>>32&65535]<<32|(B)t[b>>48]<<48;}
static inline B mv(B b,int m){switch(m){case 0:return app(b,L);case 1:return T(app(T(b),L));case 2:return app(b,Rr);default:return T(app(T(b),Rr));}}
static inline int empt(B x){x|=x>>2&0x3333333333333333ULL;x|=x>>1;x=~x&0x1111111111111111ULL;return __builtin_popcountll(x);}
struct Cfg{int depth,eval,agg,moves;double base;};
static double W[16];
static double ev(B b,const Cfg&c){ // c.eval
 switch(c.eval){
 case 0:return 1;                       // count futures
 case 1:return empt(b);
 case 2:{double s=0;for(int i=0;i<16;i++){int e=b>>(4*i)&15;if(e)s+=(double)(1<<e)*(1<<e);}return s;} // sum squares
 case 3:{double s=0;for(int i=0;i<16;i++){int e=b>>(4*i)&15;if(e)s+=(1<<e)*pow(c.base,i);}return s;} // row major geometric
 case 4:{double s=0;for(int i=0;i<16;i++){int r=i/4,k=r&1?4*r+3-i%4:i;int e=b>>(4*i)&15;if(e)s+=(1<<e)*pow(c.base,k);}return s;} // snake
 case 5:{double s=0;for(int i=0;i<16;i++){int e=b>>(4*i)&15;if(e)s+=(1<<e)*pow(c.base,i/4+i%4);}return s;} // diagonal
 case 6:{double s=0;for(int i=0;i<16;i++){int e=b>>(4*i)&15;if(e)s+=(double)(1<<e)*i;}return s;}
 case 7:{double s=0;for(int i=0;i<16;i++){int e=b>>(4*i)&15;if(e)s+=(double)(1<<e)*(i/4)*1.0*(i%4);}return s;} // r*c
 case 8:{double s=0;for(int i=0;i<16;i++){int e=b>>(4*i)&15;if(e)s+=(double)(1<<e)*(i/4+i%4);}return s;}
 } return 0;}
// agg 0: sum over empties of 2-spawn ; 1: mean ; 2: min; 3: exact 90/10 mean; 4: last empty only; 5: first empty only
static double best(B b,int d,const Cfg&c,int*bm=0);
static double after(B n,int d,const Cfg&c){ if(d==0)return ev(n,c);
 double s=0,mn=1e300;int k=0;
 for(int i=0;i<16;i++)if(!(n>>(4*i)&15)){k++;double v=best(n|(B)1<<(4*i),d-1,c);if(c.agg==3)v=.9*v+.1*best(n|(B)2<<(4*i),d-1,c);if(c.agg==5)return v;s+=v;mn=min(mn,v);if(c.agg==4)mn=v;}
 return c.agg==0?s:c.agg==2||c.agg==4?mn:s/k;}
static double best(B b,int d,const Cfg&c,int*bm){double r=0;int g=-1;if(bm)r=-1;for(int m=0;m<c.moves;m++){B n=mv(b,m);if(n==b)continue;double v=after(n,d,c);if(v>r){r=v;g=m;}}if(bm)*bm=g;return r;}
static B spawn(B b,mt19937_64&g){int k=g()%empt(b);int v=g()%10?1:2;for(int i=0;i<16;i++)if(!(b>>(4*i)&15)&&!k--)return b|(B)v<<(4*i);return b;}
int main(int ac,char**av){init();Cfg c{atoi(av[1]),atoi(av[2]),atoi(av[3]),4,atof(av[4])};int N=atoi(av[5]);uint64_t seed=ac>6?atoll(av[6]):1;
 atomic<int> ix{0};int hist[16]={0};atomic<long> mvs{0};mutex mu;auto t0=chrono::steady_clock::now();vector<thread> th;
 for(int t=0;t<4;t++)th.emplace_back([&]{int i;while((i=ix++)<N){mt19937_64 g(seed*1000003+i);B b=spawn(spawn(0,g),g);long n=0;while(1){int m;best(b,c.depth,c,&m);if(m<0){for(int q=0;q<4;q++)if(mv(b,q)!=b){m=q;break;}}if(m<0)break;b=spawn(mv(b,m),g);n++;int mx=0;for(int j=0;j<16;j++)mx=max<int>(mx,b>>(4*j)&15);if(mx>=14)break;}
  int mx=0;for(int j=0;j<16;j++)mx=max<int>(mx,b>>(4*j)&15);lock_guard<mutex> l(mu);hist[mx]++;mvs+=n;}});
 for(auto&x:th)x.join();double T1=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
 int w=0,w4=0,w1=0;for(int i=10;i<16;i++){w1+=hist[i];if(i>=11)w+=hist[i];if(i>=12)w4+=hist[i];}
 printf("d%d ev%d agg%d base%-4g N%d  1024 %.1f%%  2048 %.1f%%  4096 %.1f%%  mv/game %ld  %.0fs\n",c.depth,c.eval,c.agg,c.base,N,100.*w1/N,100.*w/N,100.*w4/N,mvs/N,T1);}
