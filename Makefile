CXX      = g++
CXXFLAGS = -Icore -Imodels -Iservices -Imanagers -Wall

SRCS     = main.cpp \
           $(wildcard core/*.cpp) \
           $(wildcard models/*.cpp) \
           $(wildcard services/*.cpp) \
           $(wildcard managers/*.cpp)

OBJS     = $(SRCS:.cpp=.o)
TARGET   = gym_app.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
