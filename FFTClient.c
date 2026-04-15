#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8085

int main(int argc, char const* argv[])
{
    int status, valread, client_fd;
    struct sockaddr_in serv_addr;
    char buffer[1024] = { 0 };
    uint64_t fftLen = atoi(argv[1]);
    if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary
    // form
    if (inet_pton(AF_INET, "10.0.8.40", &serv_addr.sin_addr)
        <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return -1;
    }

    if ((status
         = connect(client_fd, (struct sockaddr*)&serv_addr,
                   sizeof(serv_addr)))
        < 0) {
        printf("\nConnection Failed \n");
        return -1;
    }
  
    // subtract 1 for the null
    // terminator at the end
   
    FILE* fptr = fopen("inputSignal.txt", "r");
    if (fptr == NULL) {
        printf("Error opening file!\n");
        return 1; // Indicate an error
    }
    
    
    send(client_fd, &fftLen, sizeof(uint64_t), 0);
    printf("Initial message sent\n");
    valread = read(client_fd, buffer,
                   1024 - 1);
    printf("%s\n", buffer);
    int i = 0;  
    
    while(i < fftLen) {
	float sample;
	fscanf(fptr, "%f", &sample);
        
	
        send(client_fd, &sample, sizeof(float), 0);
        i++;
    }

    FILE* dataRealFile = fopen("fftReal.txt", "w+");
    FILE* dataImagFile = fopen("fftImag.txt", "w+");
    i = 0;
    while(i < fftLen) {
	float realImagTemp[2];
	valread = read(client_fd, &realImagTemp, sizeof(float)*2);
	fprintf(dataRealFile,"%.3f\n", realImagTemp[0]);
	fprintf(dataImagFile,"%.3f\n", realImagTemp[1]);
	i++;

    }
   
    // closing the connected socket
  
    close(client_fd);
    return 0;
}
