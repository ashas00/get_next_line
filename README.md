*This project has been created as part of the 42 curriculum by olprymas.*
 
## Description
 
The goal of this project is to program a function that returns a line read from a file descriptor.
This project teaches an important concept in C programming: **static variables**.
Repeated calls to `get_next_line()` allow you to read a text file pointed to by the file descriptor, one line at a time.
The project also includes a bonus implementation that handles multiple file descriptors simultaneously.
 
## Instructions
 
To use this function in your projects, include the header `get_next_line.h` (or `get_next_line_bonus.h` for multiple file descriptors).
Because the function needs to read files, you must compile with the `-D BUFFER_SIZE=n` flag, where `n` is the buffer size passed to `read()`.
 
Compilation — mandatory part:
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```
 
Compilation — bonus part:
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c
```
 
## Algorithm Explanation
 
The core logic revolves around a static variable (`s`) that preserves unread characters between function calls.
 
1. **Reading from the fd (`fd_fill`)** — reads from the file descriptor in chunks of `BUFFER_SIZE` bytes using `read()`. Each chunk is appended to the existing buffer via `fd_join`. The loop continues until a newline (`\n`) is found in the buffer or EOF is reached.
2. **Extracting the line (`fd_cut`)** — calculates the length of the string up to the first newline, allocates exact memory, and returns the characters from the start of the buffer up to and including `\n`.
3. **Updating the state (`fd_rest`)** — duplicates the characters located *after* the extracted newline, frees the old buffer, and updates the static pointer to the remainder — ready for the next call.
**Bonus implementation:**
The single static pointer is replaced by an array: `static char *s[1024]`.
By using the file descriptor as the index, the function maintains independent reading states for up to **1024 file descriptors** simultaneously, with no buffers overlapping or interfering.
 
## Resources
 
- `man 2 read` — manual for the `read()` system call
- `man 3 malloc` / `man 3 free` — manuals for dynamic memory management
- **AI usage:** an AI assistant was used exclusively to draft and format this `README.md`