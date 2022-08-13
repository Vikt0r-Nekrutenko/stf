INC = -I. -I./smv -I./sdb

all:
	clang++ -fpic -shared $(INC) *.cpp -o ~/libstf.so
