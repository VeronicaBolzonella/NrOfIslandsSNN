import numpy as np
from brian2_loihi import *
from brian2 import *
prefs.codegen.target = 'numpy'
import numpy as np
import time as time
import heapq
import tracemalloc


class Dijkstra():
    def __init__(self, N):
        self.N = N
        self.graph = None

    def define_graph(self, verbose=True):
        # build a NxN lattice graph with 4-neighbour connectivity
        N = self.N
        num_nodes = N * N

        def lattice_neighbors(i, N):
            """Return 4-neighbour lattice edges for node i in an NxN grid."""
            edges = []
            r, c = divmod(i, N)

            # up
            if r > 0:
                edges.append(i - N)
            # down
            if r < N - 1:
                edges.append(i + N)
            # left
            if c > 0:
                edges.append(i - 1)
            # right
            if c < N - 1:
                edges.append(i + 1)

            return edges

        # construct adjacency list as required by the Dijkstra cell
        graph = {i: [] for i in range(num_nodes)}

        for i in range(num_nodes):
            for j in lattice_neighbors(i, N):
                graph[i].append((j, 1))   # all weights = 1 (as in your SNN synapses)
        self.graph = graph
        return graph

    def run(self, start):
        """
        graph: dict {node: list[(neighbor, weight)]}
        start: start node
        """
        dist = {node: float('inf') for node in self.graph}
        dist[start] = 0
        pq = [(0, start)]

        while pq:
            current_dist, u = heapq.heappop(pq)
            if current_dist > dist[u]:
                continue
            for v, w in self.graph[u]:
                new_dist = current_dist + w
                if new_dist < dist[v]:
                    dist[v] = new_dist
                    heapq.heappush(pq, (new_dist, v))
        return dist

    def get_complexities(self):
        start_node = 0

        tracemalloc.start()
        start_time = time.perf_counter()

        distances = self.run(start_node)

        end_time = time.perf_counter()
        current, peak = tracemalloc.get_traced_memory()
        tracemalloc.stop()

        runtime = end_time - start_time
        memory_bytes = peak

        return runtime, memory_bytes
