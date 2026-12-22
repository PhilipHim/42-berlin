*This project has been created as part of the 42 curriculum by jhimmero.*

# ft_printf

## Description

The goal of this project is to recreate a simplified version of the original `printf` function from the C standard library.

The project focuses on understanding:

* variadic functions
* formatted output
* low level writing with `write`
* recursion
* hexadecimal conversion
* memory and type handling in C

The function parses a format string and prints different types depending on the conversion specifier used.

Supported conversions:

* `%c`
* `%s`
* `%d`
* `%i`
* `%u`
* `%x`
* `%X`
* `%p`
* `%%`

The project was written in C and follows the 42 Norm.

---

# Instructions

## Compilation

Compile the project using:

```bash
make
```

This creates the library:

```bash
libftprintf.a
```

---

## Usage

Example:

```c
#include "ft_printf.h"

int main(void)
{
	ft_printf("Hello %s %d\n", "World", 42);
	return (0);
}
```

Compile with:

```bash
cc main.c libftprintf.a
```

Run:

```bash
./a.out
```

---

# Algorithm and Data Structure Explanation

The main algorithm of the project is based on parsing the format string character by character.

The function loops through the string until it encounters a `%` character.

If the current character is not `%`, it is directly written to standard output using `write`.

If `%` is found, the next character is interpreted as a conversion specifier and passed to a helper function that handles the corresponding type.

The implementation uses:

* recursion for number printing
* helper functions for modularity
* variadic arguments with `va_list`
* pointer traversal through the format string

For integer printing, recursion is used to print digits from left to right.

For hexadecimal conversions and pointer addresses, numbers are converted using base 16 logic.

No advanced data structures were required for this project since the parsing is done linearly through the format string.

---

# Resources

## Documentation and References

* https://42-cursus.gitbook.io/guide/1-rank-01/ft_printf
* https://linux.die.net/man/3/printf
* https://www.geeksforgeeks.org/c/printf-in-c/
* https://man7.org/linux/man-pages/man3/stdarg.3.html
* https://en.cppreference.com/w/c/variadic
* https://en.cppreference.com/w/c/types/integer

## AI Usage

AI was mainly used to:

Help identify bugs, review edge cases and to better understand variadic functions and some implementation details

The project logic and implementation were written and understood manually.
