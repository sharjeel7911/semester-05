import heapq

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


def gbfs(start, goal):
    cost = 0
    path = []
    visited = set()
    queue = [(heuristics[start], cost, start, path)]

    while queue:
        h, cost, current, path = heapq.heappop(queue)
        if current == goal:
            path.append(current)
            return cost, path
        if current not in visited:
            visited.add(current)
            path = path + [current]
            for x, y in graph.get(current, {}).items():
                heapq.heappush(queue, (heuristics[x], y + cost, x, path))
    return float("inf"), None


print(gbfs("S", "G"))


def a_star(start, goal):
    cost = 0
    path = []
    visited = set()
    queue = [(heuristics[start], cost, start, path)]

    while queue:
        h, cost, current, path = heapq.heappop(queue)
        if current == goal:
            path.append(current)
            return cost, path
        if current not in visited:
            visited.add(current)
            path = path + [current]
            for x, y in graph.get(current, {}).items():
                new_est_cost = y + cost + heuristics[x]
                heapq.heappush(queue, (new_est_cost, y + cost, x, path))
    return float("inf"), None


print(a_star("S", "G"))
