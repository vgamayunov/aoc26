def compare_nth_chars(code, n, offset):
    i = offset
    c = '?'
    while i < len(code):
        if code[i] != '?':
            if c == '?':
                c = code[i]
            elif code[i] != c:
                return False
        i += n
    return True

def get_ins_len(code):
    for ins_len in range(1, len(code)):
        for offset in range(ins_len):
            if not compare_nth_chars(code, ins_len, offset):
                break
        else:
            return ins_len
    return len(code)

total = 0
bigcode = ""
with open("input") as f:
    for code in [x.strip() for x in f.readlines()]:
        bigcode += code
        ins_len = get_ins_len(code)
        #print(code, ins_len)
        total += ins_len

print("Part 1: ", total)
print("Part 2: ", get_ins_len(bigcode))
