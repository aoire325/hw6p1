#include "RedBlackTree.h"

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <vector>


template <typename Action>
void ExpectInvalidArgument(Action action) {
    bool caught = false;
    try {
        action();
    } catch (const std::invalid_argument &) {
        caught = true;
    }
    assert(caught);
}

std::vector<int> TraversalValues(const std::string &text) {
    std::istringstream input(text);
    std::vector<int> values;
    char color;
    int value;
    std::string reconstructed;
    while (input >> color) {
        assert(color == 'B' || color == 'R');
        const bool readValue = static_cast<bool>(input >> value);
        assert(readValue);
        (void)readValue;
        values.push_back(value);
        reconstructed += std::string(" ") + color + std::to_string(value) + " ";
    }
    // This also checks the required spaces around every individual node.
    assert(reconstructed == text);
    return values;
}

void CheckContents(const RedBlackTree &tree, const std::set<int> &expected) {
    tree.PrivateTests();
    assert(tree.Size() == expected.size());
    const std::vector<int> sorted(expected.begin(), expected.end());
    assert(TraversalValues(tree.ToInfixString()) == sorted);

    std::vector<int> prefix = TraversalValues(tree.ToPrefixString());
    std::vector<int> postfix = TraversalValues(tree.ToPostfixString());
    if (!sorted.empty()) {
        assert(prefix.front() == postfix.back());
        assert(tree.GetMin() == sorted.front());
        assert(tree.GetMax() == sorted.back());
    }
    std::sort(prefix.begin(), prefix.end());
    std::sort(postfix.begin(), postfix.end());
    assert(prefix == sorted);
    assert(postfix == sorted);
    for (int value : expected) {
        assert(tree.Contains(value));
    }
}

void TestEmptyAndSingleton() {
    RedBlackTree empty;
    CheckContents(empty, {});
    assert(!empty.Contains(0));
    ExpectInvalidArgument([&]() { empty.GetMin(); });
    ExpectInvalidArgument([&]() { empty.GetMax(); });

    RedBlackTree copiedEmpty(empty);
    CheckContents(copiedEmpty, {});
    copiedEmpty.Insert(42);
    CheckContents(empty, {});
    CheckContents(copiedEmpty, {42});

    const RedBlackTree singleton(-17);
    CheckContents(singleton, {-17});
    assert(singleton.ToPrefixString() == " B-17 ");
    assert(singleton.ToPostfixString() == " B-17 ");
}

void TestRotationsAndRecoloring() {
    // Four three-node shapes require the two outside and two inside repairs.
    const int orders[][3] = {{30, 20, 10}, {10, 20, 30},
                             {30, 10, 20}, {10, 30, 20}};
    for (const auto &order : orders) {
        RedBlackTree tree;
        for (int value : order) {
            tree.Insert(value);
            tree.PrivateTests();
        }
        assert(tree.ToPrefixString() == " B20  R10  R30 ");
        assert(tree.ToInfixString() == " R10  B20  R30 ");
        assert(tree.ToPostfixString() == " R10  R30  B20 ");
    }

    const int fourthValues[] = {5, 25, 35, 50};
    const char *expected[] = {
        " B30  B15  R5  B45 ", " B30  B15  R25  B45 ",
        " B30  B15  B45  R35 ", " B30  B15  B45  R50 "
    };
    for (int i = 0; i < 4; ++i) {
        RedBlackTree tree;
        for (int value : {30, 15, 45, fourthValues[i]}) {
            tree.Insert(value);
        }
        tree.PrivateTests();
        assert(tree.ToPrefixString() == expected[i]);
    }
}

void TestDuplicatesAndIntegerLimits() {
    RedBlackTree tree;
    const std::set<int> expected = {INT_MIN, -1, 0, 1, INT_MAX};
    for (int value : {0, INT_MIN, INT_MAX, -1, 1}) {
        tree.Insert(value);
    }
    CheckContents(tree, expected);
    for (int value : expected) {
        const std::string before = tree.ToPrefixString();
        ExpectInvalidArgument([&]() { tree.Insert(value); });
        assert(tree.ToPrefixString() == before);
        CheckContents(tree, expected);
    }
    assert(!tree.Contains(-2));
    assert(!tree.Contains(2));
    assert(!tree.Contains(INT_MIN + 1));
    assert(!tree.Contains(INT_MAX - 1));
}

void TestCopyOwnership() {
    RedBlackTree copy;
    {
        RedBlackTree original;
        for (int value : {11, 23, 9, 52, 31, 4}) {
            original.Insert(value);
        }
        RedBlackTree constructed(original);
        assert(constructed.ToPrefixString() == original.ToPrefixString());
        assert(constructed.ToInfixString() == original.ToInfixString());
        assert(constructed.ToPostfixString() == original.ToPostfixString());
        constructed.Insert(-100);
        original.Insert(200);
        assert(!original.Contains(-100));
        assert(!constructed.Contains(200));
        original.PrivateTests();
        constructed.PrivateTests();

        copy.Insert(-999);
        copy = original; // Replace an already allocated tree.
        assert(copy.ToPrefixString() == original.ToPrefixString());
        RedBlackTree &alias = copy;
        copy = alias; // Self-assignment must preserve ownership and contents.
        assert(copy.ToPrefixString() == original.ToPrefixString());
    }
    // The assigned tree must survive destruction of its source.
    CheckContents(copy, {4, 9, 11, 23, 31, 52, 200});
    copy.Insert(300);
    CheckContents(copy, {4, 9, 11, 23, 31, 52, 200, 300});

    RedBlackTree empty;
    copy = empty;
    CheckContents(copy, {});
    copy.Insert(7);
    CheckContents(copy, {7});
}

// OpenAI Codex assisted with the removal and mixed-update coverage.
void TestRemoval() {
    RedBlackTree oneChild(20);
    oneChild.Insert(10);
    oneChild.Remove(20);
    assert(oneChild.ToPrefixString() == " B10 ");
    CheckContents(oneChild, {10});

    RedBlackTree blackLeaf;
    for (int value : {30, 15, 45, 10}) {
        blackLeaf.Insert(value);
    }
    blackLeaf.Remove(45);
    assert(blackLeaf.ToPrefixString() == " B15  B10  B30 ");
    CheckContents(blackLeaf, {10, 15, 30});

    RedBlackTree tree;
    tree.Remove(20);
    CheckContents(tree, {});

    std::set<int> expected = {INT_MIN, 5, 10, 15, 20, 25, 30, 35, INT_MAX};
    for (int value : {20, 10, 30, 5, 15, 25, 35, INT_MIN, INT_MAX}) {
        tree.Insert(value);
    }
    const RedBlackTree original(tree);
    tree.Remove(0);
    assert(tree.ToPrefixString() == original.ToPrefixString());

    for (int value : {20, INT_MIN, 15, 10, INT_MAX, 30, 5, 35, 25}) {
        tree.Remove(value);
        expected.erase(value);
        assert(!tree.Contains(value));
        CheckContents(tree, expected);
        assert(original.Contains(value));
    }

    tree.Insert(20);
    CheckContents(tree, {20});
}

void TestMixedUpdates() {
    RedBlackTree tree;
    std::set<int> expected;
    std::mt19937 generator(604);
    std::uniform_int_distribution<int> values(-128, 128);
    for (int step = 0; step < 10000; ++step) {
        const int value = values(generator);
        if (generator() % 2 == 0) {
            if (expected.insert(value).second) {
                tree.Insert(value);
            } else {
                ExpectInvalidArgument([&]() { tree.Insert(value); });
            }
        } else {
            tree.Remove(value);
            expected.erase(value);
        }
        tree.PrivateTests();
        assert(tree.Size() == expected.size());
        assert(tree.Contains(value) == (expected.count(value) != 0));
        if (step % 100 == 0) {
            CheckContents(tree, expected);
        }
    }
    CheckContents(tree, expected);
}

void TestAllSmallPermutations() {
    std::vector<int> values = {0, 1, 2, 3, 4, 5, 6};
    do {
        RedBlackTree tree;
        std::set<int> expected;
        for (int value : values) {
            tree.Insert(value);
            expected.insert(value);
            // Validate each intermediate shape, not just the finished tree.
            CheckContents(tree, expected);
        }
    } while (std::next_permutation(values.begin(), values.end()));
}

void TestLargeOrderedAndRandomInsertions() {
    for (bool reversed : {false, true}) {
        RedBlackTree tree;
        std::set<int> expected;
        for (int i = 0; i < 4096; ++i) {
            const int value = reversed ? 4095 - i : i;
            tree.Insert(value);
            expected.insert(value);
            tree.PrivateTests();
            assert(tree.Size() == expected.size());
        }
        CheckContents(tree, expected);
    }

    std::mt19937 generator(603);
    std::uniform_int_distribution<int> distribution(-1000, 1000);
    for (int round = 0; round < 8; ++round) {
        RedBlackTree tree;
        std::set<int> expected;
        for (int i = 0; i < 1200; ++i) {
            const int value = distribution(generator);
            if (expected.insert(value).second) {
                tree.Insert(value);
            } else {
                ExpectInvalidArgument([&]() { tree.Insert(value); });
            }
            tree.PrivateTests();
            assert(tree.Size() == expected.size());
            const int probe = distribution(generator);
            assert(tree.Contains(probe) == (expected.count(probe) != 0));
            assert(tree.GetMin() == *expected.begin());
            assert(tree.GetMax() == *expected.rbegin());
        }
        CheckContents(tree, expected);
        RedBlackTree copy(tree);
        assert(copy.ToPrefixString() == tree.ToPrefixString());
        CheckContents(copy, expected);
    }
}

int main() {
    TestEmptyAndSingleton();
    TestRotationsAndRecoloring();
    TestDuplicatesAndIntegerLimits();
    TestCopyOwnership();
    TestRemoval();
    TestMixedUpdates();
    TestAllSmallPermutations();
    TestLargeOrderedAndRandomInsertions();
    std::cout << "ALL ADDITIONAL TESTS PASSED!!" << std::endl;
}
