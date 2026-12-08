seed=start=length=0

with open("input") as f:
    for line in f.readlines():
        info = line.strip().split(" ")
        if info[0] == "Seed:":
            seed = info[1]
        elif info[0:2] == ["Password", "start:"]:
            start = int(info[2])
        elif info[0:2] == ["Password", "length:"]:
            length = int(info[2])

print(seed, start, length)
password = seed
N=1
while len(password) < start+length*10:
    substr = password[N-1:N+N-1]
    password += substr[::-1]
    N += 1
    #print(password)

part1 = password[start-1:start+length-1]
print(f"Part 1: {part1} (iteration {N})")


startpos_dest = []

def src_index(x):
    for dest in range(0, len(startpos_dest)):
        #print("dest, startpos[dest]: ", dest, startpos_dest[dest])
        if dest >= len(startpos_dest)-1 or startpos_dest[dest+1] > x:
            dest_len = dest+1
            src = dest
            offset = x - startpos_dest[dest]
            new_offset = dest_len - offset - 1
            print("src, new_offset, offset: ", src, new_offset, offset)
            return src + new_offset
    return -1

part2_offset = 100000000000000
#part2_offset = 0
start_part2 = start + part2_offset
part2 = ""
seedlen = len(seed)

l = seedlen
n = 1

while l < start_part2+length:
    startpos_dest.append(l)
    l += n
    n += 1

print(f"Start: {start_part2} End: {start_part2+length}")

part2 = ""
for i in range(start_part2, start_part2+length):
    src = src_index(i-1)
    while src >= seedlen:
        src = src_index(src)
    print("i, src = ", i-1, src)
    part2 += seed[src]

print(f"Part1: {part1}")
print(f"Part2: {part2}")

print(f"Number of iterations to reach {start_part2 + length} is {n}")
print(startpos_dest[:100])
