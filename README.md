json-parser
===========

Purpose
-------

This project is a small command-line JSON parser and interactive REPL that reads a JSON file, builds an in-memory AST, and lets you explore and query the data using a compact query language. It bootstraps by loading a JSON file passed on the command line, tokenizing and parsing it, then starts a `json>` prompt with autocomplete support. Query results are printed to stdout.

Usage
-----

Interactive REPL:

```bash
./json_parser path/to/file.json
```

One-shot query (scripting / piping):

```bash
./json_parser path/to/file.json -q 'players[0].player'
```

At the `json>` prompt, type `help` for commands or `exit` to quit.

REPL meta-commands
------------------

- `print` or `.` — dump the loaded JSON tree
- `help` — show query syntax and meta-commands
- `clear` — clear the screen
- `exit` — quit

Supported inputs
----------------

- JSON input files (UTF-8) containing objects, arrays, strings, numbers, booleans (`true`/`false`) and `null`.
- Interactive queries entered at the `json>` prompt. The query language supports:
  - Field access by name (identifiers): e.g. `name` or `.name` (dot-chaining).
  - Array indexing: `[0]` to select the first element.
  - Array wildcard: `[*]` to select all elements of an array.
  - String-key access: `["key"]` to access object properties using string literals.
  - Chaining of steps: e.g. `[0].name`, `[*].id`, or `[0]["nested"].value`.

Examples
--------

- `players[0].player` — print the first player's name (when root is an object).
- `players[*].player` — print every player name.
- `players[0]["meta"].version` — access a nested property using a string key.

Building and testing
--------------------

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build
./build/json_parser mine.json
```

Notes
-----

- Autocomplete suggests object fields, array indices, and string keys based on the loaded AST.
- A multi-stage `Dockerfile` is included for containerized builds and runs.
