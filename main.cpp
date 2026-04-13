#include <iostream>
#include <atomic>
#include <thread>
#include "StatViewer.h"
#include "ByteProcessor.h"

std::atomic<unsigned long long> runningTotal = 0;
std::atomic<unsigned long long> numInvalid = 0;
std::atomic<unsigned long long> totalOperations = 0; // For demonstration purposes, track how many bytes we've processed
std::atomic<int> statsDeltaMs; // Default: display stats every second
std::atomic<bool> isConnected = false; // Have reporting thread wait until connection is established before printing

int parseInt(std::string val) {
    int parsedVal;

    try
    {
        parsedVal = std::stoi(val, nullptr);
    }
    catch( std::exception& )
    {
        std::cerr << "Invalid input" << std::endl;
        return -1;
    }

    return parsedVal;
}

int main(int argc, char** argv) {

    if (argc < 3) {
        std::cout << "Usage: " << argv[0] << " <port> <initialDeltaMs>" << std::endl;
        exit(1);
    }

    int portNum = parseInt(argv[1]);
    statsDeltaMs = parseInt(argv[2]);

    if (portNum == -1)
    {
        std::cerr << "Invalid port number" << std::endl;
        exit(1);
    }
    if (statsDeltaMs == -1)
    {
        std::cerr << "Invalid statistics delta" << std::endl;
        exit(1);
    }

    StatViewer statViewer (statsDeltaMs, runningTotal, numInvalid, totalOperations);

    ByteProcessor processor(std::ref(isConnected));

    // Do the processing on one thread...
    std::thread processingThread = std::thread(&ByteProcessor::doProcessing, &processor, portNum, std::ref(runningTotal),
                                               std::ref(numInvalid), std::ref(totalOperations));

    // To allow for the incoming data stream to come up, do a spinning wait before creating the reporting thread using isConnected
    // To do without spinning, could use a condition variable in ByteProcessor connection function
    while (!isConnected) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    // And the stat reporting on another
    std::thread reportingThread = std::thread(&StatViewer::runViewer, &statViewer);

    std::cout << "Enter a value to change the ms between stat reports" << std::endl;

    // Run indefinitely; exit with SIGINT
    while (true)
    {
        std::string input;
        std::cin >> input;

        int parsedDelta = parseInt(input);

        if (parsedDelta == -1)
            parsedDelta = 1000; // On invalid input, fallback to 1 second

        statsDeltaMs = parsedDelta;
    }

    // Join statements, should we decide to add a condition for the loop to end
    processingThread.join();
    reportingThread.join();
}
