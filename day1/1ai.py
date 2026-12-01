counts = {}
with open("input") as f:
    for n in map(int, f):
        counts[n] = counts.get(n, 0) + 1

a, b, c = sorted(counts, key=lambda x: counts[x], reverse=True)[:3]
print(a * b * c)