#!/usr/bin/env python3
import random, sys
sys.path.insert(0, __import__("os").path.dirname(__file__))
from harness import run, judge

def g(n, edges):
    return "%d\n" % n + "".join("%d %d\n" % e for e in edges)

K = lambda n: [(a, b) for a in range(1, n + 1) for b in range(a + 1, n + 1)]

tests = [
    ("пустой файл", ""),
    ("n=0", "0"),
    ("n<0", "-3"),
    ("n не число", "abc"),
    ("n дробное", "3.5\n1 2"),
    ("n=1 без рёбер", "1"),
    ("n=2, ребро 1-2", g(2, [(1, 2)])),
    ("n=3, ребро 1-2", g(3, [(1, 2)])),
    ("n=4, рёбра 1-2, 3-4", g(4, [(1, 2), (3, 4)])),
    ("треугольник (уже эйлеров)", g(3, [(1, 2), (2, 3), (3, 1)])),
    ("K4 (достроить нельзя)", g(4, K(4))),
    ("K5 (уже эйлеров)", g(5, K(5))),
    ("звезда n=5", g(5, [(1, 2), (1, 3), (1, 4), (1, 5)])),
    ("путь 1-2-3-4", g(4, [(1, 2), (2, 3), (3, 4)])),
    ("кратное ребро 1-2 дважды", g(3, [(1, 2), (1, 2), (2, 3), (3, 1)])),
    ("петля 1-1 + треугольник", g(3, [(1, 1), (1, 2), (2, 3), (3, 1)])),
    ("только петля 1-1", g(2, [(1, 1)])),
    ("v2 > n (3, ребро 1-5)", "3\n1 5\n"),
    ("v1 > n (3, ребро 5-1)", "3\n5 1\n1 2\n"),
    ("отрицательная вершина", "3\n-1 2\n"),
    ("вершина 0", "3\n0 1\n1 2\n"),
    ("нечётное число токенов", "3\n1 2\n2\n"),
    ("мусор посреди рёбер", "3\n1 2\nx 3\n2 3\n"),
    ("CRLF переводы строк", "3\r\n1 2\r\n2 3\r\n"),
    ("огромное n=1e9", "1000000000"),
    ("n > INT_MAX", "3000000000"),
    ("n=100000 без рёбер", "100000"),
    ("n=100000, одно ребро", "100000\n1 2\n"),
    ("путь на 200000 вершин (глубокая рекурсия)", g(200000, [(i, i + 1) for i in range(1, 200000)])),
    ("K501 (плотный, ~125k рёбер)", g(501, K(501))),
]

random.seed(1)
for i in range(400):
    n = random.randint(2, 6)
    allE = K(n)
    edges = [e for e in allE if random.random() < random.random()]
    if not edges:
        continue
    tests.append(("случайный #%d" % i, g(n, edges)))

bad = []
for name, inp in tests:
    code, out, err, dt = run(inp)
    st, msg = judge(inp, code, out, err)
    rnd = name.startswith("случайный")
    if not rnd or st in ("CRASH", "LOGIC"):
        print("[%-5s] %-42s %5.2fs  %s" % (st, name, dt, msg))
    if st in ("CRASH", "LOGIC"):
        bad.append((name, inp, st, msg))

nr = sum(1 for n, _ in tests if n.startswith("случайный"))
nrbad = sum(1 for b in bad if b[0].startswith("случайный"))
print("\nСлучайных тестов: %d, упавших/ошибочных: %d" % (nr, nrbad))
with open(__import__("os").path.join(__import__("os").path.dirname(__file__), "failed_random.txt"), "w") as f:
    for name, inp, st, msg in bad:
        if name.startswith("случайный"):
            f.write("### %s [%s] %s\n%s\n" % (name, st, msg, inp))
