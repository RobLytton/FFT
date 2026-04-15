#! /bin/bash

gcc -o GenSignal GenSignal.c -lm
gcc -o FFTClient FFTClient.c 
aarch64-linux-gnu-gcc -o FFTServer FFTServer.c -lm


