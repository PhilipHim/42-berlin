*This project has been created as part of the 42 curriculum by jhimmero.*

## Description
This project is about programming a function named get_next_line. The goal of this function is to read a text file from a file descriptor and return it line by line, each time the function is called, until the end of the file is reached.

## Instructions
To compile the project with your main file and a specific buffer size, use the following command:
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

To run the program:
```bash
./gnl
```

## Resources
- Static Variables in C: [https://www.geeksforgeeks.org/static-variables-in-c/](https://www.geeksforgeeks.org/static-variables-in-c/)
- Linux Man Page read: [https://man7.org/linux/man-pages/man2/read.2.html](https://man7.org/linux/man-pages/man2/read.2.html)
- Linux Man Page malloc: [https://man7.org/linux/man-pages/man3/malloc.3.html](https://man7.org/linux/man-pages/man3/malloc.3.html)
- Linux Man Page free: [https://man7.org/linux/man-pages/man3/free.3.html](https://man7.org/linux/man-pages/man3/free.3.html)

### AI Usage
Generative AI was used as a tool to assist in formatting this README documentation, checking code compliance with the 42 Norm requirements, and analyzing edge cases for invalid file descriptors (like negative FDs).