INC=-I. -Ismv -Isdb
VPATH=sdb ./smv
vpath=%.cpp ./smv

stf:
	clang++ -fpic $(INC) *.cpp -c
	cp *.o obj
	rm -r *.o

view.o:
	clang++ -fpic $(INC) smv/iview.cpp  -c
	cp *.o obj
	rm -r *.o

sdb.o:
	clang++ -fpic $(INC) sdb/*.cpp -c
	cp *.o obj
	rm -r *.o
	
smv.o:
	clang++ -fpic $(INC) smv/*.cpp -c
	cp *.o obj
	rm -r *.o
	
all:
	clang++ -shared obj/*.o -o ~/libstf.so
	