# Harmonious Bitwise Tree – Problemsetter Assessment

This repository contains a complete Div1/Div2-level competitive programming problem named **"Harmonious Bitwise Tree"** .

The problem asks for the number of simple paths in a tree where the arithmetic sum of node weights equals their bitwise XOR.  
The key mathematical insight: sum equals XOR iff all numbers are bitwise disjoint (no carry propagation).

The intended solution employs **Centroid Decomposition** combined with **Sum Over Subsets (SOS) DP** to count disjoint mask pairs in O(N log N + 2^18 * 18) time, fitting comfortably under the 2.0 second time limit.

The repository includes:
- Full problem statement (`problem.md`)
- Explanation of the optimal solution (`solution.md`)
- Fast C++20 implementation (`solution.cpp`)
- Brute-force verifier for small cases (`solution_bf.cpp`)
- Test generator (`generator.cpp`) covering adversarial topologies
- Five strong test cases with expected outputs
- Three failed AI attempts by Qwen3‑235B‑A22B‑2507 (`qwen/`)

**Search‑proof validation:** The core concept of combining sum‑XOR equality with tree paths and requiring SOS DP is not a known Codeforces problem; it exploits a specific LLM inference bottleneck.
