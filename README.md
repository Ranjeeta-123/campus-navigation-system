# Campus Navigation System

This project represents college departments as graph vertices and pathways as edges. It uses breadth-first search (BFS) to find a route between two departments.

## Departments

The program includes these departments:

| Number | Department |
|---|---|
| 0 | CSE |
| 1 | ECE |
| 2 | Library |
| 3 | Mechanical |
| 4 | Administration |

## Compile

```bash
gcc campus_navigation.c -o campus_navigation
```

## Run

```bash
./campus_navigation
```

Enter the source and destination department numbers when prompted.

## Example

Selecting source `0` (CSE) and destination `4` (Administration) produces:

```text
CSE -> Library -> Administration
```

## Files

- `campus_navigation.c` - C implementation using an adjacency matrix and BFS
- `main.py` - Equivalent Python implementation
