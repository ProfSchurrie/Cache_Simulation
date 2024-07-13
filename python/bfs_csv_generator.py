import random
import collections

cache_requests = []

# Cache field inclusive 0 - node_amount²-1
def create_matrix(node_amount, connection_probability):
	matrix = [[0] * node_amount] * node_amount
	for first_node in range(node_amount):
		for second_node in range(node_amount):
			if first_node != second_node and random.random() < connection_probability:
				matrix[first_node][second_node] = 1
			cache_requests.append(["W", first_node * node_amount + second_node, matrix[first_node][second_node]])
	return matrix

def bfs(graph, start):
	visited = [False] * len(graph)
	queue = collections.deque([start])
	visited[start] = True
	connected_nodes = []

	while queue:
		node = queue.popleft()
		connected_nodes.append(node)
		for next in graph[node]:
			if not visited[next]:
				visited[next] = True
				queue.append(next)
	return connected_nodes

# format of access_array elements [timestamp, 'W'/'R', address, value if write]
def write_access_csv(access_array):
    sorted_accesses = sorted(access_array, key=lambda access: access[0])
    with open("test.csv", 'w', newline='') as output_file:
        writer = csv.writer(output_file)
        for access in sorted_accesses:
            writer.writerow([access[1], access[2], access[3]])

matrix = create_matrix(10, 0.1)
for row in matrix:
	print(row)
# print(len(bfs(graph_test, 0)))
print(cache_requests)
