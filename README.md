*This project has been created as part of the 42 curriculum by anel-kam.*

# Get Next Line

## Description

**Get Next Line (GNL)** is a C programming project that consists of implementing a function capable of reading a file descriptor one line at a time.

The main goal is to understand file descriptors, static variables, memory allocation, and file reading using the `read()` system call.

The project provides the following function:

```c
char *get_next_line(int fd);
```

Each call returns the next line from the given file descriptor, including the newline character (`\n`) when present. It returns `NULL` when there is nothing left to read or when an error occurs.

The project is divided into two parts:

- **Mandatory:** Read one line at a time from a file descriptor.
- **Bonus:** Handle multiple file descriptors simultaneously while using only one static variable.

## Instructions

### Compilation

Compile the project using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c
```

`BUFFER_SIZE` determines the maximum number of bytes read during each `read()` call. It can be changed during compilation.

The project must also compile without explicitly defining `BUFFER_SIZE`, using the default value defined in the header.


Compile and run your program with the required source files.

### Allowed External Functions

- `read()`
- `malloc()`
- `free()`

The project does not use Libft.


## Resources

The following resource was useful during the development of this project:

- [LINUX Programming Interface](https://broman.dev/download/The%20Linux%20Programming%20Interface.pdf)

## AI Usage

AI tools were used as learning and support resources throughout the project.

They helped with:
- Understanding file descriptors.
- Organizing the project's documentation.

The implementation and algorithmic decisions were developed and evaluated through personal reasoning, experimentation, and testing.

## Algorithm and Technical Choices

### Linked-List-Based Reading

Instead of storing all previously read characters in a single continuously joined string, this implementation uses a linked list to store individual reading chunks.

Each node contains:

- `readed_bytes`: The characters returned by a `read()` call.
- `next`: A pointer to the next node.

The implementation follows three main stages:

**1. Reading and storing**

A node is dynamically allocated for each successful `read()` operation. The returned bytes are stored in that node, null-terminated, and appended to the linked list.

**2. Searching for a newline**

The linked list is traversed to search for a newline character. If no newline is found, additional chunks are read and appended until a newline is encountered or EOF is reached.

**3. Extracting the line**

Once a newline is found, the total required line length is calculated. Memory is allocated for the returned line, and the characters are copied from the linked-list nodes.

After extraction, consumed nodes are freed. If a node contains additional characters after the extracted line, those characters are preserved by trimming the node's content.

This approach avoids repeatedly joining the entire accumulated content into a new string and allows unread data to remain available for subsequent calls.

### Bonus: Multiple File Descriptors

The bonus implementation extends the mandatory algorithm to support multiple file descriptors simultaneously.

It uses one static array of linked-list pointers, with each index representing a file descriptor:

```c
static t_list *head[1048576];
```

Each file descriptor therefore maintains its own linked list of unread data.

When `get_next_line()` is called, the corresponding index is accessed, allowing the function to continue reading from that descriptor without interfering with the reading state of another descriptor.

This approach preserves the linked-list architecture while allowing independent reading states for multiple file descriptors.

---

**Project:** Get Next Line  
**Language:** C  
**School:** 1337 / 42 Network
