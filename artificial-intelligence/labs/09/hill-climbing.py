
graph = {
    'A': ['B', 'C'],
    'B': ['A', 'C', 'D'],
    'C': ['A', 'B', 'E'],
    'D': ['B', 'E', 'F'],
    'E': ['C', 'D', 'F'],
    'F': ['D', 'E'],
}

heuristic = {
    'A': 25,
    'B': 8,
    'C': 20,
    'D': 6,
    'E': 12,
    'F': 0,
}

def HCS_simple(start, goal):
    print("\n*** Simple Hill Climbing ***")
    current = start
    print('Traversing:')
    while True:
        print(current)
        if current == goal:  
            print('Goal Node Found!')
            return

        
        minHeurNode = current
        for neighbor in graph[current]:
            if heuristic[minHeurNode] > heuristic[neighbor]:
                minHeurNode = neighbor
                break;

        if minHeurNode == current:
            print('Local Maxima at Node', current, 'is Found!')
            break

        current = minHeurNode


StartNode = 'A'
GoalNode = 'F'
HCS_simple(StartNode, GoalNode)

