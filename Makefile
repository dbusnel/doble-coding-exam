build: ByteProcessor.h ByteProcessor.cpp StatViewer.h StatViewer.cpp main.cpp
	chmod u+x StreamSim.sh
	g++ ByteProcessor.h ByteProcessor.cpp StatViewer.h StatViewer.cpp main.cpp -o ReadAndOutput

clean:
	rm ReadAndOutput

test: build
	(sleep 3 && ./StreamSim.sh 10001) &
	./ReadAndOutput 10001 1000
