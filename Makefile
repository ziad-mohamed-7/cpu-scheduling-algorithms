all: lab7
	
lab7: lab7.cpp 
	@g++ -std=c++11 -g -o lab7 lab7.cpp

clean:
	@rm -f lab7