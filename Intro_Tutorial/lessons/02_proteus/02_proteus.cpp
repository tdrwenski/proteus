//////////////////////////////////////////////////////////////////////////////
// Lesson 02 — Proteus C++ frontend: JIT-compile a function at runtime
//
// Demonstrates the CppJitModule API: build a JIT module from a C++ source
// string, fetch a typed function handle, and call it. Proteus compiles the
// source through LLVM at runtime, caches the result, and gives you back a
// callable handle.
//////////////////////////////////////////////////////////////////////////////

#include <cstdio>

#include "proteus/CppJitModule.h"

using namespace proteus;

int main()
{
    // Source code that Proteus will JIT-compile at runtime.
    const char* Code = R"cpp(
        #include <cstdio>
        extern "C" int square(int x) {
          return x * x;
        }
    )cpp";

    // Build a JIT module targeting the host (CPU).
    CppJitModule CJM{"host", Code};

    // Get a typed function handle and call it.
    auto Square = CJM.getFunction<int(int)>("square");
    int Result = Square.run(7);

    std::printf("square(7) = %d\n", Result);

    // TODO: Add a second `extern "C"` function `cube(int x)` to the JIT
    //       source above, fetch it with CJM.getFunction<int(int)>("cube"),
    //       run it on a value, and print the result.

    return 0;
}
