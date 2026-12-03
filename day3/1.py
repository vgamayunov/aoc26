grid = []
with open("input") as f:
    for line in f.readlines():
        grid.append(line.strip())
print(grid)

num_squares = 0
for row in range(len(grid) - 1):
    for col in range(len(grid[0]) - 1):
        for size in range(1, min(len(grid)-row, len(grid[0])-col)):
            if grid[row][col] == '#' and grid[row+size][col] == '#' and grid[row][col+size] == '#' and grid[row+size][col+size] == '#':
                num_squares += 1

print(num_squares)
