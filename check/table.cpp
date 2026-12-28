// Exact values of F(N) for the output p*x + H*y with z = -x-y, small N.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
typedef long long ll; typedef __int128 LL;
static const ll P=2147483647LL;
static ll inv(ll a){ll r=1,e=P-2;a%=P;if(a<0)a+=P;while(e){if(e&1)r=r*a%P;a=a*a%P;e>>=1;}return r;}
int N; ll p,H; int best; int g[20]; unsigned long long nodes=0;
int lab[8][8];           // 0 = empty
int bestlab[8][8];
struct Space{int d; ll v[16][16];}; // rows 0..N-1: x_i, N..2N-1: y_j as forms in d parameters
int cellsI[64],cellsJ[64];int cnt=0;
int firstI[9],firstJ[9],mult[9];
static bool distinct(const Space&S){
  static ll o[64][16];
  for(int c=0;c<cnt;c++)for(int t=0;t<S.d;t++)o[c][t]=(p*S.v[cellsI[c]][t]+H*S.v[N+cellsJ[c]][t])%P;
  for(int c=0;c<cnt;c++)for(int e=0;e<c;e++)if(!memcmp(o[c],o[e],sizeof(ll)*S.d))return false;
  return true;
}
// maxm[i][j]: largest label among cells weakly above-left
int mx[9][9];
void rec(int pos,const Space&S){
  nodes++;
  if(pos==N*N){ if(cnt>best){best=cnt;memcpy(bestlab,lab,sizeof lab);} return;}
  int i=pos/N,j=pos%N;
  int row=N-j;
  if(cnt+std::min(row+g[N-1-i],g[N-i])<=best)return;
  int up=i?mx[i-1][j]:0, le=j?mx[i][j-1]:0; int lo=std::max(up,le);
  for(int k=lo+1;k<=N;k++){
    lab[i][j]=k; mx[i][j]=k; cellsI[cnt]=i;cellsJ[cnt]=j;cnt++;
    Space T; bool ok=true;
    if(mult[k]==0){
      T=S; firstI[k]=i;firstJ[k]=j; ok=distinct(T);
    } else {
      ll f[16];int piv=-1;
      for(int t=0;t<S.d;t++){f[t]=(S.v[i][t]+S.v[N+j][t]-S.v[firstI[k]][t]-S.v[N+firstJ[k]][t])%P;if(f[t]<0)f[t]+=P;if(f[t])piv=t;}
      if(piv<0)T=S; else {
        ll iv=inv(f[piv]);T.d=S.d-1;
        for(int r=0;r<2*N;r++){ll c=S.v[r][piv]*iv%P;int q=0;for(int t=0;t<S.d;t++)if(t!=piv){ll z=(S.v[r][t]-c*f[t])%P;if(z<0)z+=P;T.v[r][q++]=z;}}
      }
      ok=distinct(T);
    }
    if(ok){mult[k]++;rec(pos+1,T);mult[k]--;}
    cnt--;
  }
  lab[i][j]=0;mx[i][j]=lo;rec(pos+1,S);
}
int main(int c,char**v){
  N=atoi(v[1]);p=atoll(v[2]);H=atoll(v[3]);best=c>4?atoi(v[4]):0;
  for(int r=0;r<=N;r++){int b=1<<30;for(int t=0;t<=r;t++)b=std::min(b,t*N+(r-t)*(N-t));g[r]=b;}
  Space S;S.d=2*N;memset(S.v,0,sizeof S.v);for(int i=0;i<2*N;i++)S.v[i][i]=1;
  memset(lab,0,sizeof lab);
  rec(0,S);
  int d=std::max(0LL,N-H);int top=(3*N*N+3)/4;
  printf("N=%d p=%lld H=%lld F=%d top=%d D=%d d(p+d)=%lld nodes=%llu\n",N,p,H,best,top,top-best,d*(p+d),nodes);
  if(c>5)for(int i=0;i<N;i++){for(int j=0;j<N;j++)printf("%c",bestlab[i][j]?'0'+bestlab[i][j]:'.');puts("");}
}
