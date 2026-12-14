#include "Graph.h"

#include <stdexcept>
#include <utility>

#include "Array.h"
#include "MergeSort.h"
#include "Stack.h"

DisjointSetSystem::DisjointSetSystem(int n) : parent(n), rank(n) {
  for (int i = 0; i < n; ++i) {
    parent[i] = i;
    rank[i] = 0;
  }
}

int DisjointSetSystem::find(int v) {
  if (parent[v] == v) {
    return v;
  }
  return parent[v] = find(parent[v]);
}

bool DisjointSetSystem::unite(int a, int b) {
  int rootA = find(a);
  int rootB = find(b);

  if (rootA == rootB) {
    return false;
  }

  if (rank[rootA] < rank[rootB]) {
    std::swap(rootA, rootB);
  }
  parent[rootB] = rootA;

  if (rank[rootA] == rank[rootB]) {
    ++rank[rootA];
  }
  return true;
}

Graph::Graph(const DynamicArray<std::string>& names, const DynamicArray<DynamicArray<int>>& matrix)
    : vertexNames(names), adjacencyMatrix(matrix) {
  buildRepresentations();
}

void Graph::buildRepresentations() {
  int n = static_cast<int>(vertexNames.getSize());
  adjacencyList = DynamicArray<DynamicArray<AdjNode>>(n);
  edges.clear();

  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) {
      int weight = adjacencyMatrix[i][j];
      if (weight > 0) {
        edges.push_back(Edge{i, j, weight});
        adjacencyList[i].push_back(AdjNode{j, weight});
        adjacencyList[j].push_back(AdjNode{i, weight});
      }
    }
  }

  int m = static_cast<int>(edges.getSize());
  incidenceMatrix = DynamicArray<DynamicArray<int>>(n);
  for (int i = 0; i < n; ++i) {
    incidenceMatrix[i] = DynamicArray<int>(m);
    for (int e = 0; e < m; ++e) {
      incidenceMatrix[i][e] = 0;
    }
  }

  for (int e = 0; e < m; ++e) {
    int u = edges[e].u;
    int v = edges[e].v;
    incidenceMatrix[u][e] = 1;
    incidenceMatrix[v][e] = 1;
  }
}

void Graph::sortEdges() {
  if (edges.getSize() > 1) {
    mergeSort(edges, 0, static_cast<int>(edges.getSize()) - 1);
  }
}

DynamicArray<int> Graph::bfs(int start) const {
  DynamicArray<int> order;
  int n = static_cast<int>(vertexNames.getSize());
  if (start < 0 || start >= n) return order;

  DynamicArray<bool> visited(n);
  for (int i = 0; i < n; ++i) visited[i] = false;

  DynamicArray<int> queue;
  int cursor = 0;

  visited[start] = true;
  queue.push_back(start);

  while (cursor < static_cast<int>(queue.getSize())) {
    int current = queue[cursor++];
    order.push_back(current);

    for (size_t i = 0; i < adjacencyList[current].getSize(); ++i) {
      int neighbor = adjacencyList[current][i].to;
      if (!visited[neighbor]) {
        visited[neighbor] = true;
        queue.push_back(neighbor);
      }
    }
  }

  return order;
}

DynamicArray<int> Graph::dfs(int start) const {
  DynamicArray<int> order;
  int n = static_cast<int>(vertexNames.getSize());
  if (start < 0 || start >= n) return order;

  DynamicArray<bool> visited(n);
  for (int i = 0; i < n; ++i) visited[i] = false;

  Stack<int> stack;
  stack.push(start);

  while (!stack.isEmpty()) {
    int current = stack.top();
    stack.pop();

    if (visited[current]) continue;
    visited[current] = true;
    order.push_back(current);

    for (int i = static_cast<int>(adjacencyList[current].getSize()) - 1; i >= 0; --i) {
      int neighbor = adjacencyList[current][i].to;
      if (!visited[neighbor]) {
        stack.push(neighbor);
      }
    }
  }

  return order;
}

bool Graph::isConnected() const {
  int n = static_cast<int>(vertexNames.getSize());
  if (n == 0) return false;
  return static_cast<int>(bfs(0).getSize()) == n && static_cast<int>(dfs(0).getSize()) == n;
}

MSTResult Graph::kruskalMST() {
  int n = static_cast<int>(vertexNames.getSize());
  if (!isConnected()) {
    throw std::runtime_error("Graph is not connected");
  }

  sortEdges();

  DisjointSetSystem dsu(n);
  MSTResult result;
  result.totalWeight = 0;

  for (size_t i = 0; i < edges.getSize(); ++i) {
    if (static_cast<int>(result.edges.getSize()) == n - 1) {
      break;
    }

    int u = edges[i].u;
    int v = edges[i].v;
    int weight = edges[i].weight;

    if (dsu.unite(u, v)) {
      std::string first = vertexNames[u];
      std::string second = vertexNames[v];
      if (first > second) {
        std::swap(first, second);
      }
      result.edges.push_back(first + " " + second);
      result.totalWeight += weight;
    }
  }

  for (size_t i = 1; i < result.edges.getSize(); ++i) {
    std::string key = result.edges[i];
    size_t j = i;
    while (j > 0 && result.edges[j - 1] > key) {
      result.edges[j] = result.edges[j - 1];
      --j;
    }
    result.edges[j] = key;
  }

  return result;
}

DynamicArray<int> Graph::dfsInOrder(int start) const {
  DynamicArray<int> order;
  int n = static_cast<int>(vertexNames.getSize());
  if (start < 0 || start >= n) return order;

  DynamicArray<bool> visited(n);
  DynamicArray<bool> added(n);
  DynamicArray<int> nextChild(n);
  for (int i = 0; i < n; ++i) {
    visited[i] = false;
    added[i] = false;
    nextChild[i] = 0;
  }

  Stack<int> stack;
  visited[start] = true;
  stack.push(start);

  while (!stack.isEmpty()) {
    int u = stack.top();
    if (nextChild[u] > 0 && !added[u]) {
      order.push_back(u);
      added[u] = true;
    }

    int nextV = -1;
    while (nextChild[u] < static_cast<int>(adjacencyList[u].getSize())) {
      int candidate = adjacencyList[u][nextChild[u]++].to;
      if (!visited[candidate]) {
        nextV = candidate;
        break;
      }
    }

    if (nextV != -1) {
      visited[nextV] = true;
      stack.push(nextV);
    } else {
      if (!added[u]) {
        order.push_back(u);
        added[u] = true;
      }
      stack.pop();
    }
  }

  return order;
}

DynamicArray<int> Graph::dfsPostOrder(int start) const {
  DynamicArray<int> order;
  int n = static_cast<int>(vertexNames.getSize());
  if (start < 0 || start >= n) return order;

  DynamicArray<bool> visited(n);
  DynamicArray<int> nextChild(n);
  for (int i = 0; i < n; ++i) {
    visited[i] = false;
    nextChild[i] = 0;
  }

  Stack<int> stack;
  visited[start] = true;
  stack.push(start);

  while (!stack.isEmpty()) {
    int u = stack.top();

    int nextV = -1;
    while (nextChild[u] < static_cast<int>(adjacencyList[u].getSize())) {
      int candidate = adjacencyList[u][nextChild[u]++].to;
      if (!visited[candidate]) {
        nextV = candidate;
        break;
      }
    }

    if (nextV != -1) {
      visited[nextV] = true;
      stack.push(nextV);
    } else {
      stack.pop();
      order.push_back(u);
    }
  }

  return order;
}