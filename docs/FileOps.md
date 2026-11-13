# FileOps

```cpp
#include "tul/FileOps.hpp"
```

File handling helpers.

## Functions

### `ReadFile`

```cpp
std::string ReadFile(const std::filesystem::path& path);
```

Reads the entire contents of the file at `path` and returns it as a string.

| Parameter | Description |
| --- | --- |
| `path` | Path to the file to read |

**Returns:** the file contents, or an empty string if the file could not be opened.

```cpp
std::string text = tul::ReadFile("data/notes.txt");
if (text.empty()) {
    tul::Alert({"notes.txt is missing or empty"});
}
```

#### Notes

- A missing file and an empty file both return `""`. If you need to tell them apart, check `std::filesystem::exists(path)` first.
- The file is opened in text mode, so on Windows `\r\n` line endings are converted to `\n`.
