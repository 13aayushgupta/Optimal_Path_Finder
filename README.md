# Optimal Path Finder
This repository contains a C++ implementation of an algorithm to find the optimal path for the classic Traveling Salesperson Problem (TSP). The program finds the shortest possible route that visits a set of cities and returns to the origin city, ensuring each city is visited exactly once. This implementation uses a recursive backtracking approach to explore every single possible permutation of cities.

## Time Complexity
$O(N!)$

The algorithm checks every possible permutation of the $N$ cities. Starting from a fixed city, there are $(N−1)$ possible paths to explore. This results in an overall time complexity of $O(N!)$.

## Space Complexity
$O(N^2)$

The primary data structure is the adjacency matrix, which stores the distance between every pair of cities. This requires $N \times N$ space. Additional space is used for the recursion stack and helper vectors, but this is dominated by the matrix, resulting in an overall space complexity of $O(N^2)$.