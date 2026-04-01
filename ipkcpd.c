// 2. Project Server for remote calculator - IOTA 2022/2023
// Author: Branislav Kotúč (xkotuc02)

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

#define MAX_PENDING 3
#define MAX_TCP 1024
#define MAX_UDP 255
#define MAX_CHAR 255
#define MAX_STACK_SIZE 100

// global variables
char errMsg[255];
int bracketCounter = 0;
int client_socket;
int server_socket;
bool interrupt = false;

typedef struct
{
    int count;
    int items[MAX_STACK_SIZE];
} Stack;

void push(Stack *s, int val)
{
    if (s->count == MAX_STACK_SIZE - 1)
    {
        printf("Stack overflow\n");
        exit(EXIT_FAILURE);
    }
    s->items[++s->count] = val;
}

int pop(Stack *s)
{
    if (s->count == -1)
    {
        printf("Stack underflow\n");
        exit(EXIT_FAILURE);
    }
    return s->items[s->count--];
}

bool check_expression(char *expression)
{
    int length = strlen(expression);
    if (expression[0] == '(' && expression[length - 1] == ')')
    {
        return true;
    }
    else
    {
        return false;
    }
}

int solve(char *expression)
{
    char helperString[MAX_CHAR];
    char prefix[MAX_CHAR];
    strcpy(helperString, expression);
    char ops[3];
    int objectCount = 0;
    int number = 0;
    int n = 0;

    Stack stack;
    stack.count = -1;

    if (strlen(expression) == 0)
    {
        strcpy(errMsg, "empty expression!");
        return INT_MAX;
    }


    if (check_expression(helperString) == false)
    {
        strcpy(errMsg, "Expression not in parentheses!");
        return INT_MAX;
    }

    for (int i = 0; i < strlen(helperString); i++)
    {
        bracketCounter = 0;

        if (helperString[i] == '(')
        {
            int end;
            for (int j = i + 1; j < strlen(helperString); j++)
            {
                if (helperString[j] == '(')
                {
                    bracketCounter++;
                }

                if (helperString[j] == ')' && helperString[j + 1] == ')' && bracketCounter == 0)
                {
                    strcpy(errMsg, "Parentheses count not adding up!");
                    return INT_MAX;
                }
                else if (helperString[j] == ')' && bracketCounter == 0)
                {
                    end = j;
                    j = strlen(helperString);
                }
                else if (helperString[j] == ')' && helperString[j + 1] == '\0')
                {
                    strcpy(errMsg, "Parentheses count not adding up!");
                    return INT_MAX;
                }
                else if (helperString[j] == ')')
                {
                    bracketCounter--;
                }
            }

            if (bracketCounter != 0)
            {
                strcpy(errMsg, "Parentheses count not adding up!");
                return INT_MAX;
            }

            if (helperString[i + 1] == '*' || helperString[i + 1] == '/' || helperString[i + 1] == '+' || helperString[i + 1] == '-')
            {
                char subString[MAX_CHAR];
                strncpy(subString, helperString + i + 1, end - i - 1);
                subString[end - i - 1] = '\0';
                bool isDigit = false;
                for (int k = 0; k < strlen(subString); k++)
                {
                    if (subString[k] >= '0' && subString[k] <= '9')
                    {
                        if (!isDigit)
                        {
                            objectCount++;
                        }
                        isDigit = true;
                    }
                    else if (subString[k] == '(')
                    {
                        isDigit = false;
                        int checkBracket = 0;
                        for (int l = k + 1; l < strlen(subString); l++)
                        {
                            if (subString[l] == '(')
                            {
                                checkBracket++;
                            }
                            else if (subString[l] == ')' && checkBracket == 0)
                            {
                                objectCount++;
                                k = l;
                                l = strlen(subString);
                            }
                            else if (subString[l] == ')')
                            {
                                checkBracket--;
                            }
                        }
                    }
                    else
                    {
                        isDigit = false;
                    }
                }

                char start[MAX_CHAR];
                char mid[MAX_CHAR];
                char ending[MAX_CHAR];
                bzero(mid, MAX_CHAR);
                bzero(ending, MAX_CHAR);
                bzero(start, MAX_CHAR);
                ops[0] = subString[0];
                ops[1] = ' ';
                ops[2] = '\0';
                strncpy(start, helperString, i);
                start[i] = '\0';

                for (int m = 0; m < objectCount - 2; m++)
                {
                    strcat(mid, ops);
                }
                strcat(mid, subString);
                strncpy(ending, helperString + end + 1, strlen(helperString) - end - 1);
                ending[strlen(helperString) - end - 1] = '\0';
                strcat(start, mid);
                strcat(start, ending);
                strcpy(helperString, start);
                bzero(subString, MAX_CHAR);
                objectCount = 0;
            }
            else
            {
                strcpy(errMsg, "Missing operator!");
                return INT_MAX;
            }
        }
    }

    strcpy(prefix, helperString);

    for (int i = strlen(prefix) - 1; i >= 0; i--)
    {
        if (isdigit(prefix[i]) && isdigit(prefix[i - 1]))
        {
            number += (prefix[i] - '0') * pow(10, n);
            n++;
        }
        else if (isdigit(prefix[i]) && !isdigit(prefix[i - 1]))
        {
            number += (prefix[i] - '0') * pow(10, n);
            push(&stack, number);
            n = 0;
            number = 0;
        }
        else if (prefix[i] == '+' || prefix[i] == '-' || prefix[i] == '*' || prefix[i] == '/')
        {
            if (stack.count < 1)
            {
                strcpy(errMsg, "Not enough operands!");
                return INT_MAX;
            }
            int operand1 = pop(&stack);
            int operand2 = pop(&stack);
            switch (prefix[i])
            {
            case '+':
                push(&stack, operand1 + operand2);
                break;
            case '-':
                push(&stack, operand1 - operand2);
                break;
            case '*':
                push(&stack, operand1 * operand2);
                break;
            case '/':
                push(&stack, operand1 / operand2);
                break;
            }
        }
    }

    return pop(&stack);
}


void sigint_handler_tcp(int sig_num)
{
    interrupt = true;
    send(client_socket, "BYE\n", strlen("BYE\n"), 0);
    shutdown(client_socket, SHUT_RDWR);
    close(client_socket);
    exit(0);
}

void sigint_handler_udp(int sig_num)
{
    interrupt = true;
    shutdown(server_socket, SHUT_RDWR);
    close(server_socket);
    exit(0);
}

void handle_client_tcp(int comm_socket)
{

    char buffer[MAX_TCP];
    int bytes_received;
    bool established = false;
    struct sockaddr_storage client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Init state
    bytes_received = recv(comm_socket, buffer, MAX_TCP, 0);
    if (bytes_received < 0)
    {
        perror("ERROR: recv");
        exit(EXIT_FAILURE);
    }

    buffer[bytes_received] = '\0';

    if (strcmp(buffer, "HELLO\n") != 0)
    {
        send(comm_socket, "BYE\n", strlen("BYE\n"), 0);
        shutdown(comm_socket, SHUT_RDWR);
        close(comm_socket);
        return;
    }

    // Respond with hello if accepting requests
    send(comm_socket, "HELLO\n", strlen("HELLO\n"), 0);

    // Transition to Established state
    while (interrupt != true)
    {
        if(interrupt == true)
        {
            break;
        }

        bytes_received = recv(comm_socket, buffer, MAX_TCP, 0);

        if (bytes_received < 0)
        {
            perror("ERROR: recv");
            send(comm_socket, "BYE\n", strlen("BYE\n"), 0);
            shutdown(comm_socket, SHUT_RDWR);
            close(comm_socket);
            return;
        }

        buffer[bytes_received] = '\0';

        // Parse message
        char *command = strtok(buffer, " ");

        if (strcmp(command, "SOLVE") == 0)
        {
            char *query_str = strtok(NULL, "\n");

            if (query_str == NULL)
            {
                send(comm_socket, "BYE\n", strlen("BYE\n"), 0);
                shutdown(comm_socket, SHUT_RDWR);
                close(comm_socket);
                return;
            }

            // Compute result
            int result = solve(query_str);

            if (result == INT_MAX || result < 0)
            {
                send(comm_socket, "BYE\n", strlen("BYE\n"), 0);
                shutdown(comm_socket, SHUT_RDWR);
                close(comm_socket);
                return;
                
            }

            // Respond with result
            char result_str[MAX_TCP];
            snprintf(result_str, MAX_TCP, "RESULT %d\n", result);
            send(comm_socket, result_str, strlen(result_str), 0);
        }
        else if (strcmp(command, "BYE\n") == 0)
        {
            send(comm_socket, "BYE\n", strlen("BYE\n"), 0);
            shutdown(comm_socket, SHUT_RDWR);
            close(comm_socket);
            return;
        }
        else
        {
            // Unexpected message
            send(comm_socket, "BYE\n", strlen("BYE\n"), 0);
            shutdown(comm_socket, SHUT_RDWR);
            close(comm_socket);
            return;
        }

    }
}

void handle_client_udp(int comm_socket)
{
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_UDP];

    while (interrupt != true)
    {
        if(interrupt == true)
        {
            break;
        }

        int bytes_received = recvfrom(comm_socket, buffer, MAX_UDP, 0, (struct sockaddr *)&client_addr, &client_len);
        if (bytes_received < 0)
        {
            perror("ERROR: recvfrom");
            return;
        }

        if (buffer[0] != 0)
        {
            fprintf(stderr, "ERROR: Got response packet\n");
        }

        if (bytes_received >= 2)
        {
            memmove(buffer, buffer + 2, bytes_received - 2);
            bytes_received -= 2;
        }
        buffer[bytes_received] = '\0';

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
    }

    shutdown(comm_socket, SHUT_RDWR);
    close(comm_socket);
    exit(0);
}

int main(int argc, char *argv[])
{
    if (argc < 7)
    {
        fprintf(stderr, "Usage: %s -h <host> -p <port> -m <mode>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *host = NULL;
    int port = 0;
    int mode = 0;

    // Parse command-line arguments
    int c;
    while ((c = getopt(argc, argv, "h:p:m:")) != -1)
    {
        switch (c)
        {
        case 'h':
            host = optarg;
            break;
        case 'p':
            port = atoi(optarg);
            break;
        case 'm':
            if (strcmp(optarg, "tcp") == 0)
            {
                mode = SOCK_STREAM;
            }
            else if (strcmp(optarg, "udp") == 0)
            {
                mode = SOCK_DGRAM;
            }
            else
            {
                fprintf(stderr, "Unknown mode: %s\n", optarg);
                exit(EXIT_FAILURE);
            }
            break;
        default:
            fprintf(stderr, "Unknown option: %c\n", c);
            exit(EXIT_FAILURE);
        }
    }

    if (host == NULL || port == 0 || mode == 0)
    {
        fprintf(stderr, "Missing required arguments\n");
        exit(EXIT_FAILURE);
    }

    // Source for the main body of the server code: 
    // Author: Ondrej Rysavy (rysavy@fit.vutbr.cz)
    // https://git.fit.vutbr.cz/NESFIT/IPK-Projekty/src/branch/master/Stubs/cpp/DemoTcp/server.c
    // https://git.fit.vutbr.cz/NESFIT/IPK-Projekty/src/branch/master/Stubs/cpp/DemoUdp/server.c

    // Create socket
    int server_socket = socket(AF_INET, mode, 0);
    if (server_socket < 0)
    {
        perror("ERROR: socket");
        exit(EXIT_FAILURE);
    }

    // Bind socket to host and port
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
    printf("Server started at %s:%d\n", host, port);

    // Handle incoming requests
    while (interrupt != true)
    {
        struct sockaddr_in client_address;
        socklen_t client_address_len = sizeof(client_address);

        if (mode == SOCK_STREAM)
        {
            char buffer[MAX_TCP];
            signal(SIGINT, sigint_handler_tcp); // Register SIGINT handler

            // Listen for incoming connections
            if (listen(server_socket, MAX_PENDING) < 0)
            {
                perror("ERROR: listen");
                shutdown(server_socket, SHUT_RDWR);
                close(server_socket);
                exit(EXIT_FAILURE);
            }

            // Accept a new connection
            client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
            if (client_socket < 0)
            {
                perror("ERROR: accept");
                shutdown(server_socket, SHUT_RDWR);
                close(server_socket);
                continue;
            }

            char client_address_str[MAX_TCP];
            inet_ntop(AF_INET, &(client_address.sin_addr), client_address_str, INET_ADDRSTRLEN);
            printf("Accepted connection from %s:%d\n", client_address_str, ntohs(client_address.sin_port));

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
        }
        else if (mode == SOCK_DGRAM)
        {
            signal(SIGINT, sigint_handler_udp); // Register SIGINT handler
            handle_client_udp(server_socket);
        }
    }

    shutdown(server_socket, SHUT_RDWR);
    shutdown(client_socket, SHUT_RDWR);
    close(client_socket);
    close(server_socket);
    return 0;
}