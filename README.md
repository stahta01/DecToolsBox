# DecToolsBox

DecToolsBox is a small, header-first C++ utility collection. It contains reusable helpers for random values, bounded numbers, range lookup, ordered containers, simple logging, singleton access, and lightweight rule checking.

The project currently has no build system or packaged release flow. It is best treated as a source-level toolbox that can be included directly in another C++ project.

## Requirements

- C++20 or newer
- Standard C++ library
- An include path that exposes this repository as `DecToolsBox`

Several headers use C++20 features such as concepts, `std::map::contains`, and `std::source_location`.

## Project Layout

```text
abstract/
  singleton.h          Generic singleton helper.

container/
  ordered_list.h       Pointer-based ordered list with forward/reverse iteration.
  ordered_map.h        Map-like storage that preserves insertion order.

core/
  condition.hpp        Rule aggregation with required and alternative rule groups.
  cycle_vector.h       Circular vector traversal helper.
  limited_numeric.h    Numeric wrapper that clamps arithmetic to a fixed range.
  one_way_bool.h       Boolean wrapper that resets after boolean conversion.
  random_code.h        Random alphanumeric code wrapper.
  random_num.h         Uniform and normal random integer wrappers.
  range.h              Inclusive numeric range helper.
  range_map.h          Integer range-to-value lookup structure.
  roman_numeral.h      Integer-to-Roman-numeral conversion.
  weight_option.h      Threshold-based option lookup built on range mapping.

debug/
  messenger.h          Console messenger and logging macros.

server/
  random_server.h      Cached random generator service.
```

## Using the Headers

Place this repository where your compiler can include it as `DecToolsBox`, then compile your project with C++20 enabled.

Example directory shape:

```text
your-project/
  external/
    DecToolsBox/
      core/
      debug/
      container/
      ...
  src/
    main.cpp
```

Example compile command:

```bash
g++ -std=c++20 -I external src/main.cpp -o app
```

Example include:

```cpp
#include <DecToolsBox/core/range.h>
#include <DecToolsBox/debug/messenger.h>

int main() {
    Range<int> hp_range{0, 100};
    int hp = hp_range.clamp(125);

    DEBUG_MSG("Clamped HP: " << hp);
    return 0;
}
```

## Main Utilities

### Core

- `Range<T>` stores an inclusive numeric range and supports `is_in_range()` and `clamp()`.
- `RangeMap<T>` maps integer intervals to values and supports cached lookup.
- `WeightOption<T>` registers threshold-based options and resolves an option from an integer query.
- `LimitedNumeric<T>` stores a value with minimum and maximum bounds, clamping arithmetic operations.
- `OneWayBool` behaves like a one-shot flag: converting it to `bool` returns the current value and then resets it to `false`.
- `CycleVector<T>` stores values and advances through them in circular order.
- `Condition` and `BaseRule` provide a small rule-composition system with required rules and alternative groups.
- `int_to_roman()` converts an integer to a Roman numeral string.

### Random

- `RandomServer` is a singleton-backed service for uniform integers, normal-distribution numbers, random uppercase letters, digits, and random codes.
- `RandomNumUniform`, `RandomNumNormal`, and `RandomCode` are small value wrappers around `RandomServer`.

### Containers

- `OrderedMap<KT, VT>` combines key lookup with insertion-order iteration.
- `OrderedList<T>` stores pointers and supports moving items to the front, back, or a position relative to another item.

### Debugging

`debug/messenger.h` provides colored console output and convenience macros:

```cpp
DEBUG_MSG("Debug value: " << 42);
INFO_MSG("Application started");
ERROR_MSG("Something failed");
SUCCESS_MSG("Operation completed");
```

Additional callback actions can be attached to each messenger with:

```cpp
DEBUG_BIND_ACTION([](std::string line) {
    // Forward the formatted message somewhere else.
});
```

## Current Notes

This repository appears to be in an early, header-only utility-library state. Before using it as a production dependency, review these areas:

- There is currently no `CMakeLists.txt`, package manifest, test suite, or examples directory.
- Some include paths appear to be legacy paths, such as references to `DecVariant` in `core/weight_option.h`.
- `server/random_server.h` currently includes `DecToolsBox/abstract./singleton.h`, which looks like it should be `DecToolsBox/abstract/singleton.h`.
- Some APIs mutate in-place where a reader might expect value-returning arithmetic, especially in `LimitedNumeric<T>`.
- Several classes are globally scoped, while some helpers use `DecToolsBox` or `DecVar` namespaces. A future cleanup could make namespace usage consistent.

## Suggested Next Steps

- Add a small examples directory for each major module.
- Add a build configuration, such as CMake, for smoke tests and installation.
- Add unit tests for boundary behavior in `RangeMap`, `LimitedNumeric`, `OrderedList`, and `Condition`.
- Normalize include paths and namespace usage.
- Document ownership expectations for pointer-based containers such as `OrderedList<T>`.
