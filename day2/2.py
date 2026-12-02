program = open("input").read().strip()
sequence = "roygbv"
seq = { 'r': 0, 'o': 1, 'y': 2, 'g': 3, 'b': 4, 'v': 5 }
print(program, seq)

newprogram = ""
for c in "rvbgyo":
    newprogram = newprogram + c * program.count(c)

pos = 0
prev = 0

for c in newprogram:
    next = seq[c]
    if next > prev:
        pos += next-prev
    else:
        pos += next+6-prev
    prev = next
   
print(pos)
