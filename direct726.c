// Independent literal verifier for #726: for each given n, loop over primes p<=n,
// test 2*(n%p)>p literally, accumulate exact integer A,sel,B,K with Q=10^15.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
static const int64_t Q=1000000000000000LL;
int main(int argc,char**argv){
  long long maxn=0; for(int i=1;i<argc;i++){ long long n=atoll(argv[i]); if(n>maxn)maxn=n; }
  long long half=(maxn+1)/2;
  uint8_t* comp=calloc((half+7)/8,1);
  for(long long i=3;i*i<=maxn;i+=2) if(!(comp[(i/2)/8]>>((i/2)%8)&1))
    for(long long j=i*i;j<=maxn;j+=2*i) comp[(j/2)/8]|=1<<((j/2)%8);
  // prime list
  long long cap=maxn/10+100, np=0; uint32_t* pr=malloc(cap*sizeof(uint32_t));
  pr[np++]=2;
  for(long long i=3;i<=maxn;i+=2) if(!(comp[(i/2)/8]>>((i/2)%8)&1)){ if(np>=cap){cap*=2;pr=realloc(pr,cap*sizeof(uint32_t));} pr[np++]=(uint32_t)i; }
  for(int a=1;a<argc;a++){
    long long n=atoll(argv[a]);
    int64_t A=0,B=0; long long sel=0,K=0;
    long double S=0,H=0;
    for(long long i=0;i<np && pr[i]<=n;i++){
      long long p=pr[i]; B+=Q/p; if(p!=2&&p!=5)K++; H+=1.0L/p;
      if(2*(n%p)>p){ A+=Q/p; sel++; S+=1.0L/p; }
    }
    long long Csel=sel-((n>=5&&n%5>=3)?1:0);
    long double lo=2.0L*A/(B+K), up=2.0L*(A+Csel)/B;
    printf("n=%lld A=%lld sel=%lld B=%lld K=%lld R_enclosure=[%.15Lf,%.15Lf] R_direct=%.15Lf S_direct=%.12Lf\n",
      n,(long long)A,sel,(long long)B,K,lo,up,2*S/H,S);
  }
  return 0;
}
