# smash

A small Unix shell for Linux, written in C++11 directly on top of POSIX system calls. It runs built-in and external commands, manages background jobs, and supports pipes, output redirection, aliases and Ctrl+C.

Built by Ariel Adler ([Ari-9220](https://github.com/Ari-9220)) and Shani Koren ([shanikoren](https://github.com/shanikoren)) for the Operating Systems course at the Technion (spring 2026).

## What it can do

| Feature | Example |
|---|---|
| External commands, with `*` and `?` wildcards | `ls -l *.cpp` |
| Background and foreground jobs | `sleep 30 &`, `jobs`, `fg 1`, `kill -9 1` |
| Pipes for stdout or stderr | `cat log.txt \| wc -l`, `make \|& wc -l` |
| Output redirection | `ls > files.txt`, `pwd >> files.txt` |
| Aliases | `alias ll='ls -l'`, `unalias ll` |
| Ctrl+C | Kills the foreground command and keeps the shell running |

Other built-in commands: `chprompt`, `showpid`, `pwd`, `cd`, `unsetenv`, `sysinfo`, `du`, `whoami` and `quit [kill]`.

## How it works

- **Commands:** `SmallShell::CreateCommand` reads each line and creates the matching command object. Every command implements `execute()`.
- **Processes:** external commands run with `fork` and `exec`. Each child gets its own process group, so Ctrl+C in the terminal reaches only the shell, which then decides what to kill.
- **Jobs:** finished background jobs are collected with a non-blocking `waitpid` before each command.
- **System information:** `sysinfo`, `whoami` and `unsetenv` read `/proc` and `/etc/passwd` directly instead of calling other programs. `du` walks the directory tree with `nftw`.

## Build and run

```
make
./smash
make test
```

Requires Linux and g++.

## Limitations

- Quotes are not parsed, except when defining an alias.
- A command can have up to 200 characters and 20 arguments.
- Pipelines and redirected commands always run in the foreground, and Ctrl+C does not stop a running pipeline.
- Interactive programs that read from the terminal, such as `vim`, are not supported, because the shell does not hand terminal control to its children.

## Credits

The course staff provided the code skeleton: the class outline in `src/Commands.h`, the parsing helpers at the top of `src/Commands.cpp`, and the main loop. The commands, job control, pipes, redirection and signal handling are our implementation.
