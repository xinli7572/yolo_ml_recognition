


CC = gcc
CXX = g++ -std=c++17 -lstdc++
LD = g++ -std=c++17  -lstdc++
INC =
LIB =



CFLAGS =  -Wall

INCLUDE= $(INC) -I/usr/src/so/include -I/usr/src/so/include/opencv4 -I/usr/src/so/include/opencv4/opencv2 -I/usr/src/onnxruntime-linux-x64-1.17.0/include
LIB_PATH = /usr/src/so/lib
LIB_PATH_ = /usr/src/onnxruntime-linux-x64-1.17.0/lib
LIB_SO =  -lGL -lGLU -lglut -lopencv_core -lopencv_highgui -lopencv_imgcodecs -lopencv_imgproc -lopencv_videoio -lavcodec -lavformat -lavutil -lswscale -lonnxruntime

LO = main.o


gv: $(LO)
	$(LD) -o gv $(LO) -L$(LIB_PATH) -L$(LIB_PATH_)  $(LIB_SO)  -Wl,--copy-dt-needed-entries -Wl,-rpath=$(LIB_PATH),-rpath=$(LIB_PATH_) -lm -lpthread  /usr/lib/x86_64-linux-gnu/libpthread.a



main.o: main.cpp
	$(CXX) $(CFLAGS) $(INCLUDE) -c main.cpp -o main.o




clean:
	rm gv *.o

