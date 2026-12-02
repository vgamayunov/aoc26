program = open("input").read().strip()
pos = 0
idx = 0
last_letter = 0
for c in "rvbgyo":
    count = program.count(c)
    pos += count * 6
    if count > 0:
        last_letter = idx
    idx += 1
pos -= last_letter
print(pos)
