# INIOps

```cpp
#include "tul/Config/INIOps.hpp"
```

Reads `.ini` configuration files into a flat key/value map, with typed accessors.

```cpp
tul::INIFile config(std::filesystem::path("settings.ini"));

int width    = config.GetInt("width");
float volume = config.GetFloat("audio.volume");
bool muted   = config.GetBool("audio.muted");
```

## File format

```ini
; comments start with ; or #
# like this

width = 1280
height = 720

[audio]
volume = 0.8
muted = false
```

The example above produces these keys:

| Key | Value |
| --- | --- |
| `width` | `1280` |
| `height` | `720` |
| `audio.volume` | `0.8` |
| `audio.muted` | `false` |

### Parsing rules

- **Whitespace** around lines, keys, values, and section names is trimmed. `width = 1280` and `width=1280` are the same.
- **Blank lines** are ignored.
- **Comments** are lines whose first non-whitespace character is `#` or `;`. Inline comments are not supported, so `key = value ; note` stores the value `value ; note`.
- **Sections** are written as `[name]`. Keys after a section are stored as `name.key`. Keys before the first section have no prefix. A malformed header such as `[name` (no closing `]`) is ignored, and the previous section stays active.
- **Key/value lines** split on the **first** `=`, so values can contain `=` (`url = a=b` stores `a=b`).
- **Invalid lines** are skipped silently. This covers lines with no `=` and lines with an empty key (`= value`).
- **Duplicate keys**: the last one wins.
- **Line endings**: both `\n` and `\r\n` work.
- Keys are **case-sensitive**.

## `tul::INIFile`

### Constructors

```cpp
INIFile() = default;
explicit INIFile(const std::filesystem::path& path);
explicit INIFile(const std::string& contents);
```

| Constructor | Description |
| --- | --- |
| `INIFile()` | Empty config with no values |
| `INIFile(path)` | Reads and parses the file at `path`. A missing or unreadable file gives an empty config (see [`ReadFile`](../FileOps.md#readfile)). |
| `INIFile(contents)` | Parses `contents` directly as INI text |

```cpp
tul::INIFile fromDisk(std::filesystem::path("settings.ini"));
tul::INIFile fromText(std::string("width=1280\nheight=720"));
```

Both constructors take a single argument, so a bare string literal like `INIFile("settings.ini")` is ambiguous and won't compile. Wrap it in `std::filesystem::path` or `std::string` as shown.

### `HasKey`

```cpp
bool HasKey(const std::string& key) const;
```

Returns `true` if `key` exists. Use it to check optional settings before calling a `Get*` accessor, since those throw on missing keys.

```cpp
int width = config.HasKey("width") ? config.GetInt("width") : 800;
```

### `GetString`

```cpp
std::string& GetString(const std::string& key);
```

Returns a reference to the stored value for `key`. Use `section.key` for keys inside a section. Because it is a reference, you can also assign through it to change the value in memory.

**Throws** `std::out_of_range` if `key` does not exist.

### `GetInt`

```cpp
int GetInt(const std::string& key);
```

Returns the value parsed as an `int`. The whole value must be an integer. `12abc` is rejected instead of being read as `12`.

**Throws**
- `std::out_of_range` if `key` does not exist, or the number doesn't fit in an `int`.
- `std::invalid_argument` if the value is not an integer.

### `GetFloat`

```cpp
float GetFloat(const std::string& key);
```

Returns the value parsed as a `float`. The whole value must be a number. Forms like `0.8`, `-3`, and `1e-3` are accepted.

**Throws**
- `std::out_of_range` if `key` does not exist, or the number doesn't fit in a `float`.
- `std::invalid_argument` if the value is not a number.

### `GetBool`

```cpp
bool GetBool(const std::string& key);
```

Returns the value as a `bool`. Matching is case-insensitive.

| `true` | `false` |
| --- | --- |
| `true`, `yes`, `on`, `1` | `false`, `no`, `off`, `0` |

**Throws**
- `std::out_of_range` if `key` does not exist.
- `std::invalid_argument` if the value is not one of the words above.

### Error handling

The `std::invalid_argument` messages name the key and the bad value, for example:

```
INI key 'audio.volume' has value 'loud' which is not a valid float
```

That makes them easy to show to a user:

```cpp
try {
    volume = config.GetFloat("audio.volume");
} catch (const std::exception& e) {
    tul::Alert({e.what()});
}
```
