# 42-exam04

Prep for 42's exam rank 04. This repo collects the source files written
during preparation, plus notes on the exam structure and the recommended
order for tackling the exercises.

## Exam structure

Exam rank 04 is organized into two levels:

- **Level 1**: `ft_popen`, `picoshell`, `sandbox`
- **Level 2**: `vbc`, `argo`

The two levels are tied to two different concept families: processes, pipes
and signals for level 1; recursive-descent parsing for level 2. The level 1
exercises are the conceptual base for any related work in the
processes/pipes/signals branch, while `vbc` and `argo` are a separate pair
(parsing), independent from the rest. For the exact rules on how the levels
count toward the grade, check the official exam rules on intra, not these
notes.

## What to do in each exercise

### Level 1

- **`ft_popen`**: `int ft_popen(const char *file, char *const argv[], char type)`
  Hand-rolled reimplementation of libc's `popen()`: launches `file` with
  `execvp`, and returns an fd connected to its stdout (`type == 'r'`) or its
  stdin (`type == 'w'`). A single `fork` + a single `pipe`.

- **`picoshell`**: `int picoshell(char **cmds[])`
  Runs a pipeline of N commands (like `cmd1 | cmd2 | cmd3`), connecting the
  output of each one to the input of the next. Needs one `pipe` per
  connection and one `fork` per command; the parent closes everything and
  `wait`s on all children before returning.

- **`sandbox`**: `int sandbox(void (*f)(void), unsigned int timeout, bool verbose)`
  Runs the function `f` in an isolated child process and evaluates its
  behavior: if it's terminated/stopped by a signal, if it exits with a code
  other than 0, or if it times out, the function is "bad" (0), otherwise
  "nice" (1). Uses `fork`, `alarm`/`sigaction` for the timeout, and
  `waitpid` to collect the outcome, never leaving zombie processes behind.

### Level 2

- **`vbc`**: a program that evaluates a math expression (`+`, `*`,
  parentheses, single digits) passed as a command-line argument.
  Recursive-descent parser: `expr` (sum of `term`) → `term` (product of
  `factor`) → `factor` (a digit or `(expr)` in parentheses). Syntax errors
  must be printed in the required format, exiting with code 1.

- **`argo`**: `int argo(json *dst, FILE *stream)`, a minimal JSON parser
  (integers, strings with `\"` and `\\` escaping, maps) that builds an AST
  and prints it back identical to the input. Same pattern as `vbc`
  (recursive descent), but read character by character from a stream with
  `getc`/`ungetc`, with dynamic memory management for the AST.

## Where to start: notes on relative difficulty

**`ft_popen`**
The simplest one conceptually: a single pipe, a single fork. Good
foundation.

**`picoshell`**
Conceptually `ft_popen` chained N times: more complex to manage because of
the number of fds that need to be closed correctly (this is where most
points are lost if you leave fds open).

**`sandbox`**
The most "isolated" conceptually (no pipes, but it introduces
signals/alarm/waitpid, which you'll need for the other two under the hood
anyway).

> **Advice**: start with `ft_popen`. It's the basic building block (fork +
> pipe + dup2 + execvp), and once you've nailed it, `picoshell` is
> basically "`ft_popen` repeated in a loop" and `sandbox` only adds the
> wait/signals part, which is useful to know for both anyway.

**`vbc`**
The most "algorithmic" exercise of the list, no processes or pipes, just
parsing and recursion.

**`argo`**
Conceptually `vbc` but with a richer token set (strings, escaping,
key-value structure) and with memory management (dynamic AST) instead of
simple computation.

> **Summing up the pair**: `vbc` and `argo` are both recursive-descent
> parsers, same mental pattern, just a different grammar. If you nail
> `vbc` (simpler, only numbers/operators), `argo` becomes "`vbc` + strings
> + dynamic structs".

## Progress

- [x] `ft_popen`: implemented and tested (fd leaks, edge cases,
      nonexistent command, invalid parameters)
- [x] `picoshell`: implemented and tested (fd leaks, invalid command mid-pipeline, single command, long pipelines)
- [x] `sandbox`: alarm()+sigaction()-based timeout with a proper old-handler save/restore and an explicit non-blocking (`WNOHANG`) path for the `timeout == 0` edge case (`alarm(0)` cancels rather than fires immediately, a gap found in every public reference implementation compared). Verified with a zombie-check after every call, back-to-back calls to confirm no leftover pending alarm, and passes both the official examshell tester and the third-party martamakes/42-exam-rank-42 tester with no modifications to either
- [x] `vbc`: two implementations, tree-free (vbc.c) and AST-based (vbc_tree.c), both tested against 47 cases with zero mismatches between them and zero leaks
- [x] `argo`: minimal JSON parser (numbers, strings, maps), self-contained argo.c. Tested against 8/8 subject examples, 300+ fuzzed inputs against 5 independent public implementations with zero mismatches, zero leaks (checked with `leaks`), and passes both the official examshell tester and the third-party martamakes/42-exam-rank-42 tester with no modifications to either
