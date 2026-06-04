all:
	g++ -std=c++20 main.cpp Terminal.cpp \
		Entry.cpp Directory.cpp \
		SingleLineFile.cpp \
		MultiLineFile.cpp -o Terminal
