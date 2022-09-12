INC=-I. -Ismv -Isdb
VPATH=sdb ./smv
vpath=%.cpp ./smv

stf:
	clang++ -fpic $(INC) *.cpp -c
	cp *.o obj
	rm -r *.o

sdb.o:
	clang++ -fpic $(INC) sdb/*.cpp -c
	cp *.o obj
	rm -r *.o

iview.o:
	clang++ -fpic $(INC) smv/iview.cpp -c
	
box.o:
	clang++ -fpic $(INC) smv/box.cpp -c
	
event.o:
	clang++ -fpic $(INC) smv/event.cpp -c
	
smv.o: iview.o box.o event.o
	cp *.o obj
	rm -r *.o
	
all: smv.o sdb.o stf
	clang++ -shared obj/*.o -o ~/libstf.so
	