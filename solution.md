# Solution Explanation – Harmonious Bitwise Tree

## Mathematical Core
A sequence of non‑negative integers satisfies `sum == xor` **iff** no two numbers share a set bit in the same position. Equivalently, their bitwise `AND` with each other is always zero.

Let the bitmask of a path be the bitwise `OR` of all node values on that path. The path is harmonious iff during construction we never encounter a node whose value shares a bit with the current mask. This implies that **each bit can appear at most once on any harmonious path**.

## Centroid Decomposition Framework
Because the tree can have `O(N^2)` paths, we use Centroid Decomposition to process paths efficiently. For each centroid `C`:

1. Run a constrained DFS into each adjacent subtree (child component). Maintain a running bitmask `mask` (the OR of node values). If the next node's value has any overlapping bit with `mask`, terminate that branch — the disjoint property is broken permanently.
2. Collect all valid masks that can be obtained starting from `C` and going strictly into one child subtree. Note: the path *including* `C` must also satisfy disjointness; if `C` itself shares a bit with any node on the path, that path is invalid. This is handled by starting the DFS from `C` with an initial mask of `0` and first checking whether `C` can be added. Actually, the path is between two nodes in the subtree; the centroid itself is part of all paths passing through it. Therefore we need to count pairs of masks from **different** child subtrees that are mutually disjoint **and** also disjoint with the centroid's value. A cleaner approach: pre‑filter all masks that are disjoint with `A[C]`, then count cross‑component pairs that are disjoint from each other.

## Counting Disjoint Mask Pairs with SOS DP
After gathering all valid masks from all child subtrees (each mask is an integer < 2<sup>18</sup>), we need to count the number of pairs `(mask1, mask2)` from different subtrees such that `(mask1 & mask2) == 0`.

This can be done in `O(V log V)` per centroid, where `V = 2^18`:

- Maintain a global frequency array `freq[mask]` that accumulates counts of masks from all subtrees processed so far.
- For each child subtree, we first query how many masks in the global array are disjoint with each mask from the child. The number of masks disjoint with a given mask `m` equals the sum over all submasks of `(~m) & (V-1)`. This can be precomputed with SOS DP.

Algorithm sketch for one centroid:

1. Initialize a global frequency array `global_freq` of size `V` to zero.
2. For each child component `comp`:
   - Collect its valid masks into `child_masks[]`.
   - For each mask in `child_masks`, compute `cnt = query_disjoint(mask)` using the precomputed SOS DP on `global_freq`. Add `cnt` to the answer.
   - Then insert all masks from `child_masks` into `global_freq`.
3. After all children are processed, recurse on each subtree of the centroid.

**SOS DP Precomputation:**  
Given an array `F`, the SOS DP transform computes `F'[mask] = sum_{submask ⊆ mask} F[submask]`.  
After this transform, the number of elements disjoint with a mask `m` is `F'[(~m) & (V-1)]`.

Because we only need to query after each child insertion, we can either rebuild SOS each time (too slow) or maintain the array and update it incrementally. Since the total number of mask insertions across all centroids is `O(N log N)`, we can afford to rebuild SOS from scratch for each centroid: at most `O(log N)` centroids, each rebuild takes `O(V * 18)` which is acceptable for `V=2^18` (approx 5e6 operations per rebuild). With 17 layers of recursion, total ~85e6 ops, well under 2 seconds with optimizations.

## Complexity
- Centroid decomposition: `O(N log N)` recursive steps.
- Per centroid: collecting masks from all subtrees via DFS (overall `O(N log N)`).
- Per centroid: SOS DP rebuild and queries: `O(2^18 * 18)`.
- Overall: `O(N log N + (log N) * 2^18 * 18)`.
- Memory: `O(N + 2^18)`.

## Implementation Details
- Use `int` for masks (up to 262143).
- Use `long long` for answer and frequencies.
- Use iterative SOS loops to avoid recursion.
- Coordinate compression not needed because the mask range is fixed.
- Use `#pragma GCC optimize` and fast I/O for performance. (commented out fn)
