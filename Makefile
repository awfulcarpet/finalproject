.POSIX:
.SUFFIXES:

WARNINGS = -Werror -Wall -Wextra -Wpedantic
CXXFLAGS = -std=c++23 $(WARNINGS) -ggdb
LDLIBS = 
INCLUDES = -I./include/
TESTLDLIBS = -lgtest

NAME = final
OUTDIR = .build
OBJ := \
	$(OUTDIR)/heap.o \
	$(OUTDIR)/priorityqueue.o \
	$(OUTDIR)/bst.o \
	$(OUTDIR)/orderedset.o \
	$(OUTDIR)/pq_on_bst.o \

TESTS := \
	$(OUTDIR)/tests/main.o \
	$(OUTDIR)/tests/test_heap.o \
	$(OUTDIR)/tests/test_priorityqueue.o \
	$(OUTDIR)/tests/test_bst.o \
	$(OUTDIR)/tests/test_orderedset.o \
	$(OUTDIR)/tests/test_priorityqueuebst.o \

BENCH := \
		 $(OUTDIR)/bench/benchmark.o \
		 $(OUTDIR)/bench/orderedset.o \
		 $(OUTDIR)/bench/main.o \


all: test

run: $(NAME)
	./$(NAME)

$(OUTDIR)/%.o: src/%.cpp
	@mkdir -p $(OUTDIR)
	$(CXX) -c $(CXXFLAGS) -o $@ $< $(INCLUDES)

$(OUTDIR)/tests/%.o: tests/%.cpp
	@mkdir -p $(OUTDIR)/tests
	$(CXX) -c $(CXXFLAGS) -o $@ $< $(INCLUDES)

$(OUTDIR)/bench/%.o: bench/%.cpp
	@mkdir -p $(OUTDIR)/bench
	$(CXX) -c $(CXXFLAGS) -o $@ $< $(INCLUDES)

$(NAME): $(OBJ)
	$(CXX) -o ./$@ $^ $(LDLIBS)
	strip ./$@

test: $(TESTS) $(OBJ)
	$(CXX) -o ./$@ $^ $(LDLIBS) $(TESTLDLIBS)
	strip ./$@
	./test

valgrind_tests: test
	valgrind --leak-check=full ./test

bench: $(OBJ) $(BENCH)
	$(CXX) -o ./benchmark $^ $(LDLIBS) $(TESTLDLIBS)
	strip ./benchmark
	./benchmark

valgrind_bench: bench
	valgrind --leak-check=full ./benchmark

clean:
	rm -rf $(OUTDIR) $(NAME) test
