CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I.
LDLIBS = -lssl -lcrypto

TARGET = client
OBJS = main.o interface.o data_reader.o crypto.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

test_runner: tests/test_runner.cpp tests/test_interface.cpp tests/test_reader.cpp tests/test_crypto.cpp interface.o data_reader.o crypto.o
	$(CXX) $(CXXFLAGS) -o test_runner tests/test_runner.cpp tests/test_interface.cpp tests/test_reader.cpp tests/test_crypto.cpp interface.o data_reader.o crypto.o $(LDLIBS)

run_test: test_runner
	./test_runner

clean:
	rm -f $(OBJS) $(TARGET) test_runner
