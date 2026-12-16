# AI-Assisted Code Review: Memory Management and Ownership

## 1. Introduction and Context

Memory management is an important part of C programming. Unlike many high-level programming languages, C requires programmers to understand how memory is used, how long objects remain valid, and who is responsible for managing dynamically allocated memory.

Incorrect memory handling can lead to problems such as memory leaks, invalid memory access, dangling pointers, and use-after-free errors.

In this project, I reviewed a C implementation of `printf` using an AI tool as a code reviewer. My selected focus area was **Memory Management and Ownership**.

The purpose of this review was to evaluate how well AI can reason about memory-related aspects of a real C codebase. I focused on pointer ownership, memory lifetime, dynamic allocation, stack and heap usage, string handling, and resource cleanup.

I treated AI as an assistant rather than an authority. I compared its observations with the actual source code and considered whether its conclusions were technically correct.

I did not write the original implementation. My individual contribution was reviewing the code, evaluating AI feedback, and documenting my findings.

## 2. Scope of Review

My review covered the following seven files:

| File | Purpose |
|---|---|
| `_printf.c` | Main formatting function and conversion dispatching |
| `main.h` | Function declarations and required header files |
| `print_string.c` | Printing string arguments |
| `print_int.c` | Printing signed integers |
| `print_char.c` | Printing character arguments |
| `print_percent.c` | Printing the percent character |
| `write_char.c` | Writing a single character to standard output |

I selected these files because they contain the main implementation and helper functions involved in handling arguments, pointers, strings, local variables, and output operations.

The review focused on:

- Dynamic memory allocation and deallocation.
- Pointer ownership and responsibility.
- Memory lifetime.
- Stack memory versus heap memory.
- String handling and NULL pointers.
- Variadic argument handling.
- Temporary memory used during output.
- Potential memory safety concerns.

This was a focused review of memory management and ownership, not a complete review of every aspect of the `printf` implementation.

## 3. AI Review Approach

I used an AI tool to assist with reviewing the source code from a memory management and ownership perspective.

My review request focused on identifying:

- Dynamic memory allocation and deallocation.
- Possible memory leaks.
- Pointer ownership and lifetime issues.
- Unsafe pointer operations.
- String handling and NULL pointer cases.
- Stack and heap memory usage.
- Resource cleanup in variadic functions.
- Potential memory safety concerns.

The prompt described these review goals. The description in this report is a summary of the review request, not a claim that it is a verbatim copy of the original prompt.

After receiving AI feedback, I checked the relevant functions and compared the observations with the source code.

I did not automatically accept every suggestion. I considered whether each conclusion was supported by the implementation and whether the AI had made assumptions that were not justified by the code.

## 4. Memory Management and Ownership Analysis

### 4.1 Dynamic Memory Allocation

I examined the seven reviewed files for common dynamic memory management functions:

- `malloc()`
- `calloc()`
- `realloc()`
- `free()`

I did not find calls to these functions in the reviewed files.

This means that the reviewed implementation does not explicitly allocate or release heap memory.

As a result, I did not identify a direct heap memory leak caused by an allocated block that was never released in these files.

However, the absence of dynamic allocation does not automatically prove that a program has no memory safety problems. Invalid pointers and incorrect memory access can still cause errors even when `malloc()` and `free()` are not used.

**My conclusion:** The reviewed files do not explicitly use dynamic heap allocation, so I did not identify a direct allocation-and-deallocation ownership problem.

### 4.2 Pointer Ownership in `print_string()`

In `print_string.c`, the function retrieves a string argument using:

`char *s = va_arg(*args, char *);`

The function then reads the string one character at a time:

`while (*s)`

After printing each character, it advances the pointer:

`s++;`

This changes the local pointer variable so that it points to the next character in the string.

It does not allocate new memory, copy the string, or release the original string.

An important distinction is that using a pointer does not automatically mean that a function owns the memory it points to.

In this case, `print_string()` uses the string provided by the caller. It does not take responsibility for freeing it.

The caller must provide a valid string whose memory remains accessible while the function is reading it.

**My conclusion:** `print_string()` borrows the string for reading and printing. The caller remains responsible for the string's ownership and lifetime.

### 4.3 Handling NULL Strings and String Literals

In `print_string.c`, the implementation checks whether the received string pointer is NULL:

`if (s == NULL)`

`    s = "(null)";`

This prevents the function from trying to read characters through a NULL pointer.

The replacement value `"(null)"` is a string literal. It is not dynamically allocated by the function and must not be released using `free()`.

The function simply reads and prints the replacement text.

This is an important example of why understanding ownership matters. A function should not attempt to release memory that it did not allocate and does not own.

There is also a limitation to this protection. The NULL check does not detect every invalid pointer. A non-NULL pointer may still refer to inaccessible memory or an object whose lifetime has ended.

**My conclusion:** The NULL check correctly handles a NULL string argument, but the caller must still provide a valid, accessible, null-terminated string.

### 4.4 Memory Lifetime and String Access

Both `_printf()` and `print_string()` use pointers to access strings during function execution.

The format parameter in `_printf()` is declared as:

`const char *format`

The `const` qualifier indicates that the function should not modify the characters through this pointer.

Similarly, `print_string()` reads the supplied string while printing it.

Neither function stores these string pointers for later use or attempts to free them.

This means that the caller is responsible for ensuring that the strings remain valid for the duration of the function call.

If a caller passes a dangling pointer, meaning a pointer to an object whose lifetime has ended, reading through that pointer can cause undefined behavior.

The NULL check alone cannot detect this situation.

**My conclusion:** The functions use borrowed pointers and do not take ownership of the strings. Their safe operation depends on the caller providing valid memory for the duration of the call.

### 4.5 Stack Memory and Recursive Integer Printing

In `print_int.c`, the helper function `print_unsigned_long()` prints an unsigned integer recursively.

The function declares local variables:

- `count`
- `r`

Each recursive function call has its own local variables and execution state. These are associated with the function call stack, not dynamically allocated heap memory.

The recursion continues while the number divided by ten is nonzero. It then prints the digits as the recursive calls return.

I also examined how `print_int()` handles negative values.

The implementation retrieves the argument as an `int` and stores it in a `long`:

`long n = va_arg(*args, int);`

When the value is negative, it converts the number to an unsigned representation before negating it:

`u = -(unsigned long)n;`

This avoids directly negating the minimum `int` value as an `int`, which would cause signed integer overflow.

The recursive helper uses a limited number of calls for the range of an `int`, so its stack usage is bounded for this function's intended input type.

**My conclusion:** The integer printing implementation uses local stack memory rather than explicit dynamic heap allocation. Its conversion approach also avoids directly negating the minimum signed integer as an `int`.

### 4.6 Variadic Argument Cleanup

In `_printf.c`, the function uses a `va_list` to access arguments passed through the variable argument list.

The relevant operations are:

- `va_start()` initializes access to the variable arguments.
- `va_arg()` retrieves an argument.
- `va_end()` completes the use of the argument list.

I checked the normal and error return paths in `_printf()`.

After `va_start()` is called, the implementation calls `va_end()` before returning when:

- A character cannot be written.
- The format string ends with an incomplete `%`.
- A printing function reports an error.

It also calls `va_end()` before the normal return.

The function checks whether `format` is NULL before calling `va_start()`. Therefore, this early return does not require `va_end()`.

It is important to distinguish `va_end()` from `free()`.

`va_end()` completes the use of a variadic argument list. It does not release dynamically allocated heap memory.

The helper functions receive a pointer to the argument list so that they can retrieve the required arguments. They do not take responsibility for the overall lifecycle of the argument list.

**My conclusion:** `_printf()` handles the variadic argument list cleanup on its normal and error return paths. This is resource cleanup, but it is different from heap memory deallocation.

### 4.7 Character Output and Temporary Memory

In `write_char.c`, the function receives a character:

`int write_char(char c)`

It then passes the address of this local variable to the `write()` system call:

`write(1, &c, 1);`

The variable `c` is local to the function. Its address is valid while the function is executing.

The `write()` call uses the supplied buffer during the call and does not retain the pointer for later use.

The function does not allocate heap memory or transfer ownership of the local variable to another function.

This is a normal use of a local variable's address.

**My conclusion:** Passing the address of `c` to `write()` is appropriate in this context because the data is used during the system call and the pointer is not stored for later use.

### 4.8 Memory Safety Conditions

Although I did not identify explicit dynamic allocation in the reviewed files, some operations still depend on correct input and pointer usage.

For example:

- `print_string()` assumes that a non-NULL string pointer refers to accessible memory and that the string contains a terminating null character.
- `_printf()` assumes that the format string is valid and accessible while it is being processed.
- Variadic functions require arguments of the expected types. Passing an argument with an incompatible type or omitting a required argument can result in undefined behavior.
- A pointer to an object whose lifetime has ended must not be dereferenced.

These conditions are important because the absence of `malloc()` and `free()` does not automatically mean that a program is free from memory safety problems.

**My conclusion:** The reviewed functions avoid explicit heap allocation, but their safe operation still depends on valid pointers, correct argument types, and appropriate object lifetimes.

## 5. Evaluation of AI Feedback

I evaluated the memory-related observations from the AI review by comparing them with the source code.

The following table summarizes the observations and my evaluation:

| AI observation | My evaluation | Reason |
|---|---|---|
| The reviewed files do not explicitly use dynamic memory allocation. | Correct | I did not find calls to `malloc()`, `calloc()`, `realloc()`, or `free()` in the seven reviewed files. |
| `print_string()` advances a pointer while reading a string. | Correct | The pointer moves to the next character, but this does not allocate memory or transfer ownership. |
| A NULL string is replaced with `"(null)"`. | Correct | The replacement is a string literal and is not dynamically allocated by the function. |
| `_printf()` uses `va_end()` on its normal and error return paths. | Correct | I checked the return paths after `va_start()` and found the corresponding cleanup calls. |
| Recursive integer printing uses stack memory. | Correct | Recursive calls use the function call stack and do not automatically allocate heap memory. |
| `write_char()` passes the address of a local variable to `write()`. | Correct | The local variable's address is used during the system call and is not retained for later use. |

The observations were useful because they directed my attention to specific memory-related operations.

However, I also needed to consider the limitations of each observation. For example, finding no dynamic allocation does not prove that all pointer accesses are safe. Similarly, checking for NULL does not guarantee that a non-NULL pointer is valid.

This evaluation helped me understand that an AI observation can be technically correct while still requiring additional context or explanation.

## 6. Strengths and Limitations of AI-Assisted Review

### 6.1 Strengths

AI was useful for organizing the review around important memory concepts.

It helped direct attention to:

- Pointer usage in `print_string()`.
- NULL string handling.
- Variadic argument cleanup.
- Stack memory used by recursive functions.
- Temporary memory used by `write()`.

It also helped connect individual C statements with broader concepts such as ownership, lifetime, and resource management.

### 6.2 Limitations

AI-generated feedback should not be accepted without verification.

A reviewer may incorrectly assume that every pointer represents dynamically allocated memory or that passing a local variable's address to another function is automatically unsafe.

AI may also overlook assumptions that are not directly checked in the code, such as whether a caller supplied a valid, null-terminated string.

Another limitation is that source code inspection alone cannot establish that every possible runtime behavior is safe.

A complete assessment may require testing with different inputs and using appropriate debugging or memory analysis tools.

### 6.3 My Independent Judgment

I learned that AI feedback should be treated as a starting point for investigation.

I checked the relevant source code before accepting the observations. I also considered what the implementation actually guarantees and what remains the responsibility of the caller.

This helped me distinguish between a real ownership problem and normal pointer usage in C.

## 7. Review Limitations

This review was based on source code inspection of the seven listed files.

I did not run Valgrind or another dynamic memory analysis tool as part of this review. Therefore, I cannot claim that runtime memory testing confirmed the absence of memory errors.

I also did not perform a complete review of formatting correctness, output behavior, or every possible undefined behavior in the project.

The conclusions in this report are limited to the selected Memory Management and Ownership focus area and the source code that I examined.

## 8. Conclusion and Personal Reflection

This review helped me understand that memory management in C is not only about finding `malloc()` and `free()`.

It is also about understanding pointer ownership, object lifetime, and how memory is accessed.

One important lesson was that a function can use a pointer without owning the memory it points to. For example, `print_string()` reads a string but does not allocate or release it.

I also learned that local variables and recursive calls use stack memory, which is different from dynamically allocated heap memory.

Another important point was understanding the role of `va_end()`. It is necessary for completing the use of a variadic argument list, but it does not perform heap memory deallocation.

Finally, I learned that AI-assisted code review is useful when it helps identify areas for investigation, but its conclusions must be checked against the actual implementation.

The most valuable part of this task was not simply receiving AI feedback. It was learning how to question that feedback, verify it, and explain why an observation is correct.

**My final conclusion:** In the seven reviewed files, I did not identify explicit dynamic memory allocation or a clear heap ownership problem. However, safe execution still depends on valid pointers, correct argument types, and appropriate memory lifetimes. This demonstrates why understanding the actual C code is essential when evaluating AI-assisted code reviews.
