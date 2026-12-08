#pragma once
#include "Array.h"
#include "Graph.h"

static bool compareEdge(const Edge& a, const Edge& b) {
  if (a.weight != b.weight) return a.weight < b.weight;
  if (a.u != b.u) return a.u < b.u;
  return a.v < b.v;
}

static void merge(DynamicArray<Edge>& arr, int left, int mid, int right) {
  int leftHalf = mid - left + 1;
  int rightHalf = right - mid;

  DynamicArray<Edge> L(leftHalf);
  DynamicArray<Edge> R(rightHalf);

  for (int i = 0; i < leftHalf; ++i) L[i] = arr[left + i];
  for (int j = 0; j < rightHalf; ++j) R[j] = arr[mid + 1 + j];

  int i = 0, j = 0, k = left;
  while (i < leftHalf && j < rightHalf) {
    if (compareEdge(L[i], R[j])) {
      arr[k++] = L[i++];
    } else {
      arr[k++] = R[j++];
    }
  }

  while (i < leftHalf) arr[k++] = L[i++];
  while (j < rightHalf) arr[k++] = R[j++];
}

static void mergeSort(DynamicArray<Edge>& arr, int left, int right) {
  if (left >= right) return;
  int mid = left + (right - left) / 2;
  mergeSort(arr, left, mid);
  mergeSort(arr, mid + 1, right);
  merge(arr, left, mid, right);
}