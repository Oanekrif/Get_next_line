*This project has been created as part of the 42 curriculum by oanekrif.*

# get_next_line

## Description

`get_next_line` is a C function that reads a file descriptor one line at a time.

```c
char	*get_next_line(int fd);
```

Each call returns the next line from `fd`, including the terminating `\n` when present. If the final line does not end with a newline, it is returned as it is. Once there is nothing left to read, or an error occurs, the function returns `NULL`.

The function works with regular files and standard input, and is restricted to using `read`, `malloc`, and `free`.

This project focuses on three main concepts: understanding how `read(2)` works (it may return fewer bytes than requested, does not append a null terminator, and consumes the bytes it reads), using a `static` variable to preserve data between function calls, and managing dynamically allocated memory correctly across all execution paths.

The implementation must behave consistently regardless of `BUFFER_SIZE`, the number of bytes requested in each `read` call. It should work with values ranging from `BUFFER_SIZE=1` to `BUFFER_SIZE=10000000`.

### Files

| File | Content |
|---|---|
| `get_next_line.c` | `get_next_line` and its three static helper functions (`read_file`, `read_helper`, `make_line`) |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_substr`, `ft_strjoin` |
| `get_next_line.h` | Include guard, required headers, default `BUFFER_SIZE`, and function prototypes |
| `*_bonus.c`, `*_bonus.h` | Bonus implementation supporting multiple file descriptors simultaneously (see [Bonus](#bonus-several-file-descriptors)) |

## Instructions

Compile the mandatory part using the required flags. `BUFFER_SIZE` can be defined at compilation time, while the header provides a default value of 5 if none is specified.

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

For the bonus part:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

A minimal `main.c` example that reads and prints every line from a file:

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	int		counter;
	char	*line;

	counter = 0;
	fd = open("file.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("Line N%d : %s", counter, line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

The caller is responsible for freeing every line returned by `get_next_line`. For the bonus implementation, include `get_next_line_bonus.h` instead.

## Algorithm

### The problem

The `read` function consumes bytes from a file descriptor. Once bytes have been read, they cannot simply be retrieved again through another call.

However, a single `read` call often retrieves more data than needed to complete the current line. For example, the requested chunk may contain the end of one line and the beginning of the next. Since the function must return only one line per call, the remaining bytes must be preserved for subsequent calls.

### The design

A `static char *left` variable stores the data that has been read but has not yet been returned. The pointer persists between function calls and is initially `NULL`, while the memory it references is allocated on the heap.

Each call follows four main steps:

1. **Read until a line is available.** While `left` does not contain a `\n` and the end of the file has not been reached, allocate a buffer, read up to `BUFFER_SIZE` bytes, terminate the received data with `\0`, and append it to `left`. The `read_helper` function uses `ft_strjoin` to create the new string and frees the previous one.

2. **Handle newline and EOF.** Reading continues until a newline is found or `read` returns `0`, indicating the end of the file. A return value of `-1` indicates an error. Receiving fewer bytes than requested does not necessarily mean EOF, especially when reading from pipes or terminals. Therefore, the loop relies on the return value of `read`, not on the number of bytes requested.

3. **Extract the line.** The `make_line` function creates a new string containing everything up to and including the first `\n`. If no newline exists, it copies the entire remaining content. This string is returned to the caller.

4. **Preserve the remaining data.** Any bytes following the extracted line are kept in `left` so they can be used during the next call.

If `left` is empty after reading, there is no remaining content to return. It is freed, reset to `NULL`, and the function returns `NULL`.

### Worked example

Consider the following file:

`ab\ncdefgh\nij`

The last line does not end with a newline. With `BUFFER_SIZE=5`, the execution can be represented as follows:

| Call | `read` returns | `left` after extraction | Returned |
|---|---|---|---|
| 1 | `ab\ncd` (5 bytes) | `cd` | `ab\n` |
| 2 | `efgh\n` (5 bytes) | Empty string | `cdefgh\n` |
| 3 | `ij` (2 bytes), then `0` (EOF) | Empty string | `ij` |
| 4 | `0` (EOF) | Freed and set to `NULL` | `NULL` |

During the third call, `read` initially returns only two bytes, even though `BUFFER_SIZE` is five. The function does not treat this as EOF. It continues reading until the next call returns `0`.

The second call illustrates another situation: a line may end exactly at the end of a buffer. In this case, there are no extra bytes to preserve, so `left` becomes an empty string.

When a buffer contains multiple lines, the remaining data already includes a newline. Consequently, the next call can extract the following line immediately without performing another `read`.

### Why this design

- **A static leftover is necessary.** A local variable would no longer exist after the function returns. Since `read` consumes the data and `lseek` is not allowed, a persistent variable is needed to preserve unread content.

- **A heap buffer is preferable to a stack array.** `BUFFER_SIZE` can reach ten million bytes, which may exceed the available stack space (commonly around 8 MB). Using `malloc` allows the buffer to be allocated dynamically on the heap.

- **Reading chunks is more efficient than reading character by character.** Although reading one byte at a time is possible, it requires many more system calls. Reading chunks reduces the number of calls while keeping the implementation straightforward.

- **A single accumulating string simplifies memory management.** Instead of maintaining a list of separate buffers, the implementation uses one `left` string. Each successful join replaces the previous allocation, making ownership and cleanup easier to manage.

### Memory and errors

Every dynamically allocated block must have a clear owner, and every error path must release the memory it is responsible for.

- `read_helper` takes ownership of `left`. It frees the previous string and the temporary buffer after attempting to join them, then returns the newly allocated string. If the allocation fails, it returns `NULL`. The caller must assign the result and stop processing when it receives `NULL`.

- If `read` returns `-1`, or an allocation fails, the relevant buffer and accumulated string must be freed. The static pointer must also be reset to `NULL` so that subsequent calls do not use invalid or outdated memory.

- `ft_substr` returns an allocated empty string when the requested starting position is at or beyond the end of the source string. This is different from returning `NULL`: an empty string is a valid result, whereas `NULL` indicates an allocation failure.

- An invalid file descriptor (`fd < 0`) or a `BUFFER_SIZE` smaller than 1 must cause the function to return `NULL` immediately.

### Known limits

- **Performance with long lines and small buffers.** Each call to append data copies the entire accumulated string, while `ft_strchr` scans it again to search for a newline. With a very small `BUFFER_SIZE`, particularly `BUFFER_SIZE=1`, processing a line of *n* bytes can require approximately *n*² operations. For example, a 20,000-character line may take around a second to process. An optimization would be to search for a newline only in the newly received buffer.

- **Binary files and files modified during reading.** These cases are outside the expected behaviour of the project and are not supported by this implementation.

## Bonus: several file descriptors

The bonus part extends the same algorithm to support multiple file descriptors at the same time.

Instead of a single static pointer, it uses a static array of pointers:

`static char *left[ARR_SIZE];`

Each element stores the remaining content associated with its corresponding file descriptor. For example, `left[3]` stores the leftover data for file descriptor 3, while `left[4]` stores the leftover data for file descriptor 4.

The algorithm itself remains unchanged. The only difference is that each file descriptor has its own leftover string. This allows the function to switch between different files without losing the reading position or previously buffered content of any of them.

`ARR_SIZE` is defined in `get_next_line_bonus.h`, with a default value of 1024, corresponding to a common default file descriptor limit.

Before accessing the array, the function must check that the file descriptor is not negative and is smaller than `ARR_SIZE`. Otherwise, indexing the array would access memory outside its valid boundaries.

There are also two important behaviours to consider:

- If a file descriptor is closed before its content has been fully read and another file is subsequently opened using the same descriptor number, the old leftover data may be incorrectly associated with the new file.
- If a file descriptor is abandoned before reaching EOF, its remaining allocated memory stays referenced by the static array. Although this memory is not reported as a memory leak because it is still reachable, it is not released automatically.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`: [read(2)](https://man7.org/linux/man-pages/man2/read.2.html)
- The official 42 `get_next_line` subject.
- [AddressSanitizer](https://clang.llvm.org/docs/AddressSanitizer.html) and Valgrind for detecting memory leaks, invalid memory accesses, and other memory-related errors.

### Use of AI

`ChatGPT` was part of my learning process during this project. I used it to explore low-level C concepts, understand how the different parts of the program interact, and investigate unexpected behaviours through debugging. Our discussions covered topics such as system calls, file descriptors, buffer management, static storage, and dynamic memory allocation. I also used it to analyze compiler and AddressSanitizer output, understand the causes of memory leaks, and examine the ownership and lifetime of allocated memory. The implementation, testing, and debugging were carried out by me, with AI serving as a resource for technical explanations and deeper understanding.