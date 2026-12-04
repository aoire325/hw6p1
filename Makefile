CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Wpedantic -g
TESTS = rbt-tests-first-step rbt-tests rbt-tests-additional

.PHONY: all test group1 group2 speed memory

all: $(TESTS) SpeedTest

# Rebuild when all is requested explicitly or selected by default.
ifneq ($(filter all,$(or $(MAKECMDGOALS),all)),)
$(TESTS) SpeedTest: FORCE
.PHONY: FORCE
FORCE:
endif

test: group1 group2

group1: rbt-tests-first-step rbt-tests
	./rbt-tests-first-step
	./rbt-tests

group2: rbt-tests-additional
	./rbt-tests-additional

rbt-tests-first-step: RedBlackTreeTestsFirstStep.cpp RedBlackTree.cpp RedBlackTree.h
	$(CXX) $(CXXFLAGS) RedBlackTreeTestsFirstStep.cpp RedBlackTree.cpp -o $@

rbt-tests: RedBlackTreeTests.cpp RedBlackTree.cpp RedBlackTree.h
	$(CXX) $(CXXFLAGS) RedBlackTreeTests.cpp RedBlackTree.cpp -o $@

rbt-tests-additional: RedBlackTreeAdditionalTests.cpp RedBlackTree.cpp RedBlackTree.h
	$(CXX) $(CXXFLAGS) RedBlackTreeAdditionalTests.cpp RedBlackTree.cpp -o $@

speed: SpeedTest
	./SpeedTest

SpeedTest: SpeedTest.cpp RedBlackTree.cpp RedBlackTree.h
	$(CXX) $(CXXFLAGS) -O2 SpeedTest.cpp RedBlackTree.cpp -o $@

memory: $(TESTS)
	@set -e; \
	if command -v valgrind >/dev/null 2>&1; then \
		for test in $(TESTS); do \
			valgrind --leak-check=full --errors-for-leak-kinds=all --error-exitcode=1 ./$$test; \
		done; \
	elif command -v leaks >/dev/null 2>&1; then \
		for test in $(TESTS); do \
			leaks --atExit -- ./$$test; \
		done; \
	else \
		printf '%s\n' 'Memory checking requires Valgrind or macOS leaks.' >&2; \
		exit 1; \
	fi
