json-parser
===========

Purpose
-------

This project is a small command-line JSON parser and interactive REPL that reads a JSON file, builds an in-memory AST, and lets you explore and query the data using a compact query language. It bootstraps by loading a JSON file passed on the command line, tokenizing and parsing it, then starts a `json>` prompt with autocomplete support. Query results are printed to stdout.

Usage
-----

```bash
./json_parser path/to/file.json
```

At the `json>` prompt, type `exit` to quit.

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

- `[0].name` — print the `name` field of the first element (if the root is an array).
- `[*].id` — print the `id` of every object in the root array.
- `[0]["meta"].version` — access a nested property using a string key.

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

- Autocomplete suggestions are provided in the REPL (powered by `replxx`) and use the parsed AST to suggest valid field names and tokens.
- A multi-stage `Dockerfile` is included for containerized builds and runs.
