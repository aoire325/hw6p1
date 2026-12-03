#include "RedBlackTree.h"

#include <cassert>
#include <limits>
#include <stdexcept>

RedBlackTree::RedBlackTree() = default;

RedBlackTree::RedBlackTree(int value) {
    Insert(value);
}

// Copying the vector copies every node, including its color and index links.
RedBlackTree::RedBlackTree(const RedBlackTree &other) = default;

RedBlackTree &RedBlackTree::operator=(const RedBlackTree &other) = default;

// The vector automatically releases its storage.
RedBlackTree::~RedBlackTree() = default;

void RedBlackTree::Insert(int value) {
    // One optimized SpeedTest run on this Mac measured 0.2 to 0.3 microseconds
    // per insertion with about 3.7 million IDs in the tree.
    int parent = -1;
    int current = root;
    while (current != -1) {
        parent = current;
        if (value == nodes[current].data) {
            // Reject duplicates before allocating or changing the tree.
            throw std::invalid_argument("Cannot insert a duplicate value");
        }
        if (value < nodes[current].data) {
            current = nodes[current].left;
        } else {
            current = nodes[current].right;
        }
    }

    // Appending can move the vector's storage, but index numbers stay valid.
    if (nodes.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        throw std::length_error("Too many nodes for integer indices");
    }
    int node = static_cast<int>(nodes.size());
    nodes.emplace_back(value);
    nodes[node].parent = parent;
    if (parent == -1) {
        root = node;
    } else if (value < nodes[parent].data) {
        nodes[parent].left = node;
    } else {
        nodes[parent].right = node;
    }
    FixInsertion(node);
}

void RedBlackTree::RotateLeft(int node) {
    int promoted = nodes[node].right;
    nodes[node].right = nodes[promoted].left;
    if (nodes[promoted].left != -1) {
        nodes[nodes[promoted].left].parent = node;
    }

    nodes[promoted].parent = nodes[node].parent;
    if (nodes[node].parent == -1) {
        root = promoted;
    } else if (node == nodes[nodes[node].parent].left) {
        nodes[nodes[node].parent].left = promoted;
    } else {
        nodes[nodes[node].parent].right = promoted;
    }
    nodes[promoted].left = node;
    nodes[node].parent = promoted;
}

void RedBlackTree::RotateRight(int node) {
    int promoted = nodes[node].left;
    nodes[node].left = nodes[promoted].right;
    if (nodes[promoted].right != -1) {
        nodes[nodes[promoted].right].parent = node;
    }

    nodes[promoted].parent = nodes[node].parent;
    if (nodes[node].parent == -1) {
        root = promoted;
    } else if (node == nodes[nodes[node].parent].left) {
        nodes[nodes[node].parent].left = promoted;
    } else {
        nodes[nodes[node].parent].right = promoted;
    }
    nodes[promoted].right = node;
    nodes[node].parent = promoted;
}

void RedBlackTree::FixInsertion(int node) {
    // A red new leaf preserves black heights. Only a red parent needs repair.
    while (node != root && nodes[nodes[node].parent].color == COLOR_RED) {
        int parent = nodes[node].parent;
        int grandparent = nodes[parent].parent;
        if (parent == nodes[grandparent].left) {
            int uncle = nodes[grandparent].right;
            if (uncle != -1 && nodes[uncle].color == COLOR_RED) {
                // Recolor both children and carry the possible conflict upward.
                nodes[parent].color = COLOR_BLACK;
                nodes[uncle].color = COLOR_BLACK;
                nodes[grandparent].color = COLOR_RED;
                node = grandparent;
            } else {
                if (node == nodes[parent].right) {
                    // Turn the inside bend into an outside line first.
                    node = parent;
                    RotateLeft(node);
                }
                // A rotation can change which nodes are the parent and grandparent.
                parent = nodes[node].parent;
                grandparent = nodes[parent].parent;
                nodes[parent].color = COLOR_BLACK;
                nodes[grandparent].color = COLOR_RED;
                RotateRight(grandparent);
            }
        } else {
            // The same cases, reflected across the grandparent.
            int uncle = nodes[grandparent].left;
            if (uncle != -1 && nodes[uncle].color == COLOR_RED) {
                nodes[parent].color = COLOR_BLACK;
                nodes[uncle].color = COLOR_BLACK;
                nodes[grandparent].color = COLOR_RED;
                node = grandparent;
            } else {
                if (node == nodes[parent].left) {
                    node = parent;
                    RotateRight(node);
                }
                parent = nodes[node].parent;
                grandparent = nodes[parent].parent;
                nodes[parent].color = COLOR_BLACK;
                nodes[grandparent].color = COLOR_RED;
                RotateLeft(grandparent);
            }
        }
    }
    nodes[root].color = COLOR_BLACK;
}

bool RedBlackTree::Contains(int value) const {
    return FindNode(value) != -1;
}

int RedBlackTree::FindNode(int value) const {
    int node = root;
    while (node != -1) {
        if (value == nodes[node].data) {
            return node;
        }
        if (value < nodes[node].data) {
            node = nodes[node].left;
        } else {
            node = nodes[node].right;
        }
    }
    return -1;
}

void RedBlackTree::Remove(int value) {
    // The same SpeedTest run measured 1.3 to 9.6 microseconds per removal.
    int node = FindNode(value);
    if (node == -1) {
        return;
    }

    // With two children, keep the position and remove its in-order successor.
    if (nodes[node].left != -1 && nodes[node].right != -1) {
        int successor = nodes[node].right;
        while (nodes[successor].left != -1) {
            successor = nodes[successor].left;
        }
        nodes[node].data = nodes[successor].data;
        node = successor;
    }

    const int child = nodes[node].left != -1 ? nodes[node].left : nodes[node].right;
    const int parent = nodes[node].parent;
    ReplaceNode(node, child);
    if (nodes[node].color == COLOR_BLACK) {
        FixRemoval(child, parent);
    }

    // Keep the vector dense by moving just the last node into the vacated slot.
    const int last = static_cast<int>(nodes.size()) - 1;
    if (node != last) {
        nodes[node] = nodes[last];
        ReplaceNode(last, node);
        if (nodes[node].left != -1) {
            nodes[nodes[node].left].parent = node;
        }
        if (nodes[node].right != -1) {
            nodes[nodes[node].right].parent = node;
        }
    }
    nodes.pop_back();
}

void RedBlackTree::ReplaceNode(int node, int replacement) {
    const int parent = nodes[node].parent;
    if (parent == -1) {
        root = replacement;
    } else if (node == nodes[parent].left) {
        nodes[parent].left = replacement;
    } else {
        nodes[parent].right = replacement;
    }
    if (replacement != -1) {
        nodes[replacement].parent = parent;
    }
}

int RedBlackTree::ColorOf(int node) const {
    return node == -1 ? COLOR_BLACK : nodes[node].color;
}

void RedBlackTree::FixRemoval(int node, int parent) {
    while (node != root && ColorOf(node) == COLOR_BLACK) {
        const bool isLeft = node == nodes[parent].left;
        // A subtree missing one black node must have a nonempty sibling.
        int sibling = isLeft ? nodes[parent].right : nodes[parent].left;
        if (nodes[sibling].color == COLOR_RED) {
            nodes[sibling].color = COLOR_BLACK;
            nodes[parent].color = COLOR_RED;
            if (isLeft) {
                RotateLeft(parent);
            } else {
                RotateRight(parent);
            }
            sibling = isLeft ? nodes[parent].right : nodes[parent].left;
        }

        const int nearChild = isLeft ? nodes[sibling].left : nodes[sibling].right;
        int farChild = isLeft ? nodes[sibling].right : nodes[sibling].left;
        if (ColorOf(nearChild) == COLOR_BLACK && ColorOf(farChild) == COLOR_BLACK) {
            // Lower the sibling's black height and repair at the parent.
            nodes[sibling].color = COLOR_RED;
            node = parent;
            parent = nodes[node].parent;
            continue;
        }

        if (ColorOf(farChild) == COLOR_BLACK) {
            // Rotate the red near child into the sibling position first.
            nodes[nearChild].color = COLOR_BLACK;
            nodes[sibling].color = COLOR_RED;
            if (isLeft) {
                RotateRight(sibling);
            } else {
                RotateLeft(sibling);
            }
            farChild = sibling;
            sibling = nearChild;
        }

        nodes[sibling].color = nodes[parent].color;
        nodes[parent].color = COLOR_BLACK;
        nodes[farChild].color = COLOR_BLACK;
        if (isLeft) {
            RotateLeft(parent);
        } else {
            RotateRight(parent);
        }
        return;
    }

    if (node != -1) {
        nodes[node].color = COLOR_BLACK;
    }
}

int RedBlackTree::GetMin() const {
    if (root == -1) {
        throw std::invalid_argument("An empty tree has no minimum");
    }
    int node = root;
    while (nodes[node].left != -1) {
        node = nodes[node].left;
    }
    return nodes[node].data;
}

int RedBlackTree::GetMax() const {
    if (root == -1) {
        throw std::invalid_argument("An empty tree has no maximum");
    }
    int node = root;
    while (nodes[node].right != -1) {
        node = nodes[node].right;
    }
    return nodes[node].data;
}

std::string RedBlackTree::NodeString(int node) const {
    return std::string(" ") + (nodes[node].color == COLOR_RED ? "R" : "B")
           + std::to_string(nodes[node].data) + " ";
}

std::string RedBlackTree::ToInfixString(int node) const {
    if (node == -1) {
        return "";
    }
    return ToInfixString(nodes[node].left) + NodeString(node)
           + ToInfixString(nodes[node].right);
}

std::string RedBlackTree::ToPrefixString(int node) const {
    if (node == -1) {
        return "";
    }
    return NodeString(node) + ToPrefixString(nodes[node].left)
           + ToPrefixString(nodes[node].right);
}

std::string RedBlackTree::ToPostfixString(int node) const {
    if (node == -1) {
        return "";
    }
    return ToPostfixString(nodes[node].left) + ToPostfixString(nodes[node].right)
           + NodeString(node);
}

int RedBlackTree::CheckSubtree(int node, int parent, long long lower,
                               long long upper,
                               unsigned long long int &count) const {
    if (node == -1) {
        return 1; // Missing children are black leaves.
    }

    // Check the index before using it to access the vector.
    assert(node >= 0 && static_cast<std::size_t>(node) < nodes.size());
    const RBTNode &current = nodes[node];
    assert(current.parent == parent);
    assert(lower < current.data && current.data < upper);
    assert(current.color == COLOR_RED || current.color == COLOR_BLACK);

    ++count;
    assert(count <= nodes.size());
    const int leftHeight = CheckSubtree(current.left, node, lower,
                                        current.data, count);
    const int rightHeight = CheckSubtree(current.right, node, current.data,
                                         upper, count);
    assert(leftHeight == rightHeight);
    if (current.color == COLOR_RED) {
        assert(current.left == -1 || nodes[current.left].color == COLOR_BLACK);
        assert(current.right == -1 || nodes[current.right].color == COLOR_BLACK);
    }

    (void)parent;
    (void)rightHeight;
    return leftHeight + (current.color == COLOR_BLACK ? 1 : 0);
}

void RedBlackTree::PrivateTests() const {
    if (root == -1) {
        assert(nodes.empty());
        return;
    }

    assert(root >= 0 && static_cast<std::size_t>(root) < nodes.size());
    assert(nodes[root].parent == -1);
    assert(nodes[root].color == COLOR_BLACK);

    unsigned long long int count = 0;
    CheckSubtree(root, -1, std::numeric_limits<long long>::lowest(),
                 std::numeric_limits<long long>::max(), count);
    // Every allocated node must be reachable exactly once from the root.
    assert(count == nodes.size());
}
