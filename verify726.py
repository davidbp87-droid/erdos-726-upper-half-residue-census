#!/usr/bin/env python3
"""Independent literal verification for Erdős #726 census (small range + controls).
Reads census726 --dump output on stdin/file: lines 'dump n A sel B K'.
Recomputes A,sel,B,K literally from definition for n<=2000 and compares.
Also negative controls: perturbed residue condition and including p=2 must differ.
"""
import sys
Q=10**15
def primes_upto(N):
    sieve=[True]*(N+1); sieve[0]=sieve[1]=False
    for i in range(2,int(N**0.5)+1):
        if sieve[i]:
            for j in range(i*i,N+1,i): sieve[j]=False
    return [i for i in range(N+1) if sieve[i]]
def literal(n,primes,mode="correct"):
    A=sel=B=K=0
    for p in primes:
        if p>n: break
        B+=Q//p
        if p not in (2,5): K+=1
        r=n%p
        if mode=="correct": selected = 2*r>p
        elif mode=="lower_half": selected = 2*r<p
        elif mode=="include_p2_as_odd": selected = (2*r>p) or (p==2 and n%2==1)
        elif mode=="non_strict": selected = 2*r>=p
        if selected:
            A+=Q//p; sel+=1
    return A,sel,B,K
def main():
    path=sys.argv[1] if len(sys.argv)>1 else "-"
    lines=sys.stdin.read().splitlines() if path=="-" else open(path).read().splitlines()
    dump={}
    for line in lines:
        parts=line.split()
        if len(parts)==6 and parts[0]=="dump":
            dump[int(parts[1])]=tuple(int(x) for x in parts[2:])
    assert dump, "no dump lines"
    N=max(dump); primes=primes_upto(N)
    bad=0
    for n in range(0,N+1):
        if n not in dump: continue
        exp=literal(n,primes)
        if exp!=dump[n]:
            bad+=1
            if bad<=5: print("MISMATCH",n,"literal",exp,"census",dump[n])
    print(f"checked n=0..{N}: mismatches={bad}")
    assert bad==0
    # negative controls must differ somewhere in 100..2000
    for mode in ["lower_half","include_p2_as_odd","non_strict"]:
        diff=sum(1 for n in range(100,min(N,2000)+1) if literal(n,primes,mode)!=literal(n,primes))
        print(f"negative control {mode}: differs at {diff} values of n in [100,{min(N,2000)}]")
        assert diff>0
    print("VERIFY726 OK")
if __name__=="__main__":
    main()
