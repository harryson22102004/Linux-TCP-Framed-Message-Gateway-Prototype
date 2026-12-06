CXX ?= g++
CXXFLAGS ?= -std=c++20 -O2 -Wall -Wextra -Wpedantic -pthread
.PHONY: all test clean
all: gateway client
gateway: server.cpp
	$(CXX) $(CXXFLAGS) server.cpp -o gateway
client: client.cpp
	$(CXX) $(CXXFLAGS) client.cpp -o client
test: all
	@./gateway 19090 >/tmp/tower_gateway.log 2>&1 & pid=$$!; sleep 1; ./client 127.0.0.1 19090; rc=$$?; kill $$pid 2>/dev/null || true; wait $$pid 2>/dev/null || true; exit $$rc
clean:
	rm -f gateway client
