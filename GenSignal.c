#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define PI 3.14159


int main(int argc, char* argv[]) {

	int nSamps = atoi(argv[1]);
	FILE* inputSignal = fopen("inputSignal.txt", "w+");
	int Fs = atoi(argv[2]);
	int freq;
	int nFreqs; int maxFreq;
	if(Fs < 0 || nSamps < 0) {
		printf("Values for #samps and Fs need to be positive\n");
		return -1;
	}	
	if(argv[3][0] == 'r') {
		
	
			nFreqs = atoi(argv[4]);
			maxFreq = atoi(argv[5]);
			if(nFreqs < 0 || nFreqs < 0) {
				printf("Values for nFreqa and maxFreq need to be positive\n");
				return -1;
			}
			int freqs[maxFreq];
			srand(time(NULL));
			printf("Frequency Values: ");
			for (int i = 0; i < nFreqs; ++i) {
				freqs[i] = rand() % maxFreq;
				printf("%d%s ", freqs[i], i == nFreqs - 1 ? "": ",");
                        }
			printf("\n");
			for(int i = 0; i < nSamps; ++i) {
				float samp;
				for(int j = 0; j < nFreqs; ++j) 
					samp += sin(2*PI*i*1.0*freqs[j]/(Fs*1.0));
				fprintf(inputSignal, "%1.5f\n", samp);
			}
			
	} else if(argv[3][0] == 'u') {
			freq = atoi(argv[4]);
			for(int i = 0; i < nSamps; ++i) {
				fprintf(inputSignal, "%1.5f\n", sin(2*PI*i*1.0*freq/(Fs*1.0)));
			}
	} else { 
		printf("Enter a valid signal mode\n");
		return -1;
	}
		
		
		
		
	


	
	
	return 0;
	
}
