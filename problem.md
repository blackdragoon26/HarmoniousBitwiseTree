# Harmonious Bitwise Tree

**Time limit:** 2 seconds  
**Memory limit:** 256 MB

## Problem Statement

Aeron, an esoteric network architect, has constructed a specialized energy grid. The grid consists of `N` quantum nodes connected by `N-1` bidirectional energy conduits, forming a mathematically perfect tree structure. Every node `i` holds a latent integer energy level, denoted as `A_i`.

Aeron is analyzing the stability of the energy transfers within the grid. He defines a simple path between two distinct nodes `u` and `v` as **harmonious** if the standard arithmetic sum of all the energy levels of the nodes on the path is exactly equal to the bitwise XOR sum of the energy levels of the nodes on the path.

Formally, let the sequence of nodes on the simple path from `u` to `v` be `P = [x_1, x_2, …, x_k]`. The path is harmonious if and only if the following equivalence holds true:

\[
\sum_{i=1}^{k} A_{x_i} = \bigoplus_{i=1}^{k} A_{x_i}
\]

Given the configuration of the network and the energy levels of each node, determine the total number of unordered pairs of distinct nodes `(u, v)` such that the path between them is harmonious.

## Input

- The first line contains a single integer `N` (1 ≤ N ≤ 10<sup>5</sup>) — the number of quantum nodes.
- The second line contains `N` space‑separated integers `A_1, A_2, …, A_N` (0 ≤ A<sub>i</sub> < 262144) — the energy levels.
- Each of the following `N-1` lines contains two integers `u` and `v` (1 ≤ u, v ≤ N, u ≠ v), indicating a bidirectional energy conduit. It is guaranteed that the provided edges form a tree.

## Output

Print a single integer — the total number of harmonious paths.

## Examples

### Example 1
**Input**
5
1 2 4 1 2
1 2
2 3
3 4
3 5

**Output**
7

**Explanation**  
The harmonious paths are:
- (1,2): sum=3, xor=3  
- (1,3): sum=7, xor=7  
- (1,4): sum=8, xor=8  
- (2,3): sum=6, xor=6  
- (2,4): sum=7, xor=7  
- (3,4): sum=5, xor=5  
- (4,5): sum=3, xor=3  
Total 7.

### Example 2
**Input**
4
0 0 0 0
1 2
2 3
3 4

**Output**
6

**Explanation**  
All 6 possible pairs among 4 nodes are harmonious because the sum and xor are both 0.

## Notes

- The answer may be large; use 64‑bit integers.
- The problem strictly requires an O(N log N · 2<sup>18</sup>) or better solution.
- Naive O(N<sup>2</sup>) traversal will exceed the time limit.


