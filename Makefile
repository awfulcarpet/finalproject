.POSIX:
.SUFFIXES:

WARNINGS = -Werror -Wall -Wextra -Wpedantic
CXXFLAGS = -std=c++23 $(WARNINGS)
LDLIBS = 
INCLUDES = -I./include/
TESTLDLIBS = -lgtest

NAME = final
OUTDIR = .build
OBJ := \
	$(OUTDIR)/heap.o \
	$(OUTDIR)/priorityqueue.o \

TESTS := \
	$(OUTDIR)/tests/main.o \
	$(OUTDIR)/tests/test_heap.o \
	$(OUTDIR)/tests/test_priorityqueue.o \

all: $(NAME)

run: $(NAME)
	./$(NAME)

$(OUTDIR)/%.o: src/%.cpp
	@mkdir -p $(OUTDIR)
	$(CXX) -c $(CXXFLAGS) -o $@ $< $(INCLUDES)

$(OUTDIR)/tests/%.o: tests/%.cpp
	@mkdir -p $(OUTDIR)/tests
	$(CXX) -c $(CXXFLAGS) -o $@ $< $(INCLUDES)

$(NAME): $(OBJ)
	$(CXX) -o ./$@ $^ $(LDLIBS)
	strip ./$@

test: $(TESTS) $(OBJ)
	$(CXX) -o ./$@ $^ $(LDLIBS) $(TESTLDLIBS)
	strip ./$@

run_tests: test
	./$<

clean:
	rm -rf $(OUTDIR) $(NAME) test
