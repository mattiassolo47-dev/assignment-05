File Server and Client in C

## Problem Statement
This program uses C networking to make a server and client. The client sends a file name to the server and the server reads the file and sends the text back to the client. If there is a problem, the server sends an error message.

## Describe the Solution
The server uses socket(), bind(), listen(), accept(), send(), and recv(). And the client uses socket(), connect(), send(), and recv(). The client sends a file name, and the server checks the file. If the file is valid, the server sends the contents back. If not, it sends an error message.

### Pros
- Simple and easy to understand
- Follows the client-server model from class
- Handles common error cases

### Cons
- Only works for text files
- File size must be 255 characters or less
- Basic program with limited features
