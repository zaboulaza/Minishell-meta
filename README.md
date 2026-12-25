# Minishell

A small Bash-like shell written in C — a 42 Paris project by **nsmail** and **lchapot**.

## Features

- Interactive prompt with history (GNU Readline)
- Pipes `|` and redirections `<`, `>`, `>>`, `<<` (heredoc)
- Logical operators `&&` and `||`, with parentheses for priorities
- Single and double quotes, `$VARIABLE` and `$?` expansion
- `Ctrl-C`, `Ctrl-D` and `Ctrl-\` handled as in Bash
- Builtins: `echo` (with `-n`), `cd`, `pwd`, `export`, `unset`, `env`, `exit`

## How it works

```
input line → tokens → command list → AST → execution
```

| Folder | Role |
|---|---|
| [`parser`](parser) | Splits the line into tokens, checks the syntax, builds the command list and the AST |
| [`exec`](exec) | Walks the AST: forks, pipes, subshells, redirections, variable expansion |
| [`builtins`](builtins) | Commands that run inside the shell |
| [`signals`](signals) | Signal handling for the prompt, child processes and heredocs |
| [`src`](src) | Entry point, initialization and memory cleanup |

## Build and run

Requires a C compiler, `make` and the Readline development library (`libreadline-dev` on Debian and Ubuntu).

```bash
make
./minishell
```

```bash
(echo hello && ls) | grep h > out.txt || echo "nothing found"
```
