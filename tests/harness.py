#!/usr/bin/env python3
"""Тестовый стенд для EulerGraf: запуск, проверка вывода, перебор для малых графов.

Программа читает ../data/data.txt и пишет ../data/out.txt относительно своей папки,
поэтому бинарник копируется в песочницу tests/sandbox/bin, а вход/выход лежат в
tests/sandbox/data — настоящие data/data.txt и data/out.txt проекта не трогаются.

Запуск (сначала собрать проект в CLion / cmake --build cmake-build-debug):
    python3 tests/tests.py         # ручные пограничные + 400 случайных тестов
    python3 tests/parity_check.py  # проверка fixParity перебором на простых графах
"""
import itertools, os, random, shutil, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
BUILT = os.path.join(HERE, "..", "cmake-build-debug", "EulerGraf")
ROOT = os.path.join(HERE, "sandbox")
BIN = os.path.join(ROOT, "bin", "EulerGraf")
os.makedirs(os.path.join(ROOT, "bin"), exist_ok=True)
os.makedirs(os.path.join(ROOT, "data"), exist_ok=True)
if not os.path.exists(BUILT):
    sys.exit("нет %s — сначала соберите проект" % os.path.normpath(BUILT))
shutil.copy2(BUILT, BIN)  # всегда тестируем свежую сборку
DATA = os.path.join(ROOT, "data", "data.txt")
OUT = os.path.join(ROOT, "data", "out.txt")


def run(inp, timeout=60):
    with open(DATA, "w") as f:
        f.write(inp)
    if os.path.exists(OUT):
        os.remove(OUT)
    t0 = time.time()
    try:
        p = subprocess.run([BIN], cwd=os.path.dirname(BIN), capture_output=True,
                           text=True, timeout=timeout)
        code, err = p.returncode, p.stderr
    except subprocess.TimeoutExpired:
        code, err = "TIMEOUT", ""
    dt = time.time() - t0
    out = open(OUT).read() if os.path.exists(OUT) else None
    return code, out, err, dt


def parse_input(inp):
    """Корректные рёбра (1..n, без петель) по смыслу задачи, без дублей."""
    tok = inp.split()
    n = int(tok[0])
    edges = set()
    for a, b in zip(tok[1::2], tok[2::2]):
        a, b = int(a), int(b)
        if 1 <= a <= n and 1 <= b <= n and a != b:
            edges.add(frozenset((a, b)))
    return n, edges


def connected_edges(n, edges, all_vertices):
    adj = {v: set() for v in range(1, n + 1)}
    for e in edges:
        a, b = tuple(e)
        adj[a].add(b); adj[b].add(a)
    need = set(range(1, n + 1)) if all_vertices else {v for v in adj if adj[v]}
    if not need:
        return False
    start = next(iter(need)); seen = {start}; st = [start]
    while st:
        v = st.pop()
        for u in adj[v]:
            if u not in seen:
                seen.add(u); st.append(u)
    return need <= seen


def eulerian(n, edges, all_vertices):
    if not edges:
        return False
    deg = [0] * (n + 1)
    for e in edges:
        for v in e:
            deg[v] += 1
    return all(d % 2 == 0 for d in deg) and connected_edges(n, edges, all_vertices)


def can_complete(n, edges, all_vertices):
    """Есть ли простой надграф, который эйлеров (перебор, только n<=6)."""
    if not edges:
        return False  # пустой граф по договорённости -> не эйлеров
    non = [frozenset(p) for p in itertools.combinations(range(1, n + 1), 2)
           if frozenset(p) not in edges]
    for k in range(len(non) + 1):
        for add in itertools.combinations(non, k):
            if eulerian(n, edges | set(add), all_vertices):
                return True
    return False


def check_cycle(n, edges, out):
    tok = out.split()
    try:
        cyc = [int(x) for x in tok]
    except ValueError:
        return "вывод не числа: %r" % out[:80]
    if cyc in ([-1], [-2]):
        return "алгоритм вернул %d (внутренняя ошибка)" % cyc[0]
    if len(cyc) < 2 or cyc[0] != cyc[-1]:
        return "цикл не замкнут: %s" % cyc[:20]
    used = []
    for a, b in zip(cyc, cyc[1:]):
        if not (1 <= a <= n and 1 <= b <= n):
            return "вершина вне 1..n: %d-%d" % (a, b)
        if a == b:
            return "петля %d-%d в цикле" % (a, b)
        used.append(frozenset((a, b)))
    if len(set(used)) != len(used):
        return "ребро пройдено дважды (кратное ребро)"
    missing = edges - set(used)
    if missing:
        return "в цикле нет исходных рёбер: %s" % [tuple(sorted(e)) for e in missing][:5]
    return None


def judge(inp, code, out, err):
    """Возвращает (статус, комментарий). статус: OK / CRASH / LOGIC / NOTE"""
    if code == "TIMEOUT":
        return "CRASH", "таймаут"
    if "AddressSanitizer" in err or "runtime error" in err or (isinstance(code, int) and code < 0) or code not in (0, 1):
        first = next((l for l in err.splitlines() if "ERROR" in l or "runtime error" in l), err.strip()[:200])
        return "CRASH", "код %s: %s" % (code, first.strip())
    if code == 1:
        return "NOTE", "исключение: %s" % err.strip()
    try:
        n, edges = parse_input(inp)
    except Exception:
        return "NOTE", "вход некорректен, вывод: %r" % (out or "")[:60]
    out = out or ""
    if "can't be Eulerian" in out:
        if n <= 6 and edges:
            strong = can_complete(n, edges, True)
            weak = can_complete(n, edges, False)
            if strong:
                return "LOGIC", "сказал «нельзя», а достроить можно (с учётом всех вершин)"
            if weak:
                return "LOGIC", "сказал «нельзя», а достроить можно, если не тянуть изолированные вершины"
        return "OK", "нельзя достроить"
    bad = check_cycle(n, edges, out)
    if bad:
        return "LOGIC", bad
    return "OK", "цикл корректен: %s" % " ".join(out.split()[:12]) + (" ..." if len(out.split()) > 12 else "")
