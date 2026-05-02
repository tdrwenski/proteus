# Lesson 02 — Proteus C++ frontend

This lesson uses Proteus's `CppJitModule` to JIT-compile a tiny C++
function at runtime and then call it through a typed function handle.

`CppJitModule` takes a target ("host" for CPU) and a string of C++
source. Proteus compiles it through LLVM, caches the result, and
hands you back callable functions.

## Build and run

From the project's `build/` directory inside the container:

```bash
make 02_proteus
./bin/02_proteus
```

Expect output like:

```
square(7) = 49
```

## Task

Find the `// TODO` comment in `02_proteus.cpp` and:

1. Add an `extern "C" int cube(int x)` function inside the JIT source
   string.
2. Fetch a handle for it with
   `CJM.getFunction<int(int)>("cube")`.
3. Call `.run(...)` on that handle and print the result.

Re-build and re-run to confirm Proteus compiled the new function and
the call returns the expected value.
