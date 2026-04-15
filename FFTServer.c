#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <complex.h>
#include <math.h>

#define PI 3.14159
#define PORT 8085

void clearPtr(void* ptr) {
	free(ptr);
	ptr = NULL;
	
	
}

float complex* splitSig(float complex* sig, int size, int parity) {
	float complex* split  = (float complex*)(malloc(sizeof(float complex)*(size/2)));
	
	int ej = 0;
    	
    	for (int i = 0; i < size; ++i) {
		if (i % 2 == parity) { 
		   *(split + ej) = sig[i];
		   ej++;
		} 
    	}
	
	return split;
}


float complex* ifft(float complex* sig, int size) {
	
	
	if(size == 1) {	
		
		float complex* retSig = (float complex*)malloc(sizeof(float complex));		
		*retSig = *sig;
		
		return retSig;
	}
	
	float complex* sigOdd = splitSig(sig, size, 1);
	float complex* sigEven = splitSig(sig, size, 0);
 	
	
	
	float complex* fftEven = ifft(sigEven, size >> 1);;	
        float complex* fftOdd = ifft(sigOdd, size >> 1);
	
	clearPtr(sigOdd);
	clearPtr(sigEven);
	float complex* f = (float complex*)malloc(size*sizeof(float complex));
	
	for(int i = 0; i < size/2; ++i) {
		float complex tw = cexp(-2*3.14*I*i/size) / size;
		float complex oddTerm = tw * fftOdd[i];
		*(f + i) = fftEven[i] + oddTerm;
		*(f + i + size/2) = fftEven[i] - oddTerm;
	}
	
 	clearPtr(fftOdd);
	clearPtr(fftEven);
	return f;
	
	
}

float complex* fft(float complex* sig, int size) {
	
	
	if(size == 1) {	
		
		float complex* retSig = (float complex*)malloc(sizeof(float complex));		
		*retSig = *sig;
		
		return retSig;
	}
	
	float complex* sigOdd = splitSig(sig, size, 1);
	float complex* sigEven = splitSig(sig, size, 0);
 	
	
	
	float complex* fftEven = fft(sigEven, size >> 1);;	
        float complex* fftOdd = fft(sigOdd, size >> 1);
	
	clearPtr(sigOdd);
	clearPtr(sigEven);
	float complex* f = (float complex*)malloc(size*sizeof(float complex));
	
	for(int i = 0; i < size/2; ++i) {
		float complex tw = cexp(2*3.14*I*i/size);
		float complex oddTerm = tw * fftOdd[i];
		*(f + i) = fftEven[i] + oddTerm;
		*(f + i + size/2) = fftEven[i] - oddTerm;
	}
	
 	clearPtr(fftOdd);
	clearPtr(fftEven);
	return f;
	
	
}

int main(int argc, char const* argv[])
{
    int server_fd, new_socket;
    ssize_t valread;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);
        char hello[] = "received";

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(server_fd, SOL_SOCKET,
                   SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Forcefully attaching socket to the port 8080
    if (bind(server_fd, (struct sockaddr*)&address,
             sizeof(address))
        < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    if ((new_socket
         = accept(server_fd, (struct sockaddr*)&address,
                  &addrlen))
        < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
  
    // subtract 1 for the null
    // terminator at the end
    printf("Getting Length of FFT From Client\n");
    uint64_t fftLen;
    valread = read(new_socket, &fftLen,
                   sizeof(uint64_t)); 

    

    int i = 0;
    float complex sig[fftLen];
    send(new_socket, hello, strlen(hello), 0);
    printf("Reading Input Signal From Client\n");
    
    while(i < fftLen) {
	float temp;
	valread = read(new_socket, &temp, sizeof(float));
	
        *(sig + i) = temp; 
	
	i++;

    }
    printf("Computing FFT\n");
    float complex* fftData = fft(sig, fftLen);
        

    // closing the connected socket
    
    
    i = 0;
    while(i < fftLen ) {
	float temp[] = {crealf(fftData[i]), cimagf(fftData[i])};
	valread = send(new_socket, &temp, sizeof(float)*2, 0); 
	
	i++;

    }
    
    printf("Sending FFT Back to Client\n");

    // closing the listening socket
    close(new_socket);
    close(server_fd);
    clearPtr(fftData);
    fftData = NULL;
    return 0;
}
