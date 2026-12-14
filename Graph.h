#pragma once
#include <string>

#include "Array.h"

struct Edge {
  int u;
  int v;
  int weight;
};

struct AdjNode {
  int to;
  int weight;
};

struct MSTResult {
  DynamicArray<std::string> edges;
  int totalWeight;
};

class DisjointSetSystem {
 private:
  DynamicArray<int> parent;
  DynamicArray<int> rank;

 public:
  explicit DisjointSetSystem(int n);
  int find(int v);
  bool unite(int a, int b);
};

class Graph {
 private:
  DynamicArray<std::string> vertexNames;
  DynamicArray<DynamicArray<int>> adjacencyMatrix;
  DynamicArray<DynamicArray<AdjNode>> adjacencyList;
  DynamicArray<DynamicArray<int>> incidenceMatrix;
  DynamicArray<Edge> edges;

  void buildRepresentations();
  void sortEdges();

 public:
  Graph(const DynamicArray<std::string>& names, const DynamicArray<DynamicArray<int>>& matrix);

  DynamicArray<int> bfs(int start) const;
  DynamicArray<int> dfsInOrder(int start) const;
  DynamicArray<int> dfsPostOrder(int start) const;

  DynamicArray<int> dfs(int start) const;
  bool isConnected() const;

  MSTResult kruskalMST();
};