CXX = g++
CXXFLAGS = -std=c++17

TARGET = AnbarDar

SRCS = AnbarDar.cpp Store.cpp Shipment.cpp Bin.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean