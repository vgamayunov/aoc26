import numpy as np
with open("input") as f:
    data = [int(line.strip()) for line in f.readlines()]
counts = [0] * (max(data) + 1)

for id in data:
    counts[id] += 1

sorted_indices = np.argsort(counts, descending=False)
item = 0
while counts[sorted_indices[item]] == 0:
    item += 1
print(sorted_indices[item:item+3], [counts[x] for x in sorted_indices[item:item+3]])
print(sorted_indices[item] * sorted_indices[item+1] * sorted_indices[item+2])
