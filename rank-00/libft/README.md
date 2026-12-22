*This project has been created as part of the 42 curriculum by jhimmero.*

# libft

## Description

libft is the first project of the 42 Core Curriculum. The task is simple but
challenging: rewrite standard C library functions from scratch. No copying,
no shortcuts — just understanding how things actually work at a low level.

The library grows with you. Every future 42 project can use it.

## Instructions

```bash
make        # compile → libft.a
make bonus  # compile with linked list functions
make clean  # remove object files
make fclean # remove object files and library
make re     # recompile everything
```

## Library Description

### Part 1 — Libc Functions

| Function | Description |
|---|---|
| ft_isalpha | checks if character is alphabetic |
| ft_isdigit | checks if character is a digit |
| ft_isalnum | checks if character is alphanumeric |
| ft_isascii | checks if character is valid ASCII (0–127) |
| ft_isprint | checks if character is printable (32–126) |
| ft_strlen | returns the length of a string |
| ft_memset | fills n bytes of memory with a value |
| ft_bzero | sets n bytes of memory to zero |
| ft_memcpy | copies n bytes from src to dst |
| ft_memmove | copies n bytes safely, handles overlapping memory |
| ft_memchr | searches for a byte in the first n bytes of memory |
| ft_memcmp | compares two memory areas byte by byte |
| ft_strchr | finds first occurrence of character in string |
| ft_strrchr | finds last occurrence of character in string |
| ft_strncmp | compares two strings up to n characters |
| ft_strlcpy | copies string with size limit, returns src length |
| ft_strlcat | appends string with size limit, returns total length |
| ft_strnstr | finds substring in string within len bytes |
| ft_toupper | converts character to uppercase |
| ft_tolower | converts character to lowercase |
| ft_atoi | converts string to integer |
| ft_calloc | allocates zeroed memory for nmemb elements |
| ft_strdup | returns a malloc'd duplicate of a string |

### Part 2 — Additional Functions

| Function | Description |
|---|---|
| ft_substr | returns a malloc'd substring from s starting at start |
| ft_strjoin | returns a malloc'd concatenation of s1 and s2 |
| ft_strtrim | trims characters from set at both ends of s1 |
| ft_split | splits string by delimiter, returns NULL-terminated array |
| ft_itoa | returns a malloc'd string representing integer n |
| ft_strmapi | applies f to each character of s, returns new string |
| ft_striteri | applies f to each character of s, modifies in place |
| ft_putchar_fd | outputs character to file descriptor |
| ft_putstr_fd | outputs string to file descriptor |
| ft_putendl_fd | outputs string followed by newline to file descriptor |
| ft_putnbr_fd | outputs integer to file descriptor |

### Bonus — Linked List Functions

| Function | Description |
|---|---|
| ft_lstnew | creates a new list node with given content |
| ft_lstadd_front | adds a node at the beginning of the list |
| ft_lstsize | returns the number of nodes in the list |
| ft_lstlast | returns the last node of the list |
| ft_lstadd_back | adds a node at the end of the list |
| ft_lstdelone | frees node content using del, then frees the node |
| ft_lstclear | frees all nodes in the list, sets pointer to NULL |
| ft_lstiter | applies f to the content of each node |
| ft_lstmap | applies f to each node, returns new list with results |

## Resources

- [Linux Man Pages](https://man7.org/linux/man-pages/) — function behavior and prototypes
- [cppreference.com](https://en.cppreference.com/w/c) — C standard library reference
- [GeeksforGeeks](https://www.geeksforgeeks.org/c-programming-language/) — pointers, memory management, linked lists
- [W3Schools C](https://www.w3schools.com/c/) — syntax reference
- [libft-unit-test](https://github.com/alelievr/libft-unit-test) — test suite
- [Tripouille libftTester](https://github.com/Tripouille/libftTester) — test suite

### AI Usage

Claude (claude.ai) was used to verify function behavior against man page
specifications and to understand edge cases in memory management functions.
All code was written and understood by the student.