# tul Documentation

Reference documentation for Timur's Utility Library. Each module has its own page, and the folder layout mirrors `include/tul/`.

## Modules

| Module | Header | Purpose |
| --- | --- | --- |
| [ErrorOps](ErrorOps.md) | `tul/ErrorOps.hpp` | Console printing, ANSI formatting constants, alert and fatal error dialogs |
| [FileOps](FileOps.md) | `tul/FileOps.hpp` | Reading files into strings |
| [StringOps](StringOps.md) | `tul/StringOps.hpp` | String splitting, hashing, and JSON-based localization |
| [CliOps](CliOps.md) | `tul/CliOps.hpp` | Command line argument lookup and preset files |
| [Config/INIOps](Config/INIOps.md) | `tul/Config/INIOps.hpp` | `.ini` config file reader with typed accessors |

## Getting started

### Requirements

- A C++17 compiler
- CMake 3.15 or newer

### Adding tul to a CMake project

tul builds as a static library. Add it as a subdirectory and link against the `tul` target:

```cmake
add_subdirectory(external/tul)
target_link_libraries(my_app PRIVATE tul)
```

The `include/` directory is exported as a public include path, so headers are included with the `tul/` prefix:

```cpp
#include "tul/ErrorOps.hpp"
#include "tul/CliOps.hpp"
```

### Namespace

Every function, class, and constant lives in the `tul` namespace.

## Third-party code

`StringOps` depends on [nlohmann/json](https://github.com/nlohmann/json), bundled at `include/thirdparty/json.hpp`. See `THIRD_PARTY_NOTICES.txt` for its license.
