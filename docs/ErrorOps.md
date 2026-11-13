# ErrorOps

```cpp
#include "tul/ErrorOps.hpp"
```

Console output helpers and error reporting. On Windows, alerts and fatal errors are shown as message boxes. On other platforms they are printed to the console in bold red.

## Constants

### ANSI colors and formatting

| Name | Value | Effect |
| --- | --- | --- |
| `tul::RED` | `"\033[31m"` | Red text |
| `tul::GREEN` | `"\033[32m"` | Green text |
| `tul::YELLOW` | `"\033[33m"` | Yellow text |
| `tul::BOLD` | `"\033[1m"` | Bold text |
| `tul::RESET` | `"\033[0m"` | Reset all formatting |

### Formatting characters

| Name | Value |
| --- | --- |
| `tul::RETURN` | `"\r"` |
| `tul::TAB` | `"\t"` |
| `tul::NEWLINE` | `"\n"` |

All constants are `inline constexpr const char*`, so they can be mixed directly into a message vector.

## Functions

### `Print`

```cpp
void Print(const std::vector<std::string>& message);
```

Writes each element of `message` to `std::cout` in order, with no separators and no trailing newline.

```cpp
tul::Print({tul::GREEN, "Build succeeded", tul::RESET, tul::NEWLINE});
```

### `Alert`

```cpp
void Alert(const std::vector<std::string>& message);
```

Shows a message to the user and waits for them to acknowledge it.

- **Windows:** the elements are joined and shown in a message box titled `ALERT` with an exclamation icon. The call blocks until the user clicks OK.
- **Other platforms:** the message is printed in bold red, followed by `Press Enter to continue...`. The call blocks until Enter is pressed.

```cpp
tul::Alert({"Config file not found, using defaults."});
```

> On Windows, ANSI constants inside `message` are not interpreted by the message box and will appear as raw characters. Avoid them in messages passed to `Alert` or `FatalError`.

### `FatalError`

```cpp
[[noreturn]] void FatalError(const std::vector<std::string>& message);
```

Behaves like `Alert` (message box titled `FATAL ERROR` on Windows, bold red console output elsewhere), then terminates the program with `std::exit(EXIT_FAILURE)`. It never returns.

```cpp
if (!loaded)
    tul::FatalError({"Could not load ", path.string()});
```

Because it calls `std::exit`, destructors of local (stack) objects are not run. Static objects are still destroyed.
