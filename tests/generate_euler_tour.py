#!/usr/bin/env python3
"""Generate deterministic multi-case fixtures for CSES 1137-style subtree queries."""
from pathlib import Path
SEED=0xE0170A26
OUT=Path(__file__).parent/"data"/"euler-tour-problem"
class RNG:
 def __init__(self,s):self.s=s&0xffffffff
 def next(self):self.s=(1664525*self.s+1013904223)&0xffffffff;return self.s
 def below(self,n):return self.next()%n
def make_case(rng,n,q,shape):
 if shape=="chain":edges=[(v-1,v) for v in range(1,n)]
 elif shape=="star":edges=[(0,v) for v in range(1,n)]
 elif shape=="balanced":edges=[((v-1)//2,v) for v in range(1,n)]
 else:edges=[(rng.below(v),v) for v in range(1,n)]
 vals=[1+rng.below(1000000) for _ in range(n)];ops=[]
 for i in range(q):
  s=rng.below(n);ops.append((1,s,1+rng.below(1000000)) if i%3==0 else (2,s))
 g=[[] for _ in range(n)]
 for u,v in edges:g[u].append(v);g[v].append(u)
 tin=[0]*n;tout=[0]*n;order=[];st=[(0,0,False)]
 while st:
  u,p,out=st.pop()
  if out:tout[u]=len(order);continue
  tin[u]=len(order);order.append(u);st.append((u,p,True))
  for v in reversed(g[u]):
   if v!=p:st.append((v,u,False))
 cur=vals[:];ans=[]
 for op in ops:
  if op[0]==1:cur[op[1]]=op[2]
  else:ans.append(sum(cur[order[i]] for i in range(tin[op[1]],tout[op[1]])))
 return edges,vals,ops,ans
def main():
 rng=RNG(SEED);specs=[(1,20,"random"),(2,30,"chain"),(1000,500,"chain"),(1000,500,"star"),(1023,500,"balanced")]
 specs += [(30+rng.below(171),300,"random") for _ in range(20)]
 cases=[make_case(rng,*s) for s in specs];lines=[str(len(cases))];answers=[]
 for (edges,vals,ops,ans),(n,q,_) in zip(cases,specs):
  lines += [f"{n} {q}"," ".join(map(str,vals))]
  lines += [f"{u+1} {v+1}" for u,v in edges]
  lines += [" ".join(map(str,(op[0],op[1]+1,*op[2:]))) for op in ops]
  answers += list(map(str,ans))
 OUT.mkdir(parents=True,exist_ok=True);(OUT/"01.in").write_text("\n".join(lines)+"\n");(OUT/"01.ans").write_text("\n".join(answers)+"\n")
 print(f"Generated {len(cases)} cases")
}
if __name__=="__main__":main()
