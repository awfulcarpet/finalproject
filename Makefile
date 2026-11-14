.POSIX:
.SUFFIXES:

WARNINGS = -Werror -Wall -Wextra -Wpedantic
CXXFLAGS = -std=c++23 $(WARNINGS)
LDLIBS = 
TESTLDLIBS = -lgtest

NAME = final
OUTDIR = .build
OBJ := $(wildcard src/*.cpp)
TESTS := $(wildcard tests/*.cpp)

all: $(NAME)

run: $(NAME)
	./$(NAME)

$(OUTDIR)/%.o: src/%.cpp
	@mkdir -p $(OUTDIR)
	$(CXX) -c $(CXXFLAGS) -o $@ $<

$(OUTDIR)/tests/%.o: tests/%.cpp
	@mkdir -p $(OUTDIR)/tests
	$(CXX) -c $(CXXFLAGS) -o $@ $<

$(NAME): $(OBJ)
	$(CXX) -o ./$@ $^ $(LDLIBS)
	strip ./$@

test: $(TESTS)
	$(CXX) -o ./$@ $^ $(LDLIBS) $(TESTLDLIBS)
	strip ./$@

run_tests: test
	./$<

clean:
	rm -rf $(OUTDIR) $(NAME) test
