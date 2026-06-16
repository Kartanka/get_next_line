*This project has been created as part of the 42 curriculum by tkartash*

# get_next_line

## Description
The **get_next_line** project is a custom C function that reads a text file or standard input one line at a time, until the End-Of-File (EOF) is reached. The goal of this project is to learn how to handle file descriptors, dynamic memory allocation, and the concept of static variables in C. It provides a convenient way to parse files line by line, handling arbitrary `BUFFER_SIZE` values set during compilation and protecting against memory leaks even during interrupted read operations.

## Algorithm Explanation and Justification
The project relies on a static variable to retain the remainder of the text read between consecutive function calls. The algorithm is broken down into the following steps:
1. **Reading**: The function uses the `read()` system call to fetch chunks of data of size `BUFFER_SIZE` into a temporary buffer.
2. **Accumulation**: These chunks are appended to a static string variable until a newline character (`\n`) or EOF is encountered.
3. **Extraction**: Once a newline is found, the accumulated string is split. The characters up to and including the newline are extracted and returned as the "next line".
4. **Retention**: The remaining characters after the newline are saved back into the static variable for the next function call.
5. **Error Handling**: If `read()` fails (returns `-1`), the static buffer is immediately freed and set to `NULL` to prevent dangling pointers and memory leaks.

**Justification:** This approach is chosen because it minimizes the number of `read()` calls, making it efficient for I/O operations. Using a static variable is the effective way in C to maintain state (the leftover string) across multiple independent calls to `get_next_line` without passing an external buffer.

## Instructions

### Compilation
The function is not a standalone program, but rather a utility to be included in your C projects. It must be compiled alongside your main project files.

To compile with the required buffer size, use the `-D` flag:
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 <your_files.c> get_next_line.c get_next_line_utils.c
```
*(Note: You can change 42 to any positive integer to test different read sizes).*

### Execution (Usage Example)

Include the header in your main file:
```C
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int fd = open("example.txt", O_RDONLY);
    char *line;

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```
### Resources
**Documentation:** `man read`, `man malloc`, `man free`.

**AI Usage Disclosure:** Generative AI (Gemini) was used during the debugging phase of this project as a tutor/rubber duck. Specifically, the AI guided me to understand that the static buffer loses its reference and leaks memory if not explicitly freed before being overwritten with NULL when the read() function returns -1. The actual code implementation to fix the logic was written manually based on this conceptual understanding.
