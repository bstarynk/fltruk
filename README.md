# fltruk
experimental software above FLTK (editor and code generator)

The functions called thru macros have their name ending with `fltruk`

The public functions (usable in generated C code) starts with `fltruk`

The ELF executable goes into your `$HOME/bin/` directory, which is
expected to exist and to be near the beginning of your `$PATH`

The [libgccjit](https://gcc.gnu.org/onlinedocs/jit) is used.

The directory `generated/` should contain *generated* C code, with the exception of
`generated/README.md` and `generated/_pseudo_.c` (to test build scripts)
and `generated/_pseudobis_.cflags`

See also [refpersys.org](http://refpersys.org/)

## main author
Basile STARYNKEVITCH, <basile@starynkevitch.net>
8 rue de la Faïencerie,
92340 Bourg-la-Reine,
France
