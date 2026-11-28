# Contributing

## Building and testing

The project needs CMake 3.15 or later and a C++ compiler (continuous integration uses GCC and Clang on Linux and MSVC on Windows).
Every simulator, the CLI and the tests are off by default and switched on with the `BUILD_*` options. External dependencies are
downloaded by CMake (`FetchContent`). The visualizer additionally needs OpenGL (`libglu1-mesa-dev` on Debian and Ubuntu).

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTS=ON -DBUILD_CLI=ON -DBUILD_FAST_SIMULATOR=ON -DBUILD_DETAILED_SIMULATOR=ON \
  -DBUILD_LATTICE_SIMULATOR=ON -DBUILD_CONE_SIMULATOR=ON -DBUILD_FORMULA_SIMULATOR=ON
cmake --build build --parallel
(cd build && ctest --output-on-failure)
```

Continuous integration builds every simulator and the CLI in Release mode with compiler warnings (`-DENABLE_WARNINGS=ON`: `-Wall -Wextra
-Wpedantic`, `/W4` with MSVC, for the project's own code only) and runs the tests in Debug mode, with coverage on Linux.

## Commits and pull requests

* Keep `master` linear: rebase onto `master` instead of merging it into a branch.
* Write each commit message as one imperative line that says what the commit does, for example
  `Stop the CLI when the simulator rejects a drop`.
* Add or update tests with every change of behavior.

## Releases

Version numbers and the release steps are described in [RELEASING.md](RELEASING.md).
