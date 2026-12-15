#!/usr/bin/env python3
"""Перепроверка fixParity строго на простых графах (без петель и кратных рёбер)."""
import itertools, os, random, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from harness import run

def K(n):
    return [(a, b) for a in range(1, n + 1) for b in range(a + 1, n + 1)]

def is_simple(edge_list):
    s = [frozenset(e) for e in edge_list]
    return all(len(e) == 2 for e in s) and len(set(s)) == len(s)

def after_chaining(n, edges):
    adj = {v: set() for v in range(1, n + 1)}
    for a, b in edges:
        adj[a].add(b); adj[b].add(a)
    seen, roots = set(), []
    for v in range(1, n + 1):
        if v not in seen:
            roots.append(v)
            st = [v]; seen.add(v)
            while st:
                x = st.pop()
                for y in adj[x]:
                    if y not in seen:
                        seen.add(y); st.append(y)
    chain = [(roots[j], roots[j + 1]) for j in range(len(roots) - 1)]
    return list(edges) + chain, chain

def fix_parity_simple(n, edges):
    """Минимальный набор НОВЫХ простых рёбер, после которого все степени чётные. None, если нельзя."""
    have = {frozenset(e) for e in edges}
    non = [e for e in K(n) if frozenset(e) not in have]
    deg = [0] * (n + 1)
    for a, b in edges:
        deg[a] += 1; deg[b] += 1
    for k in range(len(non) + 1):
        for add in itertools.combinations(non, k):
            d = deg[:]
            for a, b in add:
                d[a] += 1; d[b] += 1
            if all(x % 2 == 0 for x in d[1:]):
                return list(add)
    return None

random.seed(1)
total = prog_no = parity_bug = 0
examples = []
for i in range(400):
    n = random.randint(2, 6)
    edges = [e for e in K(n) if random.random() < random.random()]
    if not edges:
        continue
    assert is_simple(edges)
    total += 1
    inp = "%d\n" % n + "".join("%d %d\n" % e for e in edges)
    code, out, err, _ = run(inp)
    if "can't be Eulerian" not in (out or ""):
        continue
    prog_no += 1
    g2, chain = after_chaining(n, edges)
    assert is_simple(g2), "цепочка компонент сама дала кратное ребро?!"
    fix = fix_parity_simple(n, g2)
    if fix is not None:
        full = g2 + fix
        assert is_simple(full)  # итоговый граф простой: ни петель, ни кратных
        parity_bug += 1
        examples.append((n, edges, chain, fix, out.strip()))

print("простых случайных графов: %d" % total)
print("программа ответила «нельзя»: %d" % prog_no)
print("из них fixParity мог бы исправить ТОЛЬКО новыми простыми рёбрами: %d\n" % parity_bug)
examples.sort(key=lambda x: (x[0], len(x[1])))
for n, e, ch, fx, o in examples[:4]:
    print("n=%d рёбра=%s" % (n, e))
    print("   цепочка компонент добавила: %s" % ch)
    print("   программа: %s" % o)
    print("   достаточно добавить: %s  (граф остаётся простым)\n" % fx)
