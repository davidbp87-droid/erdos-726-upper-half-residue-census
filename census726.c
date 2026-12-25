// Erdős #726 finite census: S(n)=sum_{p<=n, n mod p > p/2} 1/p, H(n)=sum_{p<=n}1/p, R(n)=2S(n)/H(n)
// Exact rational enclosures with Q=10^15 (see README): 
//   A(n)=sum_{selected p} floor(Q/p), C(n)=#{selected p: p not | Q}
//   B(n)=sum_{p<=n} floor(Q/p),      K(n)=#{p<=n: p not | Q}
//   2A/(B+K) <= R(n) <= 2(A+C)/B
// Segmented difference arrays over selected-residue intervals:
//   odd prime p contributes exactly for n in [kp+(p+1)/2, (k+1)p-1], k>=1. p=2 never contributes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
static const int64_t Q = 1000000000000000LL; // 10^15
typedef struct {
  long long lo, hi; // inclusive range tracked
  int started;
  __int128 minLoNum, minLoDen; long long minLoN;
  __int128 minUpNum, minUpDen; long long minUpN;
  __int128 maxLoNum, maxLoDen; long long maxLoN;
  __int128 maxUpNum, maxUpDen; long long maxUpN;
  long long cntBelowHalf, cntAboveHalf, ambHalf;
  long long cntBelow09, cntAbove11, ambBand;
} Range;
static int cmp_frac(__int128 a,__int128 b,__int128 c,__int128 d){ // a/b vs c/d, b,d>0
  __int128 l=a*d, r=c*b; return l<r?-1:(l>r?1:0);
}
static void range_update(Range*R,long long n,__int128 loN,__int128 loD,__int128 upN,__int128 upD){
  if(n<R->lo||n>R->hi) return;
  if(!R->started){ R->started=1;
    R->minLoNum=loN;R->minLoDen=loD;R->minLoN=n;
    R->minUpNum=upN;R->minUpDen=upD;R->minUpN=n;
    R->maxLoNum=loN;R->maxLoDen=loD;R->maxLoN=n;
    R->maxUpNum=upN;R->maxUpDen=upD;R->maxUpN=n;
  } else {
    if(cmp_frac(loN,loD,R->minLoNum,R->minLoDen)<0){R->minLoNum=loN;R->minLoDen=loD;R->minLoN=n;}
    if(cmp_frac(upN,upD,R->minUpNum,R->minUpDen)<0){R->minUpNum=upN;R->minUpDen=upD;R->minUpN=n;}
    if(cmp_frac(loN,loD,R->maxLoNum,R->maxLoDen)>0){R->maxLoNum=loN;R->maxLoDen=loD;R->maxLoN=n;}
    if(cmp_frac(upN,upD,R->maxUpNum,R->maxUpDen)>0){R->maxUpNum=upN;R->maxUpDen=upD;R->maxUpN=n;}
  }
  // R vs 1/2: upper<1/2 <=> 2*upN<upD ; lower>1/2 <=> 2*loN>loD
  if(2*upN<upD) R->cntBelowHalf++; else if(2*loN>loD) R->cntAboveHalf++; else R->ambHalf++;
  // band [0.9,1.1]: below: upper<9/10; above: lower>11/10
  if(10*upN<9*upD) R->cntBelow09++; else if(10*loN>11*loD) R->cntAbove11++; else R->ambBand++;
}
static void print_frac(const char*label,__int128 num,__int128 den,long long n){
  long double v=(long double)num/(long double)den;
  printf("  %s = %.15Lf  (at n=%lld)\n",label,v,n);
}
static void range_print(const char*name,Range*R){
  printf("range %s [%lld,%lld]\n",name,R->lo,R->hi);
  print_frac("min_lower_enclosure",R->minLoNum,R->minLoDen,R->minLoN);
  print_frac("min_upper_enclosure (=upper bound for min R, witness)",R->minUpNum,R->minUpDen,R->minUpN);
  print_frac("max_lower_enclosure (=lower bound for max R, witness)",R->maxLoNum,R->maxLoDen,R->maxLoN);
  print_frac("max_upper_enclosure",R->maxUpNum,R->maxUpDen,R->maxUpN);
  printf("  counts R<1/2: %lld  R>1/2: %lld  ambiguous_vs_1/2: %lld\n",R->cntBelowHalf,R->cntAboveHalf,R->ambHalf);
  printf("  counts R<0.9: %lld  R>1.1: %lld  not_certified_outside_[0.9,1.1]: %lld\n",R->cntBelow09,R->cntAbove11,R->ambBand);
}
int main(int argc,char**argv){
  long long N=100000000LL; long long block=10000000LL; int dump=0; int perturb=0;
  for(int i=1;i<argc;i++){
    if(strcmp(argv[i],"--N")==0) N=atoll(argv[++i]);
    else if(strcmp(argv[i],"--block")==0) block=atoll(argv[++i]);
    else if(strcmp(argv[i],"--dump")==0) dump=1;
    else if(strcmp(argv[i],"--perturb-interval-end")==0) perturb=1; // negative control only
    else { fprintf(stderr,"unknown arg %s\n",argv[i]); return 2; }
  }
  struct timespec t0; clock_gettime(CLOCK_MONOTONIC,&t0);
  // sieve odd-only bitset
  long long half=(N+1)/2;
  uint8_t* comp=calloc((half+7)/8,1);
  for(long long i=3;i*i<=N;i+=2){
    if(!(comp[(i/2)/8]>>((i/2)%8)&1)){
      for(long long j=i*i;j<=N;j+=2*i) comp[(j/2)/8]|=1<<((j/2)%8);
    }
  }
  long long cap=6000000; if(N>100000000LL) cap=N/10;
  uint32_t* primes=malloc(cap*sizeof(uint32_t));
  int64_t* weight=malloc(cap*sizeof(int64_t)); // floor(Q/p)
  long long np=0;
  primes[np]=2; weight[np]=Q/2; np++;
  for(long long i=3;i<=N;i+=2){
    if(!(comp[(i/2)/8]>>((i/2)%8)&1)){
      if(np>=cap){cap*=2;primes=realloc(primes,cap*sizeof(uint32_t));weight=realloc(weight,cap*sizeof(int64_t));}
      primes[np]=(uint32_t)i; weight[np]=Q/i; np++;
    }
  }
  free(comp);
  printf("N=%lld block=%lld Q=%lld primes=%lld largest_prime=%u perturb=%d\n",N,block,(long long)Q,np,primes[np-1],perturb);
  Range ranges[16]; const char* names[16]; int nr=0;
  long long lo=100;
  while(lo<=N){ long long hi=lo*10-1; if(hi>N)hi=N; if(hi>=lo){ranges[nr]=(Range){.lo=lo,.hi=hi}; char*nm=malloc(64); snprintf(nm,64,"decade_%lld_%lld",lo,hi); names[nr]=nm; nr++;} lo*=10; }
  ranges[nr]=(Range){.lo=100,.hi=N}; names[nr]="aggregate_100_N"; nr++;
  if(N>=10000000LL){ ranges[nr]=(Range){.lo=100,.hi=10000000LL}; names[nr]="control_100_1e7"; nr++; }
  if(N>=10000000LL){ ranges[nr]=(Range){.lo=10000000LL,.hi=N}; names[nr]="from_1e7_to_N"; nr++; }
  if(N>10000000LL){ ranges[nr]=(Range){.lo=10000001LL,.hi=N}; names[nr]="new_1e7_exclusive_to_N"; nr++; }
  int64_t* diffA=malloc((block+2)*sizeof(int64_t));
  int32_t* diffC=malloc((block+2)*sizeof(int32_t));
  int64_t A=0; long long sel=0; int64_t B=0; long long K=0; long long pidx=0;
  long long intervals=0;
  for(long long L=0;L<=N;L+=block){
    long long Rr=L+block-1; if(Rr>N)Rr=N;
    long long blen=Rr-L+1;
    memset(diffA,0,(blen+1)*sizeof(int64_t));
    memset(diffC,0,(blen+1)*sizeof(int32_t));
    long long pmax=(2*Rr-1)/3;
    for(long long pi=1;pi<np;pi++){
      long long p=primes[pi];
      if(p>pmax) break;
      long long len=(p-1)/2 + perturb;
      long long s1=p+(p+1)/2; // k=1 start
      long long k=1;
      if(s1+len-1<L){
        // smallest k>=1 with kp+(p+1)/2+len-1>=L
        long long need=L-len+1-(p+1)/2; // kp>=need
        k=(need+p-1)/p; if(k<1)k=1;
      }
      for(;;k++){
        long long s=k*p+(p+1)/2;
        if(s>Rr) break;
        long long e=s+len-1;
        if(e<L) continue;
        if(s>=L){ diffA[s-L]+=weight[pi]; diffC[s-L]+=1; intervals++; }
        if(e+1>L && e+1<=Rr+1){ diffA[e+1-L]-=weight[pi]; diffC[e+1-L]-=1; }
      }
    }
    for(long long n=L;n<=Rr;n++){
      A+=diffA[n-L]; sel+=diffC[n-L];
      while(pidx<np && primes[pidx]<=n){ B+=weight[pidx]; if(primes[pidx]!=2&&primes[pidx]!=5) K++; pidx++; }
      if(dump){ printf("dump %lld %lld %lld %lld %lld\n",n,(long long)A,sel,(long long)B,K); continue; }
      if(n<100) continue;
      long long Csel=sel-((n>=5 && n%5>=3)?1:0);
      __int128 loN=2*(__int128)A, loD=(__int128)B+K;
      __int128 upN=2*(__int128)(A+Csel), upD=(__int128)B;
      for(int i=0;i<nr;i++) range_update(&ranges[i],n,loN,loD,upN,upD);
      long long t=n; int isPow=1; while(t>1){ if(t%10){isPow=0;break;} t/=10; }
      if(isPow||n==N){
        long double rlo=(long double)loN/(long double)loD;
        long double rup=(long double)upN/(long double)upD;
        long double Sapprox=(long double)A/(long double)Q;
        long double norm=Sapprox/(0.5L*logl(logl((long double)n)));
        printf("endpoint n=%lld R_in_[%.15Lf,%.15Lf] S_approx=%.12Lf S/(0.5loglogn)_approx=%.12Lf A=%lld sel=%lld B=%lld K=%lld\n",
               n,rlo,rup,Sapprox,norm,(long long)A,sel,(long long)B,K);
      }
    }
    A+=diffA[blen]; sel+=diffC[blen]; // intervals ending at Rr leave before next block
    struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t);
    double el=(t.tv_sec-t0.tv_sec)+(t.tv_nsec-t0.tv_nsec)/1e9;
    fprintf(stderr,"block [%lld,%lld] done elapsed=%.1fs intervals=%lld\n",L,Rr,el,intervals);
  }
  if(!dump) for(int i=0;i<nr;i++) range_print(names[i],&ranges[i]);
  printf("selected_intervals_with_start_le_N=%lld\n",intervals);
  struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t);
  printf("elapsed_seconds=%.3f\n",(t.tv_sec-t0.tv_sec)+(t.tv_nsec-t0.tv_nsec)/1e9);
  return 0;
}
