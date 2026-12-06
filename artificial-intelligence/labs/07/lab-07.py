from heapq import heappop, heappush


def gbfs(graph: dict, heuristic: dict, start: str, goal: str) -> list | None:
    queue = [(heuristic[start], [start])]
    visited = set()

    while queue:
        hue, path = heappop(queue)
        node = path[-1]

        if node == goal:
            return path

        if node not in visited:
            visited.add(node)

            for neighbor in graph.get(node, {}).items():
                if neighbor not in visited:
                    heappush(queue, (heuristic[neighbor], path + [neighbor]))

    return None


def astar(
    graph: dict, heuristic: dict, start: str, goal: str
) -> tuple[list, int] | None:
    queue = [(heuristic[start], 0, [start])]
    visited = set()

    while queue:
        fn, cost, path = heappop(queue)
        node = path[-1]

        if node == goal:
            return path, cost

        if node not in visited:
            visited.add(node)

            for neighbor, weight in graph.get(node, {}).items():
                if neighbor not in visited:
                    new_cost = cost + weight
                    new_fn = new_cost + heuristic[neighbor]
                    heappush(queue, (new_fn, new_cost, path + [neighbor]))

    return None


graph = {
    "S": {"A": 1, "B": 5},
    "A": {"C": 9, "D": 5},
    "B": {"E": 2, "F": 1},
    "C": {"G": 1},
    "D": {"G": 7},
    "E": {"G": 20},
    "F": {"G": 10},
    "G": {},
}

heuristics = {"S": 3, "A": 2, "B": 1, "C": 5, "D": 1, "E": 10, "F": 1, "G": 0}
