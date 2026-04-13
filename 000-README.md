# Doble Coding Assessment

Hello!
After reading the specifications, I typed my thought process into DesignProcess.txt. Please take a look there to see my initial thoughts about the problem and possible optimizations!

## Architecture
Two threads: one for socket I/O + byte processing, one for periodic 
stat display. Shared state uses atomics rather than mutexes to avoid 
blocking the processing thread. Per-recv local accumulation minimizes 
atomic operations for compiler optimization.

## Usage
To run, input "make test" in the directory.

During execution, enter a new interval in milliseconds to dynamically change statistic output rate.

## Build requirements
- C++ 17
- Linux (tested on Ubuntu/WSL2)
- ncat (for sample data stream)

Next steps:
- I simulate the incoming data by reading from /dev/urandom. Consequently, there is a lot more bogus data than would likely be in the real source. A next step could be to make a more accurate simulator depending on real information about the TCP stream.
- On whatever machine this would be run, I'd compare throughput with different buffer sizes to find the most optimal size balance.

