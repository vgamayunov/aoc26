grid = []
with open("input") as f:
    for line in f.readlines():
        grid.append(line.strip())
print(grid)

num_squares = 0
for row in range(len(grid) - 1):
    for col in range(len(grid[0]) - 1):
        for size in range(1, min(len(grid)-row, len(grid[0])-col)):
            for rot in range(size):
                # print(row, col, size, rot)
                if grid[row][col+rot] == '#' and grid[row+size-rot][col] == '#' and grid[row+rot][col+size] == '#' and grid[row+size][col+size-rot] == '#':
                    num_squares += 1

print(num_squares)
