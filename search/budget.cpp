// heuristic lab: eval = sum of row tables + column tables. env knobs.
#include <bits/stdc++.h>
#include <thread>
#include <atomic>
using namespace std; typedef uint64_t B; typedef uint16_t R; typedef double F;
static R L[65536],LR[65536],A[65536],Z[65536]; static F RT[4][65536],CT[4][65536];
static double ge(const char*n,double d){char*s=getenv(n);return s?atof(s):d;}
static R rev(int r){return (r>>12)|((r>>4)&0xF0)|((r<<4)&0xF00)|((r<<12)&0xF000);}
static R slide(int r){int a[4],o[4]={0},n=0,c=0;for(int i=0;i<4;i++){a[i]=r>>4*i&15;if(a[i]){if(c&&o[n-1]==a[i]&&a[i]<15){o[n-1]++;c=0;}else{o[n++]=a[i];c=1;}}}return o[0]|o[1]<<4|o[2]<<8|o[3]<<12;}
static R sloppy(int r,int up){int a[4];for(int i=0;i<4;i++)a[i]=r>>4*i&15;for(int p=0;p<3;p++)for(int i=0;i<4;i++){int j=up?i+1:i-1;if(j<0||j>3)continue;if(!a[j]){a[j]=a[i];a[i]=0;}else if(a[j]==a[i]&&a[i]<15){a[j]++;a[i]=0;}}return a[0]|a[1]<<4|a[2]<<8|a[3]<<12;}
static const char*SEQ="000100";
static R seqs(int r,int up){int a[4];for(int i=0;i<4;i++)a[i]=r>>4*i&15;for(const char*q=SEQ;*q;q++)for(int i=0;i<4;i++){int j=up?i+1:i-1;if(j<0||j>3)continue;if(!a[i])continue;if(*q=='0'){if(!a[j]){a[j]=a[i];a[i]=0;}}else if(a[j]==a[i]&&a[i]<15){a[j]++;a[i]=0;}}return a[0]|a[1]<<4|a[2]<<8|a[3]<<12;}
static inline B T(B x){B a1=x&0xF0F00F0FF0F00F0FULL,a2=x&0x0000F0F00000F0F0ULL,a3=x&0x0F0F00000F0F0000ULL;B a=a1|(a2<<12)|(a3>>12);B b1=a&0xFF00FF0000FF00FFULL,b2=a&0x00FF00FF00000000ULL,b3=a&0x00000000FF00FF00ULL;return b1|(b2>>24)|(b3<<24);}
static inline B app(B b,R*t){return (B)t[b&65535]|(B)t[b>>16&65535]<<16|(B)t[b>>32&65535]<<32|(B)t[b>>48]<<48;}
static inline B mv(B b,int m,R*a,R*z){return m==0?app(b,z):m==1?app(b,a):m==2?T(app(T(b),z)):T(app(T(b),a));}
static inline int empt(B x){x|=x>>2&0x3333333333333333ULL;x|=x>>1;x=~x&0x1111111111111111ULL;return x?__builtin_popcountll(x):0;}
static inline F ev(B c){B t=T(c);F s=0;for(int i=0;i<4;i++)s+=RT[i][c>>16*i&65535]+CT[i][t>>16*i&65535];return s;}
static int PATH,P4;static long BUD=0;static F PW,PG;static double DEAD;static thread_local long WORK=0;
struct Ent{B b;int d;F v;};static const int TS=1<<18;static thread_local vector<Ent> tt;
static F best(B b,int d,int*bm){static const int O[4]={2,0,1,3};WORK++;
 Ent*e=0;if(!bm&&d>0){e=&tt[(b*0x9E3779B97F4A7C15ULL>>40^d*7919)&(TS-1)];if(e->b==b&&e->d==d)return e->v;}
 F r=bm?-1e30:DEAD;int g=-1;bool any=false;for(int q=0;q<4;q++){int m=O[q];B c=mv(b,m,A,Z);if(c==b)continue;
 F v=0;if(PATH||!d)v=ev(c);if(d){F s=0;int k=0;for(B t=1;t;t<<=4)if(!(c&t*15)){k++;F x=best(c|t,d-1,0);if(P4)x=(1-PW)*x+PW*best(c|t*2,d-1,0);s+=x;}v+=PG*s/k;}
 if(!any||v>r){r=v;g=m;any=true;}}if(bm)*bm=g;if(e)*e={b,d,r};return r;}
static double KD=0,QB=0,Q4=.25,QK=1;struct En2{B b;double q;F v;};static thread_local vector<En2> t2;
static F bq(B b,double q,int*bm){static const int O[4]={2,0,1,3};WORK++;En2*e=0;
 if(!bm){uint64_t h;memcpy(&h,&q,8);e=&t2[((b^h*0xff51afd7ed558ccdULL)*0x9E3779B97F4A7C15ULL)>>44];if(e->b==b&&e->q==q)return e->v;}
 F r=DEAD;int g=-1;bool any=false;for(int z=0;z<4;z++){int m=O[z];B c=mv(b,m,A,Z);if(c==b)continue;int k=empt(c);double n=q/(k+QK);F v;
  if(n<=1)v=ev(c);else{F s=0;for(B t=1;t;t<<=4)if(!(c&t*15))s+=(1-PW)*bq(c|t,n,0)+PW*bq(c|t*2,n*Q4,0);v=s/(k+KD);}
  if(!any||v>r){r=v;g=m;any=true;}}if(bm)*bm=g;if(e)*e={b,q,r};return r;}
static B spawn(B b,mt19937_64&g){int k=g()%empt(b);int v=g()%10?1:2;for(int i=0;i<16;i++)if(!(b>>(4*i)&15)&&!k--)return b|(B)v<<(4*i);return b;}
static int top(B b){int mx=0;for(int j=0;j<16;j++)mx=max<int>(mx,b>>(4*j)&15);return mx;}
int main(int ac,char**av){const char*TAB=av[1];int N=atoi(av[2]);uint64_t seed=atoll(av[3]);
 PATH=ge("PATH",0);BUD=ge("BUD",0);QB=ge("QB",0);KD=ge("KD",0);Q4=ge("Q4",.25);QK=ge("QK",1);P4=ge("P4",0);PW=ge("PW",.1);PG=ge("PG",1);DEAD=ge("DEAD",0);int ex=ge("EXACT",1);if(getenv("SEQ"))SEQ=getenv("SEQ");
 double wp=ge("WP",0),pe=ge("PE",2),we=ge("WE",0),ws=ge("WS",0),wl=ge("WL",0),wm=ge("WM",0),nn=ge("NN",0),wq=ge("WQ",0),qe=ge("QE",3.5),mono=ge("MONO",0),me=ge("ME",4),k0=ge("C0",0),wsn=ge("WSN",0),snb=ge("SNB",2),lv=ge("LV",0),wmn=ge("WMN",0),wpr=ge("WPR",0),mn=ge("MN",0),mw=ge("MW",1),md=ge("MD",0),ve=ge("VE",1);
 for(int r=0;r<65536;r++){L[r]=slide(r);LR[rev(r)]=rev(L[r]);}
 for(int r=0;r<65536;r++){A[r]=ex==3?seqs(r,0):ex?L[r]:sloppy(r,0);Z[r]=ex==3?seqs(r,1):ex?LR[r]:sloppy(r,1);int e[4];double v[4];for(int i=0;i<4;i++){e[i]=r>>4*i&15;v[i]=e[i]?1<<e[i]:0;}
  double sym=0;for(int i=0;i<4;i++){if(!e[i])sym+=we/2;if(e[i])sym-=wq*pow(e[i],qe);}
  for(int i=0;i<3;i++){sym-=ws*fabs(v[i]-v[i+1]);sym-=wl*abs(e[i]-e[i+1]);if(e[i]&&e[i]==e[i+1])sym+=wm;sym-=wmn*min(v[i],v[i+1])*(v[i]!=v[i+1]);sym+=wpr*v[i]*v[i+1];}
  sym+=mn*(min(v[0],v[1])+min(v[1],v[2])+min(v[2],v[3])+mw*v[3]);double l=0,rr=0;for(int i=0;i<3;i++){double a=lv?pow(v[i],lv):pow(e[i],me),b=lv?pow(v[i+1],lv):pow(e[i+1],me);if(a>b)l+=a-b;else rr+=b-a;}sym-=mono*(md?l:min(l,rr));
  if(nn){double em=0,mg=0,sm=0;int prev=0,cnt=0;for(int i=0;i<4;i++){sm+=pow(e[i],3.5);if(!e[i])em++;else{if(prev==e[i])cnt++;else if(cnt>0){mg+=1+cnt;cnt=0;}prev=e[i];}}if(cnt>0)mg+=1+cnt;sym+=270*em+700*mg-47*min(l,rr)-11*sm+nn;}
  for(int y=0;y<4;y++){double s=0;for(int x=0;x<4;x++){s+=wp*pow(5*y+x+1,pe)*pow(v[x],ve)+wsn*pow(snb,y&1?4*y+3-x:4*y+x)*v[x]/65536;}RT[y][r]=s+sym+(y==0?k0:0);CT[y][r]=sym;}}
 if(getenv("POS")){tt.assign(TS,{0,0,0});t2.assign(1<<20,{0,0,0});string l;while(getline(cin,l)){B b=strtoull(l.c_str(),0,16);int m;{if(QB)bq(b,QB,&m);else best(b,TAB[empt(b)]-'0',&m);}printf("%d\n",m);}return 0;}
 if(getenv("CR")){ifstream f(getenv("CR"));vector<B> P;string l;while(getline(f,l))P.push_back(strtoull(l.c_str(),0,16));atomic<int> ix{0},lost{0},done{0};atomic<long> nm{0},wk{0};auto t0=chrono::steady_clock::now();vector<thread> th;double lim=ge("LIM",60);int M=P.size()*N;
  for(int t=0;t<4;t++)th.emplace_back([&]{tt.assign(TS,{0,0,0});t2.assign(1<<20,{0,0,0});int i;while((i=ix++)<M){if(chrono::duration<double>(chrono::steady_clock::now()-t0).count()>lim)break;mt19937_64 g(seed*1000003+i);B b=P[(long)i*7919%P.size()];int n=0;bool dead=false;while(top(b)<11&&n<100){int m;if(BUD){long w0=WORK;for(int d=1;d<12;d++){best(b,d,&m);if(m<0||WORK-w0>BUD)break;}}else {if(QB)bq(b,QB,&m);else best(b,TAB[empt(b)]-'0',&m);}if(m<0){dead=true;break;}b=spawn(mv(b,m,L,LR),g);n++;}lost+=dead;done++;nm+=n;wk+=WORK;WORK=0;}});for(auto&x:th)x.join();
  double p=1.*lost/done;printf("dies %5.2f%% +-%.2f of %d  boards/move %ld  %.0fs\n",100*p,100*sqrt(p*(1-p)/done),(int)done,(long)wk/max<long>(1,nm),chrono::duration<double>(chrono::steady_clock::now()-t0).count());return 0;}
 atomic<int> ix{0};int hist[16]={0};atomic<long> mvs{0},work{0},wmv{0};mutex mu;auto t0=chrono::steady_clock::now();vector<thread> th;double lim=ge("LIM",25);
 for(int t=0;t<4;t++)th.emplace_back([&]{tt.assign(TS,{0,0,0});t2.assign(1<<20,{0,0,0});int i;while((i=ix++)<N){if(chrono::duration<double>(chrono::steady_clock::now()-t0).count()>lim)break;mt19937_64 g(seed*1000003+i);B b=spawn(spawn(0,g),g);long n=0;vector<B> H;while(top(b)<11){H.push_back(b);int m;if(BUD){long w0=WORK;for(int d=1;d<12;d++){best(b,d,&m);if(m<0||WORK-w0>BUD)break;}}else {if(QB)bq(b,QB,&m);else best(b,TAB[empt(b)]-'0',&m);}if(m<0)break;b=spawn(mv(b,m,L,LR),g);n++;}
  lock_guard<mutex> l(mu);if(top(b)<11&&getenv("DUMP"))for(int k:{12,20,30,45,60})if((int)H.size()>k)printf("P %llx\n",(unsigned long long)H[H.size()-1-k]);hist[top(b)]++;if(top(b)>=11)wmv+=n;mvs+=n;work+=WORK;WORK=0;}});
 for(auto&x:th)x.join();double T1=chrono::duration<double>(chrono::steady_clock::now()-t0).count();int tot=0;for(int i=0;i<16;i++)tot+=hist[i];
 printf("win %6.2f  lost %d of %d  moves-to-win %.1f  boards/move %ld  %.0fs\n",100.*hist[11]/tot,tot-hist[11],tot,(double)wmv/max(1,hist[11]),(long)work/max<long>(1,mvs),T1);}
