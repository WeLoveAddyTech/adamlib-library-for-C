# AdamLib -- Build & Compilation Guide

This document explains how to build AdamLib, compile its examples and
tests, and link it from another C project.

**Target environment:** Windows with GCC from MSYS2 UCRT64.

## 1. Project structure

``` text
AdamLib/
├── build/
│   ├── adamlib.o
│   └── libadamlib.a
├── examples/
│   └── main.c
├── include/
│   └── adamlib.h
├── src/
│   └── adamlib.c
├── tests/
│   └── test_input.c
└── Makefile
```

The `build/` directory contains generated files. The other directories
contain the library's headers, source code, examples, and tests.

## 2. Open a terminal

Open an MSYS2 UCRT64 terminal (or a PowerShell terminal where the MSYS2
UCRT64 tools are available).

Move to the AdamLib root directory:

``` powershell
cd "C:\Users\Utente\Desktop\UNIVERSITA\C\Libraries\AdamLib"
```

Check that GCC is available:

``` bash
gcc --version
```

The path above is an example; replace it if AdamLib is stored elsewhere.

## 3. Build the static library manually

Run these commands from the AdamLib root directory.

### Compile the source file

``` bash
gcc -Wall -Wextra -Iinclude -c src/adamlib.c -o build/adamlib.o
```

This creates the object file:

``` text
build/adamlib.o
```

### Create the static library

``` bash
ar rcs build/libadamlib.a build/adamlib.o
```

This creates:

``` text
build/libadamlib.a
```

The static library is now ready to be linked into programs.

## 4. Compile and run the example

From the AdamLib root directory, compile the example:

``` bash
gcc -Wall -Wextra examples/main.c -Iinclude -Lbuild -ladamlib -o build/example.exe
```

Run it in PowerShell:

``` powershell
.\build\example.exe
```

## 5. Compile and run the input test

Compile the test program:

``` bash
gcc -Wall -Wextra tests/test_input.c -Iinclude -Lbuild -ladamlib -o build/test_input.exe
```

Run it in PowerShell:

``` powershell
.\build\test_input.exe
```

The current input test is interactive: it asks the user to enter values
and displays the values returned by the input functions. It is a basic
usage check, not a fully automated test suite.

## 6. Use AdamLib from another project

For example, arrange the directories like this:

``` text
Projects/
├── AdamLib/
└── MyProject/
    └── main.c
```

In `MyProject/main.c`, include the public header:

``` c
#include <stdio.h>
#include <stdlib.h>
#include <adamlib.h>

int main(void)
{
    char *name = get_text("Enter name: ");

    if (name == NULL)
    {
        return 1;
    }

    printf("Hello, %s!\n", name);

    free(name);
    return 0;
}
```

From the `MyProject/` directory, compile and link the program:

``` bash
gcc main.c -I../AdamLib/include -L../AdamLib/build -ladamlib -o program.exe
```

Run it in PowerShell:

``` powershell
.\program.exe
```

The options mean:

  -----------------------------------------------------------------------
  Option                              Purpose
  ----------------------------------- -----------------------------------
  `-I../AdamLib/include`              Adds AdamLib's header directory to
                                      the include search path.

  `-L../AdamLib/build`                Adds AdamLib's library directory to
                                      the linker search path.

  `-ladamlib`                         Links `libadamlib.a` (`-l` omits
                                      the `lib` prefix and `.a` suffix).

  `-o program.exe`                    Names the output executable.
  -----------------------------------------------------------------------

The `#include <adamlib.h>` line does not locate or link the compiled
library by itself. The `-I` and `-L` options provide those paths.

## 7. Rebuild after changing the library

Whenever you change `src/adamlib.c`, rebuild the object file and static
library:

``` bash
gcc -Wall -Wextra -Iinclude -c src/adamlib.c -o build/adamlib.o
ar rcs build/libadamlib.a build/adamlib.o
```

Then recompile any example or program that links against the updated
library.

If you add a public function, also add its declaration to
`include/adamlib.h`.

## 8. Use the Makefile

Run these commands from the AdamLib root directory, in an environment
where `make` is installed and available.

  -----------------------------------------------------------------------
  Command                             Action
  ----------------------------------- -----------------------------------
  `make`                              Builds the static library.

  `make example`                      Builds the example executable.

  `make test`                         Builds the input test executable.

  `make clean`                        Deletes generated object files,
                                      static libraries, and executables
                                      in `build/`.
  -----------------------------------------------------------------------

After running `make clean`, the generated files are removed. Recreate
them with:

``` bash
make
make example
make test
```

**Note:** `make clean` should not delete source files or headers. It
removes only generated build outputs matched by the `clean` rule in the
Makefile.

## 9. Release checklist

Before publishing an updated version of AdamLib:

-   [ ] Update `src/adamlib.c`.
-   [ ] Update `include/adamlib.h` if the public API changes.
-   [ ] Rebuild the static library.
-   [ ] Compile and run the example.
-   [ ] Compile and run the input test.
-   [ ] Check that the README and documentation describe the current
    API.
-   [ ] Update the library version, if versioning is in use.

## Notes

-   The commands in this guide target GCC and the MSYS2 UCRT64
    environment on Windows.
-   A static library built for one toolchain or platform is not
    automatically compatible with every other compiler or operating
    system. Users on other platforms may need to build AdamLib from
    source with their own toolchain.
-   The `get_text()` function returns dynamically allocated memory in
    the current implementation. The caller must release it with `free()`
    when it is no longer needed.
