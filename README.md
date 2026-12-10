# cal

A minimal terminal calendar written in C.

```
   December 2026
Su Mo Tu We Th Fr Sa
       1  2  3  4  5
 6  7  8  9 10 11 12
13 14 15 16 17 18 19
20 21 22 23 24 25 26
27 28 29 30 31
```

## Install

You need `git`, `make` and a C compiler (such as gcc or clang).

```
git clone https://github.com/byanurag/cal.git
cd cal
make install
```

Then type `cal`.

This installs to `~/.local/bin`. If typing `cal` still opens your system's
calendar, add this line to `~/.bashrc` (or `~/.zshrc`) and open a new terminal:

```
export PATH="$HOME/.local/bin:$PATH"
```

To install for every user instead:

```
sudo make install PREFIX=/usr/local
```

No `make`? Build and run it with just gcc:

```
gcc -o cal cal.c
./cal
```

To remove it, run `make uninstall` (with the same `PREFIX`, if you set one).

## Use

| Command | Shows |
|---|---|
| `cal` | this month, with today highlighted |
| `cal 3` | March of this year |
| `cal 3 2027` | March 2027 |
| `cal date` | today's date |
| `cal help` | the list of commands |
