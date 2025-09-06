# Aliases

Convenient tool to make aliases on Windows

## Setup

1. Create a folder called `Aliases` ;
2. Compile the source into the folder and name the executable `defalias` ;
3. Add `Aliases` to the environnement variables (path).

## HowTo

### Define a new alias

```bash
$ defalias <alias-name> <path-to-exe>
```

Example:
```bash
$ defalias make "mingw32-make.exe"
```
