# Assignment 6: Red-Black Tree

## Build

Requires `g++` with C++11 support and Make.

```sh
make all
```

`make all` compiles and runs both groups of tests and the speed test. Use
`make group1` for the supplied Part 1 tests and `make group2` for the additional
tests, including removal and mixed updates. `make test` runs both test groups.

`make memory` checks all test programs with Valgrind or macOS `leaks`.
`make speed` runs the 3.7-million-ID simulation and prints five individual
removal times and five individual insertion times.

## Interface and behavior

- Empty, single-integer, and deep-copy constructors.
- `Insert(int)` restores red-black properties using recoloring and rotations.
  Duplicate values throw `std::invalid_argument` without changing the tree.
- `Remove(int)` deletes a value and restores red-black properties. Removing a
  missing value is a no-op.
- `Contains(int)` returns whether a value is present.
- `GetMin()` and `GetMax()` return the smallest and largest integers. On an
  empty tree, both throw `std::invalid_argument`.
- `Size()` returns the number of distinct nodes.
- `ToInfixString()`, `ToPrefixString()`, and `ToPostfixString()` recursively
  traverse the tree. Every node includes its color and surrounding spaces,
  for example `" B20  R10  R30 "` in prefix order.
- `PrivateTests()` asserts root color, parent links, BST ordering, node count,
  absence of adjacent red nodes, and equal black heights. These checks require
  assertions to be enabled.

The implementation stores nodes in a `std::vector<RBTNode>`. The `root`, `left`,
`right`, and `parent` links are integer indices; `-1` means no node. For example,
`nodes[node].left` gives the index of a node's left child. Indices remain valid
when the vector grows. The tree implementation uses no explicit pointers,
`new`, or `delete`.

The vector handles memory cleanup and copies every node when a tree is copied,
so separate trees remain independent. After removal, the last vector element
fills the vacant slot and its neighboring indices are updated.

Search, removal, and finding extrema take O(log n) time. Size takes O(1).
Insertion takes O(log n) amortized time, with an occasional O(n) vector
reallocation. Deep copying takes O(n). Traversal string concatenation can take
O(n log n) time in a balanced tree, and the recursive traversal visits each
node once. Integer indices limit the tree to
`std::numeric_limits<int>::max()` nodes.

## Extra checks

The additional suite covers all four three-node rotation cases, four-node
recoloring, empty trees, integer limits,
duplicate rejection, copy independence and self-assignment, all 5,040 insertion
orders of seven distinct values, ascending and descending sequences of 4,096
values, and reproducible random insertions checked against `std::set`. Removal
tests cover missing values, deleting the root and extrema, draining the tree,
and reinserting after the tree is empty. The mixed-update test checks 10,000
insertions and removals against `std::set`.

## Submission

The assignment also requests a public GitHub repository, a video recording,
and submission of the repository link and video on Canvas. Those submission
steps must be completed separately. For the recording, explain the node links,
insertion repair cases, recursive traversals, copy ownership, and test results.

OpenAI Codex assisted with the implementation, tests, and speed test.
