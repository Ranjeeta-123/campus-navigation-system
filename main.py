from collections import deque


CAMPUS = {
    "Library": ["Science", "Administration"],
    "Science": ["Library", "Engineering"],
    "Engineering": ["Science", "Administration"],
    "Administration": ["Library", "Engineering", "Arts"],
    "Arts": ["Administration"],
}


def find_route(graph: dict[str, list[str]], start: str, destination: str) -> list[str] | None:
    """Return the shortest route in number of pathways, or None if unreachable."""
    queue = deque([(start, [start])])
    visited = {start}

    while queue:
        department, route = queue.popleft()
        if department == destination:
            return route

        for neighbor in graph.get(department, []):
            if neighbor not in visited:
                visited.add(neighbor)
                queue.append((neighbor, route + [neighbor]))

    return None


if __name__ == "__main__":
    route = find_route(CAMPUS, "Library", "Arts")
    print(" -> ".join(route) if route else "No route found")
