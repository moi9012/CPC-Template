#!/usr/bin/env python3
"""Deterministic multi-case fixtures for CSES 2134-style path maximum queries."""
from pathlib import Path
OUT=Path(__file__).parent/"data"/"hld-problem"
state=0xA11CE2026
def nxt():
 global state
 state=(1664525*state+1013904223)&0xffffffff
 return state
def below(n):return nxt()%n
def main():
 specs=[(1,20,"random"),(2,30,"chain"),(1000,500,"chain"),(1000,500,"star"),(1023,500,"balanced")]
 specs += [(30+below(171),300,"random") for _ in range(20)]
 lines=[str(len(specs))];answers=[]
 for n,q,shape in specs:
  if shape=="chain":edges=[(v-1,v) for v in range(1,n)]
  elif shape=="star":edges=[(0,v) for v in range(1,n)]
  elif shape=="balanced":edges=[((v-1)//2,v) for v in range(1,n)]
  else:edges=[(below(v),v) for v in range(1,n)]
  vals=[int(nxt()%2000001)-1000000 for _ in range(n)]
  g=[[] for _ in range(n)]
  for u,v in edges:g[u].append(v);g[v].append(u)
  ops=[]
  for i in range(q):
   u=below(n);v=below(n)
   ops.append((1,u,int(nxt()%2000001)-1000000) if i%3==0 else (2,u,v))
  lines.append(f"{n} {q}");lines.append(" ".join(map(str,vals)))
  lines.extend(f"{u+1} {v+1}" for u,v in edges)
  for op in ops:
   if op[0]==1:lines.append(f"1 {op[1]+1} {op[2]}");vals[op[1]]=op[2]
   else:
    _,u,v=op;par=[-1]*n;par[u]=u;stack=[u]
    for x in stack:
     if x==v:break
     for y in g[x]:
      if par[y]==-1:par[y]=x;stack.append(y)
    path=[];x=v
    while x!=u:path.append(x);x=par[x]
    path.append(u);answers.append(str(max(vals[x] for x in path)))
    lines.append(f"2 {u+1} {v+1}")
 OUT.mkdir(parents=True,exist_ok=True)
 (OUT/"01.in").write_text("\n".join(lines)+"\n")
 (OUT/"01.ans").write_text("\n".join(answers)+"\n")
 print(f"Generated {len(specs)} cases")
if __name__=="__main__":main()
