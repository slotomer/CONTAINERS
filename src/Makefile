CXX = g++
CXXFLAGS = -Wall -Wextra -Werror
GTEST_LIBS = -lgtest -lgtest_main -pthread

SRCS = \
	s21_containers.h \
	s21_containersplus.h \
	binary_tree.h \
	s21_array.h \
	s21_list.h \
	s21_map.h \
	s21_multiset.h \
	s21_queue.h \
	s21_set.h \
	s21_stack.h \
	s21_vector.h

TEST_FILES = \
	tests/test_array.cpp \
	tests/test_list.cpp \
	tests/test_map.cpp \
	tests/test_multiset.cpp \
	tests/test_set.cpp \
	tests/test_vector.cpp \
	tests/test_stack.cpp \
	tests/test_queue.cpp

TEST_BINS = $(patsubst tests/%.cpp, bin/%, $(TEST_FILES))

.PHONY: all clean test report style

all: test

test: $(TEST_BINS)
	@for test_bin in $(TEST_BINS); do \
		./$$test_bin || exit 1; \
		done

bin/test_array: tests/test_array.cpp $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) --coverage $< -o $@ -I. $(GTEST_LIBS)

bin/test_list: tests/test_list.cpp $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) --coverage $< -o $@ -I. $(GTEST_LIBS)

bin/test_map: tests/test_map.cpp $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) --coverage $< -o $@ -I. $(GTEST_LIBS)

bin/test_multiset: tests/test_multiset.cpp $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) --coverage $< -o $@ -I. $(GTEST_LIBS)

bin/test_set: tests/test_set.cpp $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) --coverage $< -o $@ -I. $(GTEST_LIBS)

bin/test_vector: tests/test_vector.cpp $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) --coverage $< -o $@ -I. $(GTEST_LIBS)

bin/test_stack: tests/test_stack.cpp $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) --coverage $< -o $@ -I. $(GTEST_LIBS)

bin/test_queue: tests/test_queue.cpp $(SRCS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) --coverage $< -o $@ -I. $(GTEST_LIBS)

clean:
	rm -rf bin *.gcda *.gcno coverage.*

report: clean test
	gcovr -r . --html --html-details -o coverage.html --exclude ".*binary_tree\.h" --exclude "tests/.*" --object-directory bin
	open coverage.html

style:
	clang-format -n *.h tests/*.cpp
