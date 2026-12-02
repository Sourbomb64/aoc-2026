# Advent of Code 2026 on the N64

alot to add in this readme so I'll put in a 

TODO: more docs, and thing

require libdargon and C unity for test


## Run

build day for n64
```bash
make dayXX
```
build day for n64 w/ debug
```bash
make dayXX DEBUG=1
```
## Test
Tests run localy system using 
C unity framework.

> Note that there is a AOC_DEBUG in the make that is always 
> true when running local this allows you to add a debug
> data to the day's result so we can test it and see.
> but there is a way you can have the debug show up on
> the n64 screen just need to run DEBUG=1

install unity (small c lib)
```bash
make install-unity
```

run tests
```bash
make tests
```

ram check - are you less then 4MB?
```bash
make ram-check
```
## LSP

Using: clang
build lsp compile config 
```bash
./scripts/gen-compile-commands.sh
```
