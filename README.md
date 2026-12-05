# Build Instructions
## Dependencies
- gmake
- googletest (gtest)
- gcc (c++23)

A shell.nix file is provided for automatic dependencies if nix is installed.


## Building
Build and run tests
```make test```
Check memory leaks
```make valgrind_tests```


Build and run Benchmarks
```make benchmark```
Check memory leaks
```make valgrind_bench```
