# minishell

A small Unix shell written in C, modelled on bash. Project from the 42 School curriculum.

## Features

- Interactive prompt with command history
- Execution of programs found through `PATH`, or by relative or absolute path
- Pipes (`|`) between any number of commands
- Redirections: `<`, `>`, `>>` and heredoc (`<<`)
- Single and double quotes
- Environment variable expansion, including `$?` for the last exit status
- Signal handling as in bash: `Ctrl-C`, `Ctrl-D`, `Ctrl-\`
- Built-in commands: `echo` (with `-n`), `cd`, `pwd`, `export`, `unset`, `env`, `exit`

## Build and run

Requires a C compiler, `make` and the GNU readline library.

```bash
# Debian / Ubuntu
sudo apt install build-essential libreadline-dev

make
./minishell
```

Example session:

```
minishell$ echo "hello $USER" | tr a-z A-Z > out.txt
minishell$ cat < out.txt
HELLO SAFIA
minishell$ echo $?
0
```
## Testing

The shell was tested against the community test sheet
[Minishell Map](https://docs.google.com/spreadsheets/d/1uJHQu0VPsjjBkR4hxOeCMEt3AOM1Hp_SmUzPFhAH-nA)
by @vietdu91 and @QnYosa: syntax errors, redirections, pipes, quoting, and
exit statuses, compared against bash. Memory leaks were checked with Valgrind.

## What I learned

- Writing a lexer and parser for a shell grammar: tokens, quoting rules, expansion order
- Process management with `fork`, `execve`, `wait`, and wiring pipes and file descriptors with `pipe` and `dup2`
- Signal handling in an interactive program and in its child processes
- Manual memory management across a long-running program: ownership, cleanup paths on error, and leak checks with Valgrind

## Team

Built by two people:

- **Safia Aouragh** ([@safiaah](https://github.com/safiaah))
- **Zakaria Azarkan** ([@Deslords](https://github.com/Deslords))