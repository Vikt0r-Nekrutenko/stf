bsd:
	clang++ -fpic -shared *.cpp -o ~/libstf.so
win:
	g++ -D STF_LIB -fpic -shared *.cpp -o ../libstf.dll