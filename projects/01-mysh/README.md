# mysh: A Unix Shell in C

> Week 1 · Days 6–7

A POSIX-style shell supporting pipelines, I/O redirection, background jobs and job control.

## Features
- [ ] Run commands with arguments (`fork` + `execvp` + `waitpid`)
- [ ] Built-ins: `cd`, `exit`, `pwd`
- [ ] Redirection: `<`, `>`, `>>`, `2>`
- [ ] Pipelines of any length: `a | b | c | d`
- [ ] Sequencing: `;`
- [ ] Background jobs: `&`, plus reaping finished jobs (`SIGCHLD`)
- [ ] Ctrl-C / Ctrl-Z go to the foreground job, not the shell
- [ ] Job control: `jobs`, `fg %n`, `bg %n` (process groups + `tcsetpgrp`)
- [ ] Stretch: quoting (`"a b"`), `$VAR` expansion, `&&` / `||`

## Build and Test
```bash
make          # ASan + UBSan debug build
make test     # compares output against /bin/sh
./bin/mysh
```

## Design
_Fill in: how a line flows through lexer → parser → executor. Add a diagram of the
fork/pipe/dup2 sequence for `a | b | c`._

## What I Learned
_Fill in: the bugs that taught you the most (e.g. FD leaks that hang pipelines)._
