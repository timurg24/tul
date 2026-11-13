# CliOps

```cpp
#include "tul/CliOps.hpp"
```

A simple interface for reading command line arguments. Call `SetupArguments` once at the start of `main`. Every other function reads from the arguments it stores.

```cpp
int main(int argc, char** argv) {
    tul::SetupArguments(argc, argv);

    if (tul::CheckArgument("--verbose") != -1) {
        tul::Print({"Verbose mode on", tul::NEWLINE});
    }

    std::string language = tul::GetValue("language");  // from --language=english
}
```

## Functions

### `SetupArguments`

```cpp
void SetupArguments(int argc, char** argv);
```

Copies `argv` into `tul::globalArgs`. Index `0` is the program name, as usual.

If a `--preset=<file>` argument is present, the file is read and each line is appended to the argument list as a separate argument. This lets you keep long option sets in a text file:

```text
--language=english
--verbose
--width=1280
```

```sh
./my_app --preset=launch.txt
```

Notes on presets:

- Preset arguments are appended **after** the real command line arguments. Because `GetValue` returns the first match, a value given directly on the command line takes priority over the same key in the preset.
- Each line becomes one argument as written. Spaces are not split, and blank lines become empty arguments.
- A missing preset file is silently ignored. It adds a single empty argument.
- Presets are not recursive. A `--preset=` line inside a preset file is not loaded.

### `CheckArgument`

```cpp
int CheckArgument(const std::string& name);
```

Looks for an argument that exactly equals `name`.

**Returns:** the index of the first match, or `-1` if it is not present.

```cpp
int i = tul::CheckArgument("--output");
if (i != -1) {
    std::string outFile = tul::GetArgument(i + 1);  // ./app --output result.txt
}
```

### `GetArgument`

```cpp
std::string GetArgument(int index);
```

Returns the argument at `index`.

**Throws** `std::out_of_range` if `index` is negative or past the end of the argument list.

### `GetValue`

```cpp
std::string GetValue(const std::string& key);
```

Finds an argument of the form `--key=value` and returns `value`. Pass the key without the leading `--`.

**Returns:** the value of the first matching argument, or `""` if none is found. A present-but-empty value (`--key=`) also returns `""`.

```cpp
// ./app --language=english --scale=2
tul::GetValue("language");  // "english"
tul::GetValue("scale");     // "2"
tul::GetValue("missing");   // ""
```

## Global state

| Variable | Type | Contents |
| --- | --- | --- |
| `tul::globalArgs` | `std::vector<std::string>` | All arguments, including any loaded from a preset |
