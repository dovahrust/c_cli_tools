# cli_tools

Learning project: rebuilding Unix CLI tools in C from scratch.

## Tools

- `cp/` — copy a file
- `head/` — print the first 5 lines of a file
- `ls/`
- `pwd/`

## Build

```sh
make            # builds every tool
make <tool>     # build one tool, e.g. make cp
make clean      # removes bins/