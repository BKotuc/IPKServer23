# IPK 2. Project code documentation (Server for remote calculator)
## Author: Branislav Kotúč (xkotuc02)

## Contents
1. [Theory](#theory)
2. [About the program](#about-the-program)
3. [Libraries used](#libraries-used)
4. [Functions](#functions)
5. [Macros](#macros)
6. [Global variables](#global-variables)
7. [Interesting main code sections](#interesting-main-code-sections)
8. [Usage](#usage)
9. [Tests](#tests)
10. [References](#references)

## Theory
### Server
A server is a computer program or device that provides a service to another computer program and its user, also known as the client. In a data center, the physical computer that a server program runs on is also frequently referred to as a server. That machine might be a dedicated server or it might be used for other purposes.

In the client/server programming model, a server program awaits and fulfills requests from client programs, which might be running in the same, or other computers. A given application in a computer might function as a client with requests for services from other programs and as a server of requests from other programs.

### How servers work
The term server can refer to a physical machine, a virtual machine or to software that is performing server services. The way that a server works varies considerably depending on how the word server is being used.

### Physical and virtual servers
A physical server is simply a computer that is used to run server software. The differences between a server and a desktop computer will be discussed in detail in the next section.

A virtual server is a virtual representation of a physical server. Like a physical server, a virtual server includes its own operating system and applications. These are kept separate from any other virtual servers that might be running on the physical server.

The process of creating virtual machines involves installing a lightweight software component called a hypervisor onto a physical server. The hypervisor's job is to enable the physical server to function as a virtualization host. The virtualization host makes the physical server's hardware resources -- such as CPU time, memory, storage and network bandwidth -- available to one or more virtual machines.

An administrative console gives administrators the ability to allocate specific hardware resources to each virtual server. This helps  dramatically drive down hardware costs because a single physical server can run multiple virtual servers, as opposed to each workload needing its own physical server.

### Server software
At a minimum, a server requires two software components: an operating system and an application. The operating system acts as a platform for running the server application. It provides access to the underlying hardware resources and provides the dependency services that the application depends on.

The operating system also provides the means for clients to communicate with the server application. The server's IP address and fully qualified domain name, for example, are assigned at the operating system level.

## About the program
This is a C program that creates a server to handle calculations for clients. The server listens for incoming connections and receives mathematical expressions from clients in the `ABNF notation` (https://www.rfc-editor.org/info/std68). It uses a stack-based algorithm to evaluate the expressions and sends the result back to the client.

## Libraries used
```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <stdbool.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <math.h>
#include <ctype.h>
#include <limits.h>
```
## Functions
- `void push(Stack *s, int val)`

    This function adds a value to the top of the stack in a stack data structure.

- `int pop(Stack *s)`

    This function retrieves the value from the top of the stack in a stack data structure.

- `bool check_expression(char *expression)`

    This function simply checks that the ABNF notation expression starts and ends with parentheses.

- `int solve(char *expression)`

    This function takes a string as an argument representing a mathematical expression in `ABNF notation`. It then checks if the expression is valid by verifying that the brackets are properly balanced. If not, an error message is returned. If the expression is valid, the function converts the expression from `ABNF notation` to `prefix notation` and evaluates it.Finally, it returns the final result of the converted `ABNF notation` expression.

- `void sigint_handler_tcp(int sig_num)`

    This is a signal handler function in C that is triggered when the SIGINT signal is received by the program. The function sets the global variable `interrupt` to true, sends a "BYE\n" message to the client using the `client_socket` file descriptor, shuts down the communication in both directions (read and write) using `shutdown()` function, closes the `client_socket`, and exits the program with code 0.

- `void sigint_handler_udp(int sig_num)`

    This function is a signal handler for the SIGINT signal, which is triggered when the user presses Ctrl+C on the terminal. When the signal is caught, the function sets the global variable `interrupt` to true, shuts down the `server_socket`, closes the `server_socket`, and exits the program with a status code of 0.

- `void handle_client_tcp(int comm_socket)`

    This function handles incoming requests from a TCP client. It waits for a "HELLO" message from the client and responds with "HELLO" if it is accepting requests. Then it enters a loop, parsing incoming messages and performing calculations based on the message. The loop is exited when the "interrupt" flag is set to true. If any errors occur or unexpected messages are received, the client is sent a "BYE" message and the connection is closed.

- `void handle_client_udp(int comm_socket)`

   The function handle_client_udp takes a communication socket as an argument and continuously listens for incoming UDP packets. Once a packet is received, it removes the first two bytes from the packet, solves the resulting expression using the `solve()` function, and sends back the result or an error message to the client that sent the packet. The response message includes an `opcode`, a `status code`, a `payload length`, and the result or error message. The function exits when an interrupt signal is received or when an error occurs during packet reception.

- `int main(int argc, char *argv[])`

    This is the main function of the server code. It takes in command-line arguments for the host, port, and mode. It creates a socket, binds it to the specified host and port, and listens for incoming requests. If the mode is TCP, it accepts incoming connections and forks a child process to handle each client. If the mode is UDP, it registers a signal handler for SIGINT and handles each client using a separate function. It also registers a SIGINT handler for TCP connections. The server continues running until it receives a SIGINT signal, at which point it shuts down the server socket and client socket and exits.

## Macros
- `#define MAX_PENDING 3`

    This macro defines the maximum number of pending connections that can be queued up for a TCP server socket.

- `#define MAX_TCP 1024`

    This macro defines the maximum buffer size in bytes that can be used to store incoming TCP data.

- `#define MAX_UDP 255`

    This macro defines the maximum buffer size in bytes that can be used to store incoming UDP data.

- `#define MAX_CHAR 255`

    This macro defines the maximum length of a character array or string that can be used in the code.

- `#define MAX_STACK_SIZE 100`

    This macro defines the maximum size of the stack for a program execution context.

## Global variables
 - `errMsg`

    A character array used to store error messages for the purpose of sending the correct error message to the client. It has a length of 255 characters.

- `bracketCounter`

    An integer used to keep track of the number of brackets encountered in the ABNF nottation expression.

- `client_socket` 

    An integer representing the socket file descriptor for the client connection.

- `server_socket` 

    An integer representing the socket file descriptor for the server connection.

- `interrupt`

    A bool variable for checking if a manual ctrl+c interrupt was caught.



## Interesting main code sections
This code creates a socket using the specified protocol family `AF_INET` (IPv4) and communication mode. If the socket creation fails, it prints an error message and exits the program.
```c
int server_socket = socket(AF_INET, mode, 0);
if (server_socket < 0)
{
    perror("ERROR: socket");
    exit(EXIT_FAILURE);
}
```

This code initializes and sets up a struct of type `sockaddr_in` for the server address using the given `host` and `port` values, and then attempts to bind the server socket to this address. If the bind fails, it prints an error message and shuts down and closes the server socket before exiting with a failure status.
```c
struct sockaddr_in server_address;
memset(&server_address, 0, sizeof(server_address));
server_address.sin_family = AF_INET;
server_address.sin_addr.s_addr = inet_addr(host);
server_address.sin_port = htons(port);

if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0)
{
    perror("ERROR: bind");
    shutdown(server_socket, SHUT_RDWR);
    close(server_socket);
    exit(EXIT_FAILURE);
}
```

### TCP
This code is used to start listening for incoming connections on a server socket. The `listen()` function is called with the server socket file descriptor and the maximum number of pending connections that the server can handle (MAX_PENDING). If `listen()` returns a negative value, an error occurred and the program exits with an error message.
```c
if (listen(server_socket, MAX_PENDING) < 0)
{
    perror("ERROR: listen");
    shutdown(server_socket, SHUT_RDWR);
    close(server_socket);
    exit(EXIT_FAILURE);
}
```
This code accepts a connection request from a client on the server socket and assigns the new connection to a new client socket. If the accept function returns a value less than zero, an error has occurred, and the server socket is shutdown and closed before exiting with a failure.
```c
client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
if (client_socket < 0)
{
    perror("ERROR: accept");
    shutdown(server_socket, SHUT_RDWR);
    close(server_socket);
    continue;
}
```

This code forks a child process to handle each incoming TCP client connection. If the `fork()` system call fails, the program exits with an error. If `fork()` returns 0, the child process closes the server socket and calls the `handle_client_tcp()` function to handle the connection. If `fork()` returns a positive value, the parent process closes the client socket.
```c
pid_t pid = fork();
if (pid < 0)
{
    perror("ERROR: fork");
    shutdown(client_socket, SHUT_RDWR);
    shutdown(server_socket, SHUT_RDWR);
    close(client_socket);
    close(server_socket);
    exit(EXIT_FAILURE);
}
else if (pid == 0)
{ // Child process
    close(server_socket);
    handle_client_tcp(client_socket);
    printf("Disconnected from %s:%d\n", client_address_str, ntohs(client_address.sin_port));
    exit(0);
}
else
{ // Parent process
    close(client_socket);
}
```

### UDP
This code takes a buffer and solves it to produce an integer result. It then checks if the result is a negative integer or `INT_MAX`, and if so, it sends an error message to the client with an `opcode`, `status code`, and `payload length`. If the result is non-negative and within the integer limits, it sends the result to the client with the same format as the error message but with a different `status code`. The communication socket sends the message to the client's address with the client's length.
```c
int result = solve(buffer);
char result_str[MAX_UDP];
sprintf(result_str, "%d", result);
int result_str_len = strlen(result_str);

if (result == INT_MAX || result < 0)
{ // Send error not the result
    if (result < 0)
    {
        strcpy(errMsg, "Negative result!");
    }

    strcpy(result_str, errMsg);
    result_str_len = strlen(result_str);
    memmove(result_str + 3, result_str, result_str_len);
    result_str[0] = (char)0x01;           // OPCODE
    result_str[1] = (char)0x01;           // STATUS_CODE (1 == ERROR)
    result_str[2] = (char)result_str_len; // PAYLOAD_LENGTH
    sendto(comm_socket, result_str, result_str_len + 3, 0, (struct sockaddr *)&client_addr, client_len);
    continue;
}
else
{ // Send result
    // Shift the result string to the right by 3 bits to make room for the opcode, status code and payload length
    memmove(result_str + 3, result_str, result_str_len);
    result_str[0] = (char)0x01;           // OPCODE
    result_str[1] = (char)0x00;           // STATUS_CODE (0 == OK)
    result_str[2] = (char)result_str_len; // PAYLOAD_LENGTH
    sendto(comm_socket, result_str, result_str_len + 3, 0, (struct sockaddr *)&client_addr, client_len);
}
```
The response message format is as follows:
```
0                   1                   2                   3
  0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
 +---------------+---------------+---------------+---------------+
 |     Opcode    |  Status Code  |Payload Length | Payload Data  |
 |      (8)      |      (8)      |      (8)      |               |
 +---------------+---------------+---------------+ - - - - - - - +
 :                     Payload Data continued ...                :
 + - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - +
 |                     Payload Data continued ...                |
 +---------------------------------------------------------------+
```

## Usage
To start the server:

    ./ipkcpd -h <host> -p <port> -m <mode>

Where:

    <host> is the IP address or hostname of the server. It is required.

    <port> is the port number the server should listen on. It is required.

    <mode> is the communication mode. It can be either "tcp" or "udp". It is required.

## Tests
### Program argument tests
- Good arguments

    Input:
    ```
    ./ipkcpd -h 127.0.0.1 -p 2023 -m tcp
    ```
    Output:
    ```
    Server started at 127.0.0.1:2023

    ```
    Input:
    ```
    ./ipkcpd -h 127.0.0.1 -p 2023 -m udp
    ```
    Output:
    ```
    Server started at 127.0.0.1:2023
    
    ```

- Bad arguments - missing any of the arguments (all the arguments are required for the server to work)

    Input:
    ```
    ./ipkcpd -h 127.0.0.1 -m tcp
    ```
    Output:
    ```
    Usage: ./ipkcpd -h <host> -p <port> -m <mode>
    ```

### Input tests 
The following test inputs are sent from my client from the 1st project while connected to this server running at: 127.0.0.1:2023
### TCP tests

- Good inputs

    Input:
    ```
    HELLO
    SOLVE (+ 2 2)
    SOLVE (* 3 4)
    SOLVE (/ 10 2)
    SOLVE (- 8 5)
    SOLVE (* 2 3 4)
    SOLVE (- 7 3 1)
    SOLVE (+ 5 (* 3 2))
    SOLVE (/ 16 2 2)
    SOLVE (+ 1 (/ 5 5))
    SOLVE (- 10 (/ 20 2))
    SOLVE (* 2 3 4 5)
    SOLVE (/ 100 2 2 5)
    SOLVE (+ 1 (* 2 3) (/ 4 2))
    SOLVE (- 12 4 2 1)
    SOLVE (* 1 2 3 4 5)
    SOLVE (/ 1000 5 2 2 5)
    SOLVE (+ 2 (* 3 4) (- 10 6))
    SOLVE (- 100 50 20 10)
    SOLVE (* 2 (+ 3 4) (- 5 1))
    SOLVE (/ 200 (+ 100 50) (* 2 2))
    SOLVE (* (- 4 2) (+ 3 4) (/ 10 2))
    SOLVE (+ (* 2 3) (/ 8 2) (- 10 6))
    SOLVE (* (- 5 2) (+ 1 2 3) (/ 18 3))
    SOLVE (/ (- 10 6) (+ 1 2 3) (* 3 4))
    SOLVE (- (* 2 3 4) (/ 16 2) (+ 5 4))
    SOLVE (+ (/ 10 2) (* (- 3 4) (+ 1 2)))
    SOLVE (* (+ 3 4 5) (- 8 6) (/ 20 4))
    SOLVE (/ (* 2 3 4) (- 10 5) (+ 2 2 2))
    BYE
    ```
    Output:
    ```
    HELLO
    RESULT 4
    RESULT 12
    RESULT 5
    RESULT 3
    RESULT 24
    RESULT 3
    RESULT 11
    RESULT 4
    RESULT 2
    RESULT 0
    RESULT 120
    RESULT 5
    RESULT 9
    RESULT 5
    RESULT 120
    RESULT 10
    RESULT 18
    RESULT 20
    RESULT 56
    RESULT 0
    RESULT 70
    RESULT 14
    RESULT 108
    RESULT 0
    RESULT 7
    RESULT 2
    RESULT 120
    RESULT 0
    BYE

    ```

- Bad input - SOLVE as the first message

    Input:
    ```
    SOLVE (+ 1 2)
    ```
    Output:
    ```
    BYE

    ```

- Bad input - HELLO missspelled

    Input:
    ```
    HENLO
    SOLVE (+ 1 2)
    BYE
    ```
    Output:
    ```
    BYE
    
    ```

- Bad input - SOLVE missspelled

    Input:
    ```
    HELLO
    SOLV (+ 1 2)
    BYE
    ```
    Output:
    ```
    HELLO
    BYE

    ```

- Bad input - expression not in brackets

    Input:
    ```
    HELLO
    SOLVE + 1 2
    BYE
    ```
    Output:
    ```
    HELLO
    BYE

    ```

- Bad input - expression brackets not adding up

    Input:
    ```
    HELLO
    SOLVE (+ 1 2
    BYE
    ```
    Output:
    ```
    HELLO
    BYE

    ```

- Multiple clients connected and sending SOLVE commands

    ![Multiclient](https://v3cdn.nodesite.eu/fTWJtgPaQcT2m6W7rX3gWs4XriA0gCjky_e8zUX2nJw)


- Closing of the STDIN using CTRL+C on the server

    ![InterruptTCP](https://v3cdn.nodesite.eu/KqRxnvRjwGoZLXkj0C7bBLT6U2GEpYS4v6Je5n3Jkuw)

### UDP tests

- Good input

    Input:
    ```
    (+ 2 2)
    (* 3 4)
    (/ 10 2)
    (- 8 5)
    (* 2 3 4)
    (- 7 3 1)
    (+ 5 (* 3 2))
    (/ 16 2 2)
    (+ 1 (/ 5 5))
    (- 10 (/ 20 2))
    (* 2 3 4 5)
    (/ 100 2 2 5)
    (+ 1 (* 2 3) (/ 4 2))
    (- 12 4 2 1)
    (* 1 2 3 4 5)
    (/ 1000 5 2 2 5)
    (+ 2 (* 3 4) (- 10 6))
    (- 100 50 20 10)
    (* 2 (+ 3 4) (- 5 1))
    (/ 200 (+ 100 50) (* 2 2))
    (* (- 4 2) (+ 3 4) (/ 10 2))
    (- (* 3 4) (* 5 2) (/ 12 3))
    (+ (* 2 3) (/ 8 2) (- 10 6))
    (* (- 5 2) (+ 1 2 3) (/ 18 3))
    (/ (- 10 6) (+ 1 2 3) (* 3 4))
    (- (* 2 3 4) (/ 16 2) (+ 5 4))
    (+ (/ 10 2) (* (- 3 4) (+ 1 2)))
    (* (+ 3 4 5) (- 8 6) (/ 20 4))
    (/ (* 2 3 4) (- 10 5) (+ 2 2 2))
    (- (/ 12 3) (* 2 3) (+ 7 1))

    ```
    Output:
    ```
    OK:4
    OK:12
    OK:5
    OK:3
    OK:24
    OK:3
    OK:11
    OK:4
    OK:2
    OK:0
    OK:120
    OK:5
    OK:9
    OK:5
    OK:120
    OK:10
    OK:18
    OK:20
    OK:56
    OK:0
    OK:70
    ERR:Negative result!
    OK:14
    OK:108
    OK:0
    OK:7
    OK:2
    OK:120
    OK:0
    ERR:Negative result!

    ```

- Bad input - expression not enclosed in parentheses

    Input:
    ```
    + 1 2

    ```
    Output:
    ```
    ERR:Expression not in parentheses!

    ```

- Bad input - expression parentheses count not adding up

    Input:
    ```
    (+ 1 2))

    ```
    Output:
    ```
    ERR:Parentheses count not adding up!

    ```

- Bad input - missing operator in the expression

    Input:
    ```
    (1 2)

    ```
    Output:
    ```
    ERR:Missing operator!

    ```

- Bad input - not enough operands in the expression

    Input:
    ```
    (+ 1)

    ```
    Output:
    ```
    ERR:Not enough operands!

    ```

- Multiple clients connected and sending expressions

    ![MulticlientUDP](https://v3cdn.nodesite.eu/Y2lZe05zdLUfwkR2XMtLy15jDMEBkfQ5vBqwqVtLyOk)


- Closing of the STDIN using CTRL+C on the server
- NOTE: No matter how hard I tried, I couldn't get the client to exit after the server received an interrupt. I tried different ways, the client just won't exit and has to be manually interrupted. This very well might be an issue with my client and not the actual server.

    ![InterruptUDP](https://v3cdn.nodesite.eu/Ga3QLLisleVuzsVEoTbzOagMMABu5ywkSgn3Xlp3q6U)


## References
Brien Posey. TechTarget. *What is a server?* [online]. Last updated August 2021. Accessible from: https://www.techtarget.com/whatis/definition/server

Ondrej Rysavy. NESFIT Stubs. *DemoTcp* [online]. Created 30.01.2023. Accessible from: https://git.fit.vutbr.cz/NESFIT/IPK-Projekty/src/branch/master/Stubs/cpp/DemoTcp/server.c

Ondrej Rysavy. NESFIT Stubs. *DemoUdp* [online]. Created 30.01.2023. Accessible from: https://git.fit.vutbr.cz/NESFIT/IPK-Projekty/src/branch/master/Stubs/cpp/DemoUdp/server.c