import numpy as np
import matplotlib.pyplot as plt
import random
import sys
import math

def readCData(nSamples):
	data = np.zeros((nSamples,1),dtype=complex)
	
	idx = 0
    	with open('fftReal.txt', 'r') as realFile:
			
			for i in range(nSamples):
				   data[idx] = float(realFile.readline())
				   idx += 1
	idx = 0
    	with open('fftImag.txt', 'r') as imagFile:
			
			for i in range(nSamples):
				   data[idx] += 1j * float(imagFile.readline())
				   idx += 1
	return data

def my_ifft(sig):
	
	n = int(len(sig))
	F = np.zeros((n,1), dtype=complex)
	
	if n == 1:
		return [sig[0]]
	sigEven = sig[0::2]
	sigOdd  = sig[1::2]
	fftEven = my_ifft(sigEven)
	fftOdd  = my_ifft(sigOdd)
	n2 = int(n/2)
	
	for i in range(n2):
		twiddle = np.exp(-2*3.1415926*1j*i/n) / n
		oddTerm = fftOdd[i] * twiddle
		F[i] = (fftEven[i] + oddTerm) 
		F[i + n2] = (fftEven[i] - oddTerm) 
	return F 

def my_fft(sig):
	
	n = int(len(sig))
	F = np.zeros((n,1), dtype=complex)
	
	if n == 1:
		return [sig[0]]
	sigEven = sig[0::2]
	sigOdd  = sig[1::2]
	fftEven = my_fft(sigEven)
	fftOdd  = my_fft(sigOdd)
	n2 = int(n/2)
	
	for i in range(n2):
		twiddle = np.exp(2*3.1415926*1j*i/n)
		oddTerm = fftOdd[i] * twiddle
		F[i] = (fftEven[i] + oddTerm) 
		F[i + n2] = (fftEven[i] - oddTerm) 
	return F       
	
						
def getInputSig(nSamples):
	data = np.zeros((nSamples,1),dtype=float)
	
	
    	with open('inputSignal.txt', 'r') as inSigFile:
			
			for i in range(nSamples):
				   data[i]= float(inSigFile.readline())
				   

	return data
				
		

if __name__ == '__main__':
	nSamples = int(sys.argv[1])
	data = readCData(nSamples)
        
	
	
        
        sig = getInputSig(nSamples)
        
	fft = my_fft(sig)
        
	fig, (axis1, axis2, axis3) = plt.subplots(3)
	axis1.plot(abs(np.fft.fftshift((fft))))
	
	axis2.plot(abs(np.fft.fftshift((data))))
	axis3.plot(sig)
	
	plt.show()


	

