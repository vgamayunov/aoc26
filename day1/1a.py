counts = {}
with open("input") as f:
    for line in f.readlines():
        line = int(line.strip())
        if line in counts:
            counts[line] += 1
        else:
            counts[line] = 1

a, b, c = sorted(counts, key=lambda x: counts[x], reverse=True)[:3]
print(a * b * c)
