#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Array.h"
#include "Graph.h"

int main() {
  std::string line;
  while (std::getline(std::cin, line) && line.find_first_not_of(" \t\r\n") == std::string::npos) {
  }

  if (line.empty()) {
    std::cerr << "Error: empty input\n";
    return 1;
  }

  DynamicArray<std::string> names;
  std::istringstream nameStream(line);
  std::string vertexName;
  while (nameStream >> vertexName) {
    for (size_t i = 0; i < names.getSize(); ++i) {
      if (names[i] == vertexName) {
        std::cerr << "Error: duplicate vertex: " << vertexName << "\n";
        return 1;
      }
    }
    names.push_back(vertexName);
  }

  size_t n = names.getSize();
  if (n == 0) {
    std::cerr << "Error: empty input\n";
    return 1;
  }

  DynamicArray<DynamicArray<int>> matrix(n);
  for (size_t i = 0; i < n; ++i) {
    if (!std::getline(std::cin, line)) {
      std::cerr << "Error: invalid matrix\n";
      return 1;
    }

    matrix[i] = DynamicArray<int>(n);
    std::istringstream rowStream(line);
    for (size_t j = 0; j < n; ++j) {
      std::string token;
      if (!(rowStream >> token)) {
        std::cerr << "Error: invalid matrix\n";
        return 1;
      }
      for (size_t c = 0; c < token.size(); ++c) {
        if (token[c] < '0' || token[c] > '9') {
          std::cerr << "Error: invalid weight: " << token << "\n";
          return 1;
        }
      }
      int val = std::stoi(token);
      if (val > 1023) {
        std::cerr << "Error: invalid weight: " << token << "\n";
        return 1;
      }
      matrix[i][j] = val;
    }

    std::string extra;
    if (rowStream >> extra) {
      std::cerr << "Error: invalid matrix\n";
      return 1;
    }
  }

  for (size_t i = 0; i < n; ++i) {
    if (matrix[i][i] != 0) {
      std::cerr << "Error: invalid matrix\n";
      return 1;
    }
    for (size_t j = i + 1; j < n; ++j) {
      if (matrix[i][j] != matrix[j][i]) {
        std::cerr << "Error: invalid matrix\n";
        return 1;
      }
    }
  }

  try {
    Graph graph(names, matrix);
    MSTResult mst = graph.kruskalMST();

    for (size_t i = 0; i < n; ++i) {
      if (i > 0) std::cout << " ";
      std::cout << names[i];
    }
    std::cout << "\n";

    for (size_t i = 0; i < n; ++i) {
      for (size_t j = 0; j < n; ++j) {
        if (j > 0) std::cout << " ";
        std::cout << matrix[i][j];
      }
      std::cout << "\n";
    }

    std::cout << "\n";

    for (size_t i = 0; i < mst.edges.getSize(); ++i) {
      std::cout << mst.edges[i] << "\n";
    }
    std::cout << mst.totalWeight << "\n";
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}