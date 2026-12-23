// tcs: tiny context-mixing compressor + match model. Decisions = machine-authored proven lanes (L(...) below). tcs c|d in out
#include <stdio.h>
#include <stdlib.h>
#define L(n,e) static inline int n(int x){return e;}
L(DPRED,((x&-65536)-(x&65535)))
L(UPD4,((x+((-65536-(x|-65536))>>(4&31)))-(65535&(-65536-((x&-65536)>>(4&31))))))
L(SQIDX,(16+(x>>(7&31))))
L(SQFRAC,(x&127))
L(NEGP,(x&(x>>31)))
L(TOPSAME,((x>>31)-(((x>>(24&31))-1)>>31)))
L(HASH22,(4194303&(((int)((unsigned)(x)*(unsigned)(-1640531535)))>>(10&31))))
L(MASK,((x-x)-x))
L(LOWOFF,((x|32)-97))
L(IN26,((x>>31)-((x-26)>>31)))
L(MIN15,((x & ((x - 16) >> 31)) + (15 & ((15 - x) >> 31))))
typedef unsigned U;enum{N=7,M=4194303};
static unsigned short*T[N],MT[32];static int W[256][N+1],ST[4096],st[N+1],p,c0=1,D,bp,mi;static U r[N],ix[N],x1,x2=~0u,x,c4,c8,wh,*MH,mp,ml,P;static unsigned char*B;
static const int Q[33]={1,2,3,6,10,16,27,45,73,120,194,310,488,747,1101,1546,2047,2549,2994,3348,3607,3785,3901,3975,4022,4050,4068,4079,4085,4089,4092,4093,4094};
static FILE*I,*O;
static int sq(int d){d-=NEGP(d+2047);d=2047+NEGP(d-2047);int i=SQIDX(d),w=SQFRAC(d);return(Q[i]*(128-w)+Q[i+1]*w+64)>>7;}
static void ctx(void){U h[N]={0,c4&255,c4&65535,c4&16777215,c4,c4^HASH22(c8&65535)*7,wh};for(int i=0;i<N;i++)r[i]=h[i]*0x2545F491u+i*0x9E3779B9u;}
static int bit(int y){
  long long dot=0;for(int i=0;i<N;i++){ix[i]=i?HASH22(r[i]+c0):c0;st[i]=ST[T[i][ix[i]]>>4];dot+=W[c0][i]*st[i];}
  int e8=B[mp]+256;mi=ml&&e8>>(8-bp)==c0?MIN15(ml)<<1|(e8>>(7-bp)&1):0;st[N]=ST[MT[mi]>>4];dot+=(long long)W[c0][N]*st[N];
  p=sq((int)(dot>>16));U xm=x1+((x2-x1)>>12)*p;
  if(D)y=x<=xm;U m=MASK(y);x2=(xm&m)|(x2&~m);x1=((xm+1)&~m)|(x1&m);
  while(TOPSAME(x1^x2)){if(D)x=x<<8|(getc(I)&255);else putc(x2>>24,O);x1<<=8;x2=x2<<8|255;}
  int e=((y<<12)-p);for(int i=0;i<=N;i++)W[c0][i]+=st[i]*e>>12;for(int i=0;i<N;i++)T[i][ix[i]]=UPD4(y<<16|T[i][ix[i]]);MT[mi]=UPD4(y<<16|MT[mi]);
  c0=c0<<1|y;bp++;return y;}
static void byte(int c){c8=c8<<8|c4>>24;c4=c4<<8|c;ml=ml&&B[mp]==c?(mp++,ml+1):0;B[P++]=c;U h=HASH22(c4*0x2F0B4E37u+(c8&255));if(!ml&&(mp=MH[h]))ml=1;MH[h]=P;bp=0;U a=MASK(IN26(LOWOFF(c)));wh=((wh+(c|32))*0x2F0B4E37u)&a;c0=1;ctx();}
int main(int k,char**v){
  if(k<4)return 2;I=fopen(v[2],"rb");O=fopen(v[3],"wb");D=*v[1]=='d';
  for(int i=0;i<N;i++){T[i]=malloc(2*(M+1));for(int j=0;j<=M;j++)T[i][j]=32768;for(int j=0;j<256;j++)W[j][i]=1<<14;}for(int j=0;j<256;j++)W[j][N]=1<<14;for(int j=0;j<32;j++)MT[j]=32768;MH=calloc(M+1,4);
  for(int a=-2047,b=0;a<2048;a++)for(int s=sq(a);b<=s;b++)ST[b]=a;for(int b=4094;b<4096;b++)ST[b]=2047;
  long n,i;ctx();
  if(D){fread(&n,8,1,I);B=malloc(n+1);for(int j=0;j<4;j++)x=x<<8|(getc(I)&255);for(i=0;i<n;i++){for(int j=0;j<8;j++)bit(0);int c=c0&255;putc(c,O);byte(c);}}
  else{fseek(I,0,2);n=ftell(I);rewind(I);B=malloc(n+1);fwrite(&n,8,1,O);for(i=0;i<n;i++){int c=getc(I);for(int j=7;j>=0;j--)bit(c>>j&1);byte(c);}putc(x1>>24,O);}
  fclose(O);return 0;}
