# %%
def hill_climbing(graph: dict, heuristic: dict, start: str, goal: str) -> list | None:
    queue = [[start]]
    visited = set()

    while queue:
        path = queue.pop(0)
        node = path[-1]

        if node == goal:
            return path

        visited.add(node)
        found = False

        for neighbor in sorted(graph.get(node, [])):
            if neighbor not in visited and heuristic[neighbor] < heuristic[node]:
                queue.append(path + [neighbor])
                found = True
                break
        if not found:
            return None
    return None


# ====================================================================================================

# Exercise 7.1
graph1 = {
    "S": ["A", "B"],
    "A": ["S", "C"],
    "B": ["S", "C"],
    "C": ["A", "B", "D"],
    "D": ["C", "E"],
    "E": ["D", "G"],
    "G": ["E"],
}

heuristic1 = {"S": 10, "A": 8, "B": 9, "C": 6, "D": 4, "E": 3, "G": 0}

# Exercise 7.3
graph3 = {
    "S": ["A", "B"],
    "A": ["S", "C"],
    "B": ["S", "D"],
    "C": ["A"],
    "D": ["B", "E"],
    "E": ["D", "G"],
    "G": ["E"],
}

heuristic3 = {"S": 9, "A": 4, "B": 7, "C": 6, "D": 5, "E": 2, "G": 0}

# Exercise 7.4
graph4 = {
    "A": ["B", "C", "I"],
    "B": ["A", "D"],
    "C": ["A", "E"],
    "D": ["B", "F"],
    "E": ["C", "F", "H"],
    "F": ["D", "E", "G"],
    "G": ["F"],
    "H": ["E", "I"],
    "I": ["A", "H"],
}

heuristic4 = {"A": 9, "B": 7, "C": 8, "D": 5, "E": 6, "F": 3, "G": 0, "H": 4, "I": 6}


# Run Exercise 7.1
print("Exercise 7.1:", hill_climbing(graph1, heuristic1, "S", "G"))

# Run Exercise 7.3
print("Exercise 7.3:", hill_climbing(graph3, heuristic3, "S", "G"))

# Run Exercise 7.4
for start in ["A", "C", "H", "I"]:
    print(start, ":", hill_climbing(graph4, heuristic4, start, "G"))
