
all:

	g++ -o hello_cpp main.cpp /home/wheeltec/controlcan/libcontrolcan.so  -lpthread 

clean:
	rm -f *.o hello
