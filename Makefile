CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic

OBJS = main.o liked.o queue.o player.o

music_player: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp music_player.h
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJS) music_player
