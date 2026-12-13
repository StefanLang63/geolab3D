# geolab3D
Toolbox for algorithms around 2D and 3D geometric objects.

## Status (November 2026)

Reviving this project. The notes below are from 2020 and stay as they are.

The next step is the engineering base rather than features: a cross-platform build and test
scaffold, [cpp-clang-poc](https://github.com/StefanLang63/cpp-clang-poc), covering CMake presets
for Linux and Windows, clang-tidy, AddressSanitizer, GoogleTest and llvm-cov code coverage. Qt is
the intended GUI layer once that base is stable.

## Build and verification

The engineering base mirrors [cpp-clang-poc](https://github.com/StefanLang63/cpp-clang-poc):
CMake presets for Linux and Windows, GoogleTest through `ctest`, clang-tidy, AddressSanitizer and
llvm-cov coverage. Geometry code is deliberately absent until this base is proven.

### Presets

`CMakePresets.json` selects the platform automatically via `hostSystemName`:

- `linux-debug` / `linux-release` / `linux-asan` / `linux-coverage`
- `windows-debug` / `windows-release` / `windows-asan` / `windows-coverage`

### Configure, build, test

```
cmake --preset linux-debug
cmake --build --preset linux-debug
ctest --test-dir build/linux-debug --output-on-failure
```

A fresh checkout must fill the GoogleTest submodule once first — `git clone --recursive <repo-url>`,
or `git submodule update --init --recursive` in an already cloned checkout. Without it
`third_party/googletest` is empty and the configure fails at `add_subdirectory`.

### clang-tidy

The repo-root `.clang-tidy` enables the `bugprone`, `cert`, `clang-analyzer`, `cppcoreguidelines`,
`modernize`, `performance`, `portability` and `readability` check groups.
`clangd` reads it live in the editor (it needs `compile_commands.json`, generated on every configure).
From the terminal: `clang-tidy -p build/linux-debug src/main.cpp`, or `run-clang-tidy -p build/linux-debug`
for the whole project. `third_party/.clang-tidy` (`Checks: '-*'`) keeps third-party code out of the run.

### AddressSanitizer

Select a `*-asan` preset, build, then run the executable or the tests as usual — a memory error prints
an ASan report with a stack trace. On Windows the `windows-asan` preset selects a release CRT and stages
the ASan runtime DLL next to each executable; on Linux `-fsanitize=address` needs neither.

### Code coverage

```
cmake --build --preset linux-coverage --target coverage
```

Runs the test executable with source-based instrumentation
(`-fprofile-instr-generate -fcoverage-mapping`), merges with `llvm-profdata`, prints a summary table and
writes an HTML report to `build/linux-coverage/coverage/html/index.html`. Only our own targets are
instrumented, so GoogleTest's own sources never clutter the report. Implemented as the portable
`cmake -P` script `cmake/GenerateCoverageReport.cmake`, so the same command works on Windows unchanged.

### Offline / air-gapped transfer (e.g. via USB stick)

GoogleTest is pinned to one upstream commit — tag `v1.17.0` = `52eb8108c5bdec04579160ae17225d66034bd723` —
recorded as the submodule gitlink in this repository's tree, so a fresh setup is bit-exact reproducible
and the network is needed exactly once, when the submodule is fetched. There is deliberately no
`FetchContent(GIT_TAG=...)`: it would need network on every fresh configure.

After copying onto a machine with no prior CMake cache:

```
rm -rf build
find . -exec touch {} \;   # reset timestamps — USB copies can leave skewed mtimes,
                            # which makes ninja loop with "manifest still dirty after 100 tries"
```

If the submodule's `.git` file was not copied along, `git status` labels the submodule "not initialized"
— a cosmetic notice only; the build itself is unaffected.

## Purpose

In the broadest sense, every function in this toolbox takes geometric objects as input, and produces geometric objects as result. Dependend on the function, additional input parameters may be necessary, such as tolerance values.

Geometric objects in the context of this project are parametric one- or two-dimensional manifolds embedded in 2-Space or
3-Space, i. e. 2D and 3D parametric curves and surfaces.

All functions produce (a) parametric geometric object(s) as output which represent(s) all points that are part of the solution.
If such (a) geometric object(s) cannot be computed directly, the result may instead provide a functor that allows the evaluation
of any point within the valid parameter range of the result set (and if the parametric range cannot be computed exactly, a functor
is provided for that as well). Such functors may be approximated with splines on demand, using machine precision as tolerance value.

The calculations should stay absolutely precise (within machine limits) up to the point where we need an actual result, at which
point all functors (if any) are evaluated. Postponing this evaluation should help to improve optimization and parallelization efforts.

Use of implicit objects: An alternative to representing a geometric option are implicit representations, i. e. a set of points that
is characterized by fulfilling a specific equation. E. g. distance(X,M)==r specifies all points X on a spherical surface with a
radius of r around the point M. It's unclear whether or under which circumstances such representations might be used or even be
superior to using an equivalent parametric representation.


## Examples of functions

  * construction of basic 2D and 3D geometric objects
  * definition of Bezier and NURBS spline curves and surfaces
  * trimming and untrimming of curves and surfaces
  * merging of joined curves and surfaces
  * analysis of object properties such as continuity, curvature, or being of a specific geometric type
  * distance, nearest points, and intersections of two geometric objects.


## Advanced topics

### Healing functions
a toolbox of algorithms to analyze a set of geometric objects for assumed properties, and fix those geometries
as needed.

### Geometric solver
a toolbox of algorithms stored in a an expert system together with processing statistics such as time complexity.
The purpose of this solver is to find suitable combinations of stored algorithms to find the result set for a specific operation,
and select the best candidate regarding complexity and other processing statistics automatically.

### Processing factory
a process that analyses a given set of processing orders for their potential to be processed in parallel on the
CPU or GPU. Also responsible for providing visual feedback on the current state of processing and pointing out bottlenecks.

