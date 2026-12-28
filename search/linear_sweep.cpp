// sweep engine v2: linear-in-tile evals via row tables; frames; aggregates; sloppy slide models
#include <bits/stdc++.h>
#include <thread>
#include <atomic>
using namespace std; typedef uint64_t B; typedef uint16_t R;
static R L[65536],M[65536]; static double E[4][65536]; static float Pn[65536];
static int DEP,FR,AGG,MODEL,NONLIN; static double P4=0;
static R rowslide(int r,int model){int a[4];for(int i=0;i<4;i++)a[i]=r>>(4*i)&15;vector<int>o;bool can=false;
  if(model==2){ // merge from the far end first
    vector<int> t;for(int i=3;i>=0;i--)if(a[i])t.push_back(a[i]);
    for(size_t i=0;i<t.size();i++){if(i+1<t.size()&&t[i]==t[i+1]&&t[i]<15){o.push_back(t[i]+1);i++;}else o.push_back(t[i]);}reverse(o.begin(),o.end());}
  else if(model==3){int z[4]={0},n=0;for(int i=0;i<4;i++)if(a[i])z[n++]=a[i];for(int i=0;i<3;i++)if(z[i]==z[i+1]&&z[i]&&z[i]<15){z[i]++;z[i+1]=0;}int q=0;for(int i=0;i<4;i++)q|=z[i]<<4*i;return q;}
  else if(model>=4){int P=model==4?3:model==5||model==7?1:model==8?2:2;for(int p=0;p<P;p++)for(int k=1;k<4;k++){int i=model==5||model==6?4-k:k;if(!a[i-1]){a[i-1]=a[i];a[i]=0;}else if(a[i]==a[i-1]&&a[i]<15){a[i-1]++;a[i]=0;}}int q=0;for(int i=0;i<4;i++)q|=a[i]<<4*i;return q;}
  else for(int i=0;i<4;i++)if(a[i]){int x=a[i];
    if(model==0){if(can&&o.back()==x&&x<15){o.back()++;can=false;}else{o.push_back(x);can=true;}}
    else if(model==1){if(o.size()&&o.back()==x&&x<15)o.back()++;else o.push_back(x);} // chain once
    }
  int q=0;for(size_t i=0;i<o.size();i++)q|=o[i]<<(4*i);return q;}
static inline B T(B x){B a1=x&0xF0F00F0FF0F00F0FULL,a2=x&0x0000F0F00000F0F0ULL,a3=x&0x0F0F00000F0F0000ULL;B a=a1|(a2<<12)|(a3>>12);
 B b1=a&0xFF00FF0000FF00FFULL,b2=a&0x00FF00FF00000000ULL,b3=a&0x00000000FF00FF00ULL;return b1|(b2>>24)|(b3<<24);}
static inline B app(B b,R*t){return (B)t[b&65535]|(B)t[b>>16&65535]<<16|(B)t[b>>32&65535]<<32|(B)t[b>>48]<<48;}
static inline B flip(B x){return x>>48|(x>>16&0xFFFF0000ULL)|(x<<16&0xFFFF00000000ULL)|x<<48;} // reverse row order
static inline B rot(B b){return T(flip(b));} // clockwise = zip(*b[::-1])
static inline double e1(B b){return E[0][b&65535]+E[1][b>>16&65535]+E[2][b>>32&65535]+E[3][b>>48];}
static inline double ev(B b){if(NONLIN){double s=0;/* sum x*nextcell in rows(+cols) */B c=T(b);for(int i=0;i<4;i++)s+=Pn[b>>16*i&65535]+(NONLIN>1?Pn[c>>16*i&65535]:0);return s;}
 if(FR!=2)return e1(b);double v=0;for(int i=0;i<4;i++){v=max(v,e1(b));b=rot(b);}return v;}
static double best(B b,int d,int*bm);
static int LEAF=0;
static double after(B n,int d){if(d==0&&!LEAF)return ev(n);double s=0,mn=1e300;int k=0;
 for(B m=1;m;m<<=4)if(!(n&(m*15))){double v=d?best(n|m,d-1,0):ev(n|m);if(P4>0)v=(1-P4)*v+P4*best(n|m*2,d-1,0);k++;s+=v;if(v<mn)mn=v;}
 return AGG==0?s:AGG==2?mn:s/k;}
static double best(B b,int d,int*bm){double r=bm?-1:0;int g=-1;for(int m=0;m<4;m++){B c=app(b,M);if(c!=b){B n=c;if(FR==0)for(int i=m;i&&i<4;i++)n=rot(n);double v=after(n,d);if(v>r){r=v;g=m;}}b=rot(b);}if(bm)*bm=g;return r;}
static int empt(B x){int k=0;for(int i=0;i<16;i++)k+=!(x>>4*i&15);return k;}
static B spawn(B b,mt19937_64&g){int k=g()%empt(b);int v=g()%10?1:2;for(int i=0;i<16;i++)if(!(b>>(4*i)&15)&&!k--)return b|(B)v<<(4*i);return b;}
static B real(B b,int m){for(int i=0;i<m;i++)b=rot(b);b=app(b,L);for(int i=m;i&&i<4;i++)b=rot(b);return b;}
static int top(B b){int mx=0;for(int j=0;j<16;j++)mx=max<int>(mx,b>>(4*j)&15);return mx;}
int main(int ac,char**av){ // depth weightname base frame agg model N seed p4
 DEP=atoi(av[1]);string w=av[2];double ba=atof(av[3]);FR=atoi(av[4]);AGG=atoi(av[5]);MODEL=atoi(av[6]);int N=atoi(av[7]);uint64_t seed=ac>8?atoll(av[8]):1;P4=ac>9?atof(av[9]):0;LEAF=ac>10;
 if(w=="adj")NONLIN=1;if(w=="adj2")NONLIN=2;
 for(int r=0;r<65536;r++){L[r]=rowslide(r,0);M[r]=rowslide(r,MODEL);int a[4];for(int i=0;i<4;i++){int e=r>>4*i&15;a[i]=e?1<<e:0;}Pn[r]=a[0]*(double)a[1]+a[1]*(double)a[2]+a[2]*(double)a[3];
  for(int y=0;y<4;y++){double s=0;for(int x=0;x<4;x++){int i=4*y+x,j=4*x+y;double q;double v=a[x];
   if(w=="row")q=pow(ba,-i);else if(w=="col")q=pow(ba,-j);else if(w=="rowr")q=pow(ba,-(4*y+3-x));else if(w=="colr")q=pow(ba,-(4*x+3-y));
   else if(w=="snake")q=pow(ba,-(y&1?4*y+3-x:i));else if(w=="snakec")q=pow(ba,-(x&1?4*x+3-y:j));else if(w=="diag")q=pow(ba,-(x+y));
   else if(w=="lin")q=16-i;else if(w=="linc")q=16-j;else if(w=="inv")q=1./(i+1);else if(w=="one"){q=1;v=v*v;}else if(w=="emp"){q=1;v=v?0:1;}else if(w[0]=='w')q=w[1+i]-'0';else if(w[0]=='e'&&w[1]=='x'){q=w=="exl"?16-i:pow(ba,-i);v=r>>4*x&15;}else if(w=="x")q=pow(ba,-x);else q=0;
   s+=v*q;}E[y][r]=s;}}
 atomic<int> ix{0};int hist[16]={0};atomic<long> mvs{0};mutex mu;auto t0=chrono::steady_clock::now();vector<thread> th;
 for(int t=0;t<4;t++)th.emplace_back([&]{int i;while((i=ix++)<N){mt19937_64 g(seed*1000003+i);B b=spawn(spawn(0,g),g);long n=0;while(1){int m;best(b,DEP,&m);if(m<0)break;b=spawn(real(b,m),g);n++;if(top(b)>=12)break;}
  lock_guard<mutex> l(mu);hist[top(b)]++;mvs+=n;}});
 for(auto&x:th)x.join();double T1=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
 int q=0,w4=0,w1=0;for(int i=10;i<16;i++){w1+=hist[i];if(i>=11)q+=hist[i];if(i>=12)w4+=hist[i];}
 printf("d%d %-6s b%-4g fr%d agg%d mod%d N%d 1024 %5.1f 2048 %5.1f 4096 %5.1f mv %ld %.1fs\n",DEP,w.c_str(),ba,FR,AGG,MODEL,N,100.*w1/N,100.*q/N,100.*w4/N,mvs/N,T1);}
