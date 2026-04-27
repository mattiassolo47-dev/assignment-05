#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h> 

int main(void)
{
    int serverSocketID = socket(AF_INET, SOCK_STREAM, 0);
    
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9001);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocketID, (struct sockaddr *)&serverAddr, sizeof(serverAddr));

    printf("checking for connection...\n");

    listen(serverSocketID, 1);
    
    while (1)
    {
        int clientSocket = accept(serverSocketID, NULL, NULL);

        char fileName[255];
        char serverMsg[256];
        FILE *fp;
        int size;

        memset(fileName, 0, sizeof(fileName));
        memset(serverMsg, 0, sizeof(serverMsg));

        recv(clientSocket, fileName, sizeof(fileName), 0);

        fileName[strcspn(fileName, "\n")] = '\0';

        if (strlen(fileName) == 0)
        {
            strcpy(serverMsg, "Error: Invalid file name.");
            send(clientSocket, serverMsg, sizeof(serverMsg), 0);
            close(clientSocket);
            continue;
        }

        fp = fopen(fileName, "r");

        if (fp == NULL)
        {
            strcpy(serverMsg, "Error: File not found.");
            send(clientSocket, serverMsg, sizeof(serverMsg), 0);
            close(clientSocket);
            continue;
        }

        fseek(fp, 0, SEEK_END);
        size = ftell(fp);
        rewind(fp);

        if (size > 255)
        {
            strcpy(serverMsg, "Error: File size exceeds 255 characters.");
            send(clientSocket, serverMsg, sizeof(serverMsg), 0);
            fclose(fp);
            close(clientSocket);
            continue;
        }

        fread(serverMsg, 1, size, fp);
        serverMsg[size] = '\0';

        send(clientSocket, serverMsg, sizeof(serverMsg), 0);

        fclose(fp);
        close(clientSocket);

        printf("Responded to client request!\n");
    }

    close(serverSocketID);

    return 0;

}