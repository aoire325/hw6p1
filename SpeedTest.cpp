#include "RedBlackTree.h"

#include <cassert>
#include <chrono>
#include <iostream>
#include <random>

namespace {
using Clock = std::chrono::steady_clock;

void PrintTime(const char *operation, int id, Clock::duration elapsed) {
    const auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed);
    std::cout << operation << '(' << id << "): " << nanoseconds.count() << " ns\n";
}
} // namespace

int main() {
    // Workload specified in the Assignment 6 Part 2 handout.
    // Implementation assisted by OpenAI Codex.
    const int initialUsers = 3700000;
    const int dailyChanges = 5;
    RedBlackTree users;

    const auto buildStart = Clock::now();
    for (int id = 0; id < initialUsers; ++id) {
        users.Insert(id);
    }
    const std::chrono::duration<double> buildTime = Clock::now() - buildStart;
    std::cout << "Allocated " << initialUsers << " IDs in " << buildTime.count() << " s\n";

    std::mt19937 generator(603);
    // A larger ID range gives new users IDs that are available to allocate.
    std::uniform_int_distribution<int> candidateId(0, 2 * initialUsers - 1);
    for (int removed = 0; removed < dailyChanges;) {
        const int id = candidateId(generator);
        if (!users.Contains(id)) {
            continue;
        }

        const auto start = Clock::now();
        users.Remove(id);
        const auto elapsed = Clock::now() - start;
        PrintTime("Remove", id, elapsed);
        assert(!users.Contains(id));
        ++removed;
    }
    assert(users.Size() == initialUsers - dailyChanges);

    for (int inserted = 0; inserted < dailyChanges;) {
        const int id = candidateId(generator);
        if (users.Contains(id)) {
            continue;
        }

        const auto start = Clock::now();
        users.Insert(id);
        const auto elapsed = Clock::now() - start;
        PrintTime("Insert", id, elapsed);
        assert(users.Contains(id));
        ++inserted;
    }
    assert(users.Size() == initialUsers);
    std::cout << "Active IDs after one day: " << users.Size() << '\n';
}
