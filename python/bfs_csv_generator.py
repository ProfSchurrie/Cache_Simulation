import random
import collections

cache_requests = []

def create_matrix(node_amount, connection_probability):
	matrix = [] * node_amount
	for row in matrix:
		matrix[row] = [0] * node_amount
	for first_node in range(node_amount):
		# print(first_node)
		for second_node in range(node_amount):
			# print(random.random())
			if first_node != second_node and random.random() < connection_probability:
				matrix[first_node][second_node] = 1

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


matrix = create_matrix(10, 0.1)
for row in matrix:
	print(row)
# print(len(bfs(graph_test, 0)))
