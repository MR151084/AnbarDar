CXX = g++
CXXFLAGS = -std=c++17

TARGET = AnbarDar
OBJDIR = objects

SRCS = AnbarDar.cpp Store.cpp Shipment.cpp Bin.cpp
OBJS = $(addprefix $(OBJDIR)/,$(SRCS:.cpp=.o))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
	rmdir $(OBJDIR) 2>/dev/null || true

.PHONY: all clean