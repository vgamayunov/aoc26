import numpy as np
with open("input") as f:
    data = [int(line.strip()) for line in f.readlines()]
counts = [0] * (max(data) + 1)

for id in data:
    counts[id] += 1

sorted_indices = np.argsort(counts, descending=True)
print(sorted_indices[:3], [counts[x] for x in sorted_indices[:3]])
print(sorted_indices[0] * sorted_indices[1] * sorted_indices[2])