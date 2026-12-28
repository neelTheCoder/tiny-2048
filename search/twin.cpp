// "dict" family: original frame, sloppy in-order slide, value = [path*]E(c) + sum f / N
// args: depth passes N(0=count empties) path weights(name) base games seed [spawn4]
#include <bits/stdc++.h>
#include <thread>
#include <atomic>
using namespace std; typedef uint64_t B; typedef uint16_t R; typedef double D;
static R L[65536],LR[65536],A[65536],Z[65536]; static D E[4][65536]; static int DEP,PS,PATH;static D NN; static B SP=1;static int OV=0;static const char*TAB=0; // TAB[n] = lookahead when n squares are empty
 static D GAM=1;
static R rev(int r){return (r>>12)|((r>>4)&0xF0)|((r<<4)&0xF00)|((r<<12)&0xF000);}
static R slide(int r){int a[4],o[4]={0},n=0,c=0;for(int i=0;i<4;i++){a[i]=r>>4*i&15;if(a[i]){if(c&&o[n-1]==a[i]&&a[i]<15){o[n-1]++;c=0;}else{o[n++]=a[i];c=1;}}}return o[0]|o[1]<<4|o[2]<<8|o[3]<<12;}
static R sloppy(int r,int up){ // move toward index 0 (up=0) or 3 (up=1), cells visited in ascending order, PS passes
 int a[4];for(int i=0;i<4;i++)a[i]=r>>4*i&15;for(int p=0;p<PS;p++)for(int ii=0;ii<4;ii++){int i=getenv("DESC")?3-ii:ii;int j=up?i+1:i-1;if(j<0||j>3)continue;if(!a[j]){a[j]=a[i];a[i]=0;}else if(a[j]==a[i]&&a[i]<15){a[j]++;a[i]=0;}}
 return a[0]|a[1]<<4|a[2]<<8|a[3]<<12;}
static inline B T(B x){B a1=x&0xF0F00F0FF0F00F0FULL,a2=x&0x0000F0F00000F0F0ULL,a3=x&0x0F0F00000F0F0000ULL;B a=a1|(a2<<12)|(a3>>12);
 B b1=a&0xFF00FF0000FF00FFULL,b2=a&0x00FF00FF00000000ULL,b3=a&0x00000000FF00FF00ULL;return b1|(b2>>24)|(b3<<24);}
static inline B app(B b,R*t){return (B)t[b&65535]|(B)t[b>>16&65535]<<16|(B)t[b>>32&65535]<<32|(B)t[b>>48]<<48;}
// move ids: 0:+1  1:-1  2:+10  3:-10 ; tie -> larger D: order 10,1,-1,-10
static inline B mv(B b,int m,R*a,R*z){return m==0?app(b,z):m==1?app(b,a):m==2?T(app(T(b),z)):T(app(T(b),a));}
static D best(B b,int d,int*bm){static const int O[4]={2,0,1,3};D r=bm?0:0;int g=-1;for(int q=0;q<4;q++){int m=O[q];B c=mv(b,m,A,Z);if(c==b)continue;
 D v=0;if(PATH==1||!d)v=E[0][c&65535]+E[1][c>>16&65535]+E[2][c>>32&65535]+E[3][c>>48];
 if(d&&OV){D s=0;int k=0;for(B t=1;t;t<<=4){k++;B e=c&t*15;s+=(OV==2&&e)?0:best((c&~(t*15))|t*SP,d-1,0);}
  if(OV==2){int z=0;for(B t=1;t;t<<=4)z+=!!(c&t*15);if(z)s+=z*best(c,d-1,0);}v+=GAM*s/(NN>0?NN:1);} else if(d){D s=0;int k=0;for(B t=1;t;t<<=4)if(!(c&t*15)){k++;s+=best(c|t*SP,d-1,0);}v+=GAM*s/(NN>0?NN:k);}
 if(v>r){r=v;g=m;}}if(bm)*bm=g;return r;}
static int empt(B x){int k=0;for(int i=0;i<16;i++)k+=!(x>>4*i&15);return k;}
static B spawn(B b,mt19937_64&g){int k=g()%empt(b);int v=g()%10?1:2;for(int i=0;i<16;i++)if(!(b>>(4*i)&15)&&!k--)return b|(B)v<<(4*i);return b;}
static int top(B b){int mx=0;for(int j=0;j<16;j++)mx=max<int>(mx,b>>(4*j)&15);return mx;}
int main(int ac,char**av){DEP=atoi(av[1]);TAB=getenv("TAB");PS=atoi(av[2]);NN=atof(av[3]);PATH=atoi(av[4]);string w=av[5];D ba=atof(av[6]);
 for(int r=0;r<65536;r++){L[r]=slide(r);LR[rev(r)]=rev(L[r]);}
 for(int r=0;r<65536;r++){A[r]=sloppy(r,0);Z[r]=sloppy(r,1);if(getenv("EXACT")){A[r]=L[r];Z[r]=LR[r];}for(int y=0;y<4;y++){D s=0;for(int x=0;x<4;x++){int i=4*y+x;D v=r>>4*x&15?1<<(r>>4*x&15):0,q;
   if(w=="key")q=ba*(y+1)+x+1;else if(w=="key0")q=ba*y+x;else if(w=="pow")q=pow(ba,i);else if(w=="sq")q=pow(ba*y+x,2);else if(w=="ksq")q=pow(ba*(y+1)+x+1,2);else if(w=="kcu")q=pow(ba*(y+1)+x+1,3);else if(w=="kp4")q=pow(ba*(y+1)+x+1,4);else if(w[0]=='P'){D k=atof((getenv("K")?getenv("K"):"1"));q=pow(5*y+x+k,ba);}else if(w=="SH")q=pow(ba,5*y+x);else if(w=="v2"){q=ba*(y+1)+x+1;v*=v;}else q=0;s+=q*v;}E[y][r]=s;}}
 if(getenv("POS")){string l;while(getline(cin,l)){B b=strtoull(l.c_str(),0,16);int m;m=1;best(b,TAB?TAB[empt(b)]-'0':DEP,&m);printf("%d\n",m);}return 0;}
 if(getenv("OV"))OV=atoi(getenv("OV"));if(getenv("G"))GAM=atof(getenv("G"));if(getenv("SP4"))SP=2;
 int N=atoi(av[7]);uint64_t seed=ac>8?atoll(av[8]):1;int stop=getenv("STOP")?atoi(getenv("STOP")):12;
 atomic<int> ix{0};int hist[16]={0};atomic<long> mvs{0};mutex mu;auto t0=chrono::steady_clock::now();vector<thread> th;
 for(int t=0;t<4;t++)th.emplace_back([&]{int i;while((i=ix++)<N){mt19937_64 g(seed*1000003+i);B b=spawn(spawn(0,g),g);long n=0;while(1){int m;best(b,TAB?TAB[empt(b)]-'0':DEP,&m);if(m<0)for(int q=0;q<4;q++)if(mv(b,q,L,LR)!=b){m=q;break;}if(m<0)break;b=spawn(mv(b,m,L,LR),g);n++;if(top(b)>=stop)break;}
  lock_guard<mutex> l(mu);hist[top(b)]++;mvs+=n;}});
 for(auto&x:th)x.join();double T1=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
 int q=0,w4=0,w1=0;for(int i=10;i<16;i++){w1+=hist[i];if(i>=11)q+=hist[i];if(i>=12)w4+=hist[i];}
 printf("d%d ps%d N%g path%d %s%g N%d 1024 %5.1f 2048 %5.1f 4096 %5.1f mv %ld %.1fs\n",DEP,PS,NN,PATH,w.c_str(),ba,N,100.*w1/N,100.*q/N,100.*w4/N,mvs/N,T1);}
