*This activity has been created as part of the 42 curriculum by basaad.*

# get_next_line

> A custom implementation of a function that reads a file descriptor line by line.

---

# Overview

`get_next_line` is a 42 school project focused on file descriptors, memory management, and static variables in C.

The goal of the project is to implement a function capable of reading a file, standard input, or any valid file descriptor one line at a time.

Unlike reading the whole file at once, `get_next_line()` reads incrementally and returns exactly one line for every function call.

This project introduces several important low-level programming concepts:

- File descriptors
- Buffered reading
- Static variables
- Dynamic memory allocation
- String manipulation
- Efficient file reading
- Memory leak prevention

The project also teaches how operating systems handle file input internally through the `read()` system call.

---

# Function Prototype

```c
char *get_next_line(int fd);
```

---

# Goal of the Project

The objective is to create a function that:

- reads from a file descriptor
- returns one complete line at a time
- preserves unread data between calls
- works efficiently with different buffer sizes
- handles files, stdin, and pipes correctly
- avoids memory leaks and crashes

---

# How get_next_line Works

The function reads data from a file descriptor using a temporary buffer.

Instead of reading the whole file immediately, it:
1. reads small chunks using `read()`
2. stores leftover data
3. returns the next complete line
4. keeps remaining characters for future calls

This behavior is achieved using a `static` variable.

---

# What is a Static Variable?

A static variable keeps its value between function calls.

Example:

```c
static char *stash;
```

Normally, local variables disappear when a function ends.

However, a static variable remains stored in memory, allowing `get_next_line()` to remember unread content between calls.

This is the core concept of the entire project.

---

# Reading Logic

## Step-by-Step Process

### 1. Read from the File Descriptor

The function reads up to `BUFFER_SIZE` bytes:

```c
read(fd, buffer, BUFFER_SIZE);
```

---

### 2. Store Data

The read content is appended to a persistent storage variable.

Example:

```text
Hello world\nHow are y
```

---

### 3. Extract One Line

Once a newline (`\n`) is found, the function extracts:

```text
Hello world\n
```

and returns it.

---

### 4. Save Remaining Content

The remaining part:

```text
How are y
```

is stored for the next function call.

---

### 5. Continue Until EOF

The process repeats until:
- the file ends
- or an error occurs

At the end, the function returns:

```c
NULL
```

---

# Example Usage

## Example File

```text
Line 1
Line 2
Line 3
```

---

## Example Program

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    close(fd);
}
```

---

## Output

```text
Line 1
Line 2
Line 3
```

---

# Project Structure

```bash
get_next_line/
├── get_next_line.c
├── get_next_line_utils.c
├── get_next_line.h
└── README.md
```

---

# File Responsibilities

## get_next_line.c

Contains the main reading logic:
- reading from the file descriptor
- managing the stash
- extracting lines

---

## get_next_line_utils.c

Contains helper functions such as:
- string length
- string join
- character search
- substring extraction

Since `libft` is forbidden, utility functions must be rewritten manually.

---

## get_next_line.h

Contains:
- function prototypes
- required headers
- `BUFFER_SIZE` definition

---

# BUFFER_SIZE

The project must support compilation with:

```bash
-D BUFFER_SIZE=n
```

Example:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 *.c
```

`BUFFER_SIZE` controls how many bytes are read per `read()` call.

---

# Why BUFFER_SIZE Matters

Different buffer sizes affect:
- performance
- memory usage
- number of system calls

Examples:

| BUFFER_SIZE | Behavior |
|---|---|
| 1 | Many read calls, slower |
| 42 | Balanced |
| 9999 | Fewer reads, more memory usage |

Your function must work correctly for all valid sizes.

---

# Algorithm Explanation

The chosen algorithm is based on incremental buffered reading.

## Main Idea

The function reads only enough data to return one line.

Instead of:
- loading the whole file into memory

it:
- reads progressively
- stops once a newline is found
- preserves remaining content

This approach is:
- memory efficient
- scalable
- closer to real system-level behavior

---

# Detailed Algorithm

## 1. Validate Input

Check:
- valid file descriptor
- positive `BUFFER_SIZE`

---

## 2. Read Into Buffer

Allocate a temporary buffer and read from the file descriptor.

---

## 3. Append to Stash

Concatenate the new content with previously stored unread content.

---

## 4. Search for Newline

If a newline exists:
- extract the line
- save the remaining content

---

## 5. Return the Line

The extracted line is dynamically allocated and returned.

---

## 6. Handle EOF

When `read()` returns `0`:
- return the remaining content if it exists
- otherwise return `NULL`

---

# Memory Management

Memory management is one of the most important aspects of this project.

The implementation must:
- free unused memory
- avoid leaks
- avoid double free errors
- avoid invalid reads/writes

Every returned line must also be freed by the caller.

Example:

```c
free(line);
```

---

# Important Concepts Learned

## File Descriptors

Understanding how Unix systems interact with files, stdin, pipes, and sockets.

---

## Static Variables

Learning how persistent local storage works inside functions.

---

## Buffered Reading

Reading data progressively instead of loading entire files.

---

## Dynamic Memory Allocation

Managing memory safely using:
- `malloc`
- `free`

---

## String Manipulation

Rebuilding utility functions manually.

---

# Edge Cases

The function must correctly handle:

- empty files
- files without newline
- very large files
- very small BUFFER_SIZE values
- invalid file descriptors
- standard input
- multiple consecutive newlines

Example:

```text
\n\n\n
```

must still return valid lines.

---

# Forbidden Functions

According to the project subject, the following are forbidden:

- `lseek()`
- global variables
- using `libft`

Only these external functions are allowed:

- `read`
- `malloc`
- `free`

---

# Compilation

## Compile Normally

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 *.c
```

---

## Example

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c \
get_next_line_utils.c \
main.c
```

---

# Testing

Useful test cases include:

- empty files
- large files
- files with only `\n`
- stdin reading
- alternating file descriptors
- different BUFFER_SIZE values

Example:

```bash
BUFFER_SIZE=1
BUFFER_SIZE=9999
```

---

# Common Problems

Some common mistakes include:

- memory leaks
- forgetting to free old stash content
- incorrect EOF handling
- segmentation faults
- returning incomplete lines
- losing leftover data
- infinite loops

---

# Technical Choices

## Why Use a Static Variable?

Without a static variable, unread content would be lost after each function call.

The static stash allows:
- persistent state
- incremental reading
- efficient line extraction

---

## Why Stop at Newline?

The project requirement is:
- one line per function call

So reading beyond the necessary amount would waste memory and processing time.

---

# Resources

## Documentation

- https://man7.org/linux/man-pages/man2/read.2.html
- https://man7.org/linux/man-pages/man3/malloc.3.html
- https://42-cursus.gitbook.io/guide/1-rank-01/get_next_line

## Articles

- https://dev.to/aerrfig/get-next-line-a-42-project-to-learn-how-to-deal-with-file-descriptors-and-io-of-system-3652
- https://medium.com/@beatrizbazaglia/get-next-line-3872eb3189e6

---

# AI Usage

AI tools were used for:
- improving README structure
- refining explanations
- reviewing technical descriptions
- organizing documentation sections

The implementation, debugging, testing, and algorithm design were completed manually as part of the learning process.

---

# What I Learned

Through this project, I gained a much deeper understanding of:

- how file descriptors work
- buffered file reading
- static variable behavior
- memory management in C
- incremental parsing techniques
- low-level input/output operations
- efficient resource handling

`get_next_line` is one of the most important foundational projects for understanding how real-world systems process streamed input and files internally.
