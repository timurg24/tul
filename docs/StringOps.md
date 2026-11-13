# StringOps

```cpp
#include "tul/StringOps.hpp"
```

String utilities and a small JSON-based localization system. This header pulls in the bundled nlohmann/json library and exposes it as `tul::json`.

## String functions

### `SplitString`

```cpp
std::vector<std::string> SplitString(const std::string& source, char delimeter);
```

Splits `source` on every occurrence of `delimeter`.

| Parameter | Description |
| --- | --- |
| `source` | String to split |
| `delimeter` | Single character to split on |

**Returns:** the pieces in order. Empty pieces are kept, so the result always has (number of delimiters + 1) elements.

```cpp
tul::SplitString("a,b,,c", ',');  // {"a", "b", "", "c"}
tul::SplitString("abc", ',');     // {"abc"}
tul::SplitString("", ',');        // {""}
tul::SplitString("a,", ',');      // {"a", ""}
```

### `HashString`

```cpp
uint32_t HashString(const std::string& string);
```

Computes the 32-bit [FNV-1a](https://en.wikipedia.org/wiki/Fowler%E2%80%93Noll%E2%80%93Vo_hash_function) hash of `string`. The result is deterministic across platforms and runs, which makes it suitable for IDs and lookup keys. It is **not** a cryptographic hash.

```cpp
uint32_t id = tul::HashString("player.health");
```

## Localization

Localization data is a JSON object where each top-level key is a locale identifier and each value is an object of string keys to translated text. See [`examples/locale.json`](../examples/locale.json):

```json
{
    "en-US": {
        "app.title": "My App",
        "menu.start": "Start"
    },
    "ru-RU": {
        "app.title": "Мое приложение",
        "menu.start": "Начать"
    }
}
```

Typical use:

```cpp
tul::SetLocalizationData("locale.json");
tul::SetLocale("en-US");
std::string title = tul::GetLocaleString("app.title");  // "My App"
```

### `SetLocalizationData`

```cpp
void SetLocalizationData(const std::filesystem::path& path);
```

Loads and parses the localization JSON file at `path`, replacing any previously loaded data. Call `SetLocale` afterwards to select a locale.

**Throws** `std::runtime_error` if the file is not valid JSON or its root is not a JSON object. A missing file is reported as a parse error, since `ReadFile` returns an empty string.

### `SetLocale`

```cpp
void SetLocale(const std::string& locale);
```

Selects the active locale, such as `"en-US"` or `"ru-RU"`.

**Throws** `std::runtime_error` if the loaded data has no entry for `locale`.

### `GetLocaleString`

```cpp
std::string GetLocaleString(const std::string& key);
```

Returns the text for `key` in the active locale.

**Throws** `std::runtime_error` if the active locale does not contain `key`, and a `json` type error if the value is not a string.

## Global state

The localization system stores its state in globals. They are exposed for advanced use, but normally you should only go through the functions above.

| Variable | Type | Contents |
| --- | --- | --- |
| `tul::localizationFile` | `tul::json` | All loaded locales |
| `tul::currentLocale` | `std::string` | Identifier of the active locale (`""` until `SetLocale` is called) |
| `tul::localeObject` | `tul::json` | The active locale's key/value object |

This state is not thread-safe. Load data and set the locale before reading strings from multiple threads.
