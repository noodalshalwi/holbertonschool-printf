```markdown
# 0x11. C - printf

> A custom implementation of the C standard library `printf` function,
> built as part of the Holberton School low-level programming curriculum.

---

## 📖 Table of Contents

- [About the Project](#-about-the-project)
- [Supported Conversion Specifiers](#-supported-conversion-specifiers)
- [Project Structure](#-project-structure)
- [Requirements](#️-requirements)
- [Compilation](#️-compilation)
- [Usage](#-usage)
- [How It Works](#-how-it-works)
- [Testing](#-testing)
- [Flowchart](#-flowchart)
- [Authors](#-authors)
- [Acknowledgments](#-acknowledgments)

---

## 📌 About the Project

The `_printf` function is a re-implementation of the C standard library
`printf` function. It parses a format string, reads variadic arguments
through `va_list`, and writes formatted output directly to the standard
output using the `write` system call.

This project is **not** about copying `printf` line by line. It is about:

- Understanding how format strings are parsed.
- Handling variadic arguments safely and correctly.
- Managing output without relying on buffering helpers like `putchar`.
- Making justified design decisions when requirements are partial or implicit.

The implementation respects the **Betty coding style**, avoids global
variables, and limits each source file to a maximum of 5 functions.

---

## ✅ Supported Conversion Specifiers

| Specifier | Description                              | Example                          |
|-----------|------------------------------------------|----------------------------------|
| `%c`      | Prints a single character                | `_printf("%c", 'H')` → `H`       |
| `%s`      | Prints a string of characters            | `_printf("%s", "Hello")` → `Hello` |
| `%%`      | Prints a literal percent sign            | `_printf("%%")` → `%`            |
| `%d`      | Prints a signed decimal integer          | `_printf("%d", -42)` → `-42`     |
| `%i`      | Prints a signed decimal integer          | `_printf("%i", 42)` → `42`       |

> **Note:** Flag characters, field width, precision, and length modifiers
> are **not** handled in this version, in accordance with the project
> requirements.

---

## 📁 Project Structure

```
holbertonschool-printf/
├── README.md              # This file
├── main.h                 # Header file with prototypes and includes
├── _printf.c              # Main engine: parses format string & dispatches
├── write_char.c           # Helper: writes a single char to stdout
├── print_char.c           # Handler for %c
├── print_string.c         # Handler for %s
├── print_percent.c        # Handler for %%
├── print_int.c            # Handler for %d and %i
└── tests/
    └── main.c             # Local test file (not pushed to root)
```

---

## ⚙️ Requirements

| Requirement        | Value                                            |
|--------------------|--------------------------------------------------|
| OS                 | Ubuntu 20.04 LTS                                 |
| Compiler           | `gcc`                                            |
| Compilation flags  | `-Wall -Werror -Wextra -pedantic -std=gnu89`     |
| Style              | Betty (betty-style.pl & betty-doc.pl)            |
| Allowed functions  | `write`, `malloc`, `free`, `va_start`, `va_end`, `va_copy`, `va_arg` |
| Global variables   | ❌ Not allowed                                    |
| Functions per file | Max. 5                                            |
| Line endings       | All files must end with a new line               |

---

## 🛠️ Compilation

Compile all source files together:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
```

> The `-Wno-format` flag is used **only for testing**, to compare `_printf`
> output with the standard `printf` output without format-string warnings.

To compile with a test file:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c tests/main.c -o printf
./printf
```

---

## 🚀 Usage

Include the header in your C file and call `_printf` like the standard
`printf`:

```c
#include "main.h"

int main(void)
{
    int age = 30;
    char *name = "Alice";

    _printf("Hello, %s! You are %d years old.\n", name, age);
    _printf("Progress: 100%%\n");
    _printf("First letter of name: %c\n", name[0]);

    return (0);
}
```

**Output:**

```
Hello, Alice! You are 30 years old.
Progress: 100%
First letter of name: A
```

### Return Value

`_printf` returns the **number of characters printed**, excluding the
terminating null byte. It returns `-1` if:

- `format` is `NULL`.
- The format string ends with a lone `%`.
- A `write` call fails.

---

## 🧠 How It Works

### High-Level Flow

```
_printf(format, ...)
        │
        ├──► Validate format (NULL check)
        │
        ├──► va_start(args, format)
        │
        ├──► Loop over each character in `format`:
        │       │
        │       ├── Not '%'  ──► write_char(c) ──► count++
        │       │
        │       └── '%'      ──► read next char
        │                        │
        │                        └── dispatch to handler:
        │                              'c' → print_char
        │                              's' → print_string
        │                              '%' → print_percent
        │                              'd'/'i' → print_int
        │                              else → print '%' + char
        │
        ├──► va_end(args)
        │
        └──► return count (or -1 on error)
```

### Design Decisions

| Decision | Rationale |
|----------|-----------|
| Using `va_list *` in handlers | Allows each handler to advance the shared `va_list` correctly. |
| `print_spec` as a static dispatcher | Keeps `_printf` short (< 40 lines) and Betty-compliant. |
| Handling `INT_MIN` with `long` | Prevents overflow when negating the minimum signed integer. |
| Printing `(null)` for `%s` with `NULL` | Matches glibc behavior, per the "do the same as printf" rule. |
| Returning `-1` on trailing `%` | Signals an incomplete format specification. |
| Printing `%` + unknown char for unknown specifiers | Safe, predictable fallback when behavior is undefined by the spec. |
| No `malloc` usage | Not needed since output is streamed character by character. |

---

## 🧪 Testing

A comparison test file is available in `tests/main.c`. It runs `_printf`
and `printf` side by side and compares their return values.

Run it with:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c tests/main.c -o printf
./printf
```

### Edge Cases Covered

- Simple strings with no specifiers.
- `%c`, `%s`, `%%`, `%d`, `%i` individually.
- Multiple specifiers in one call.
- Negative numbers, zero, `INT_MAX`, `INT_MIN`.
- `%s` with `NULL`.
- `format == NULL`.
- Trailing `%` at end of string.
- Unknown specifier like `%q`.

### Style Checks

```bash
betty-style.pl *.c *.h
betty-doc.pl *.c *.h
```

---

## 🔀 Flowchart

```text
          ┌────────────────────────┐
          │  _printf(format, ...)  │
          └───────────┬────────────┘
                      │
              ┌───────▼────────┐
              │ format == NULL │──Yes──► return -1
              └───────┬────────┘
                      │ No
              ┌───────▼────────┐
              │ va_start(args) │
              └───────┬────────┘
                      │
              ┌───────▼─────────────┐
              │  while (*format)    │
              └───────┬─────────────┘
                      │
        ┌─────────────┴──────────────┐
        │                            │
   *format != '%'              *format == '%'
        │                            │
   write_char(*format)          move to next char
   count++                           │
        │                     ┌───────▼────────┐
        │                     │ dispatch spec  │
        │                     └───────┬────────┘
        │                             │
        │               ┌─────────────┼─────────────┐
        │               │             │             │
        │             'c','s'      'd','i'        '%%'
        │               │             │             │
        │          handler(args)  print_int    print '%'
        │               │             │             │
        │               └─────────────┴─────────────┘
        │                             │
        │                        count += result
        │                             │
        └──────────────┬──────────────┘
                       │
              ┌────────▼────────┐
              │   va_end(args)  │
              └────────┬────────┘
                       │
              ┌────────▼────────┐
              │ return count    │
              └─────────────────┘
```

---

## 👥 Authors

- **[Your Name 1]** — [GitHub profile](https://github.com/your-username)
- **[Your Name 2]** — [GitHub profile](https://github.com/your-username)

> This is a **group project** for Holberton School. One repository per group.

---

## 🙏 Acknowledgments

- **Holberton School** for the project specification and learning framework.
- **Professor Don Colton** for the *Secrets of "printf"* paper, which
  provided the conceptual foundation for this implementation.
- The **glibc team** for the reference behavior of `printf`.

---

## 📜 License

This project is for **educational purposes only**, as part of the
Holberton School curriculum. Not intended for production use.
```
