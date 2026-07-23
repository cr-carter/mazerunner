#!/usr/bin/env python3

import argparse
import random


def generate_maze(width, height):
    if width < 5 or height < 5:
        raise ValueError("Maze must be at least 5x5.")

    # Start with solid walls.
    maze = [['#' for _ in range(width)] for _ in range(height)]

    # Carve out random interior.
    for r in range(1, height - 1):
        for c in range(1, width - 1):
            maze[r][c] = ' ' if random.random() < 0.70 else '#'

    # Ensure the border remains walls.
    for c in range(width):
        maze[0][c] = '#'
        maze[-1][c] = '#'

    for r in range(height):
        maze[r][0] = '#'
        maze[r][-1] = '#'

    # Collect all open cells.
    opens = [
        (r, c)
        for r in range(1, height - 1)
        for c in range(1, width - 1)
        if maze[r][c] == ' '
    ]

    if len(opens) < 2:
        raise RuntimeError("Not enough open cells.")

    start = random.choice(opens)
    opens.remove(start)
    end = random.choice(opens)

    maze[start[0]][start[1]] = '>'
    maze[end[0]][end[1]] = '@'

    return maze


def write_maze(maze, filename, trim_lines=True, final_newline=False):
    lines = []

    for row in maze:
        line = ''.join(row)

        # Remove random trailing spaces so lines may have different lengths.
        if trim_lines:
            while line.endswith(' ') and random.random() < 0.6:
                line = line[:-1]

        lines.append(line)

    with open(filename, "w", newline="") as f:
        for i, line in enumerate(lines):
            f.write(line)

            if i != len(lines) - 1:
                f.write("\n")
            elif final_newline:
                f.write("\n")


def main():
    parser = argparse.ArgumentParser()

    parser.add_argument("output")
    parser.add_argument("--width", type=int, default=30)
    parser.add_argument("--height", type=int, default=20)
    parser.add_argument("--seed", type=int)

    args = parser.parse_args()

    if args.seed is not None:
        random.seed(args.seed)

    maze = generate_maze(args.width, args.height)
    write_maze(maze, args.output)

    print(f"Wrote maze to {args.output}")


if __name__ == "__main__":
    main()