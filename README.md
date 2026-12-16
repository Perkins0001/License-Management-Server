# License Management Server

A Unix-based license management server implemented in C, using **System V semaphores** and **named pipes (FIFOs)** for process synchronization and inter-process communication.

The project simulates a license management system in which a limited number of licenses are managed through shared semaphores, while a separate logger process receives and processes information through a FIFO.

Developed as part of the **Operating Systems** subject of the Computer Engineering degree.

## Features

- **License management:** Uses System V semaphores to control access to a limited number of licenses.
- **Process synchronization:** Coordinates access to shared resources using semaphores.
- **Inter-process communication:** Uses named pipes (FIFOs) to exchange information between processes.
- **Logger process:** Launches an independent logger process using `fork()` and `execl()`.
- **File logging:** Supports an optional output file argument for the logger.
- **Signal handling:** Handles `SIGINT` to perform cleanup operations and terminate associated processes.
- **Resource management:** Removes semaphores and FIFOs when shutting down.

## Requirements

- Linux or another Unix-like operating system.
- GCC compiler.
- GNU Make (optional).

## Project Structure

```text
.
├── servidor.c       # Main server implementation
├── logger.c         # Logger process implementation
├── servidor         # Compiled server executable
├── logger           # Compiled logger executable
└── README.md
```

*Note: The logger source code is a separate component and must be compiled independently.*

## Compilation

Clone the repository:
```bash
git clone https://github.com/Perkins0001/License-Management-Server/
cd License-Management-Server
```
Compile the project:
```bash
make all
```
This generates the `logger`, `cliente` and `servidor` executables in the project directory.

Alternatively, you can compile it manually:

Compile the server:

```bash
gcc servidor.c -o servidor -Wall
```

Compile the logger:

```bash
gcc logger.c -o logger -Wall
```
Compile the client:

```bash
gcc cliente.c -o cliente -Wall
```

Executables must be located in the same directory, since the server launches the logger using `./logger`.

## Usage

Run the server with the following arguments:

```bash
./servidor <key_id> <number_of_licenses> <fifo_name> [log_file]
```

### Arguments

| Argument | Description |
|---|---|
| `key_id` | Integer used by `ftok()` to generate the System V IPC key. |
| `number_of_licenses` | Initial number of available licenses. |
| `fifo_name` | Path or name of the named pipe used for communication. |
| `log_file` | Optional file used by the logger to store information. |

### Example

Start the server with 5 available licenses:

```bash
./servidor 65 5 /tmp/license_fifo
```

Or specify a log file:

```bash
./servidor 65 5 /tmp/license_fifo server.log
```

## Implementation Details

The project uses several Unix system calls and IPC mechanisms:

| Function | Purpose |
|---|---|
| `ftok()` | Generates a System V IPC key. |
| `semget()` | Creates or obtains a semaphore set. |
| `semctl()` | Initializes and removes semaphores. |
| `mkfifo()` | Creates a named pipe. |
| `open()` | Opens the FIFO for communication. |
| `fork()` | Creates a child process. |
| `execl()` | Replaces the child process with the logger executable. |
| `dup2()` | Redirects standard input to the FIFO. |
| `wait()` | Waits for the child process to terminate. |
| `kill()` | Sends a signal to another process. |
| `unlink()` | Removes the named pipe from the filesystem. |

### Semaphore Organization

Two System V semaphores are created:

- **Semaphore 0:** Initialized with the number of available licenses.
- **Semaphore 1:** Initialized to `1`, allowing it to be used as a binary semaphore for mutual exclusion.

### Process Architecture

The server creates a child process using `fork()`.

- **Parent process (Server):** Initializes IPC resources and waits for the logger process.
- **Child process (Logger):** Opens the FIFO, redirects its standard input using `dup2()` and executes the logger program.

### Signal Handling and Cleanup

The server registers a handler for `SIGINT` to perform resource cleanup, including:

- Removing the System V semaphores.
- Closing the FIFO file descriptor.
- Removing the named pipe.
- Sending `SIGINT` to the associated process.
- Terminating the server.

## Cleaning Up

Remove compiled executables:

```bash
rm -f servidor logger
```

If the server terminates unexpectedly, IPC resources may need to be inspected and removed manually.

---

**Developed in C as an Operating Systems project, exploring process management, IPC mechanisms, synchronization and Unix system calls for the computer engineering degree**
