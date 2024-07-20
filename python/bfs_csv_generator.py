import random
import collections
import csv

cache_requests = []

# Cache field inclusive 0 - node_amount²-1
def create_matrix(node_amount, connection_probability):
	matrix = [[true_false_to_1_0(random.random() < connection_probability) for _ in range(node_amount)] for _ in range(node_amount)]
	for i in range(node_amount):
		for j in range(node_amount):
			# if first_node != second_node and random.random() < connection_probability:
			# 	matrix[first_node][second_node] = 1
			cache_requests.append(["W", i * node_amount + j, matrix[i][j]])
	return matrix

def true_false_to_1_0(bool_val):
	return 1 if bool_val else 0

def bfs(graph, start, node_amount):
	# init visited -> size node_amount
	for i in range(0, node_amount):
		cache_requests.append(["W", node_amount * node_amount + i, 0])
	visited = [False] * len(graph)
	queue = collections.deque([start])
	cache_requests.append(["W", node_amount * node_amount + node_amount, start])
	visited[start] = True
	cache_requests.append(["W", node_amount * node_amount, 1])
	connected_nodes = []

	queue_pointer = 0
	connected_pointer = 0
	while queue:
		cache_requests.append(["R", node_amount * node_amount + node_amount + queue_pointer])

		node = queue.popleft()
		queue_pointer += 1

		connected_nodes.append(node)
		cache_requests.append(["W", node_amount * node_amount + connected_pointer, node])
		connected_pointer += 1

		for next in graph[node]:
			cache_requests.append(["R", node * node_amount + next])

			if not visited[next]:
				cache_requests.append(["R", node_amount * node_amount + next])

				visited[next] = True
				cache_requests.append(["W", node_amount * node_amount + next, 1])

				queue.append(next)
				cache_requests.append(["W", node_amount * node_amount + node_amount + queue_pointer, next])
				queue_pointer += 1

	return connected_nodes

# format of access_array elements [timestamp, 'W'/'R', address, value if write]
def write_access_csv(access_array):
    # sorted_accesses = sorted(access_array, key=lambda access: access[0])
    with open("test.csv", 'w', newline='') as output_file:
        writer = csv.writer(output_file)
        for access in access_array:
        	if len(access) == 2:
        		writer.writerow([access[0], access[1]])
        	else:
        		writer.writerow([access[0], access[1], access[2]])

node_amount = 6
matrix = create_matrix(node_amount, 0.4)
for row in matrix:
	print(row)
bfs(matrix, 0, node_amount)
write_access_csv(cache_requests)