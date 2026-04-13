//
// Created by dbusn on 4/11/2026.
//

#include <netinet/in.h>
#include <iostream>
#include "ByteProcessor.h"

void ByteProcessor::listenForInputStream(int port) {
    struct sockaddr_in address;
    socklen_t addrLen = sizeof(address);

    // Create a TCP socket using IPv4 addresses
    this->hostFd = socket(AF_INET, SOCK_STREAM, 0);
    if (this->hostFd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind to the given port
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = INADDR_ANY; // bind to any address on this host

    if (bind(this->hostFd, (struct sockaddr*) &address, sizeof(address)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for a connection from the stream
    std::cout << "Waiting for connection..." << std::endl;
    if (listen(this->hostFd, 1) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept the connection
    this->clientFd = accept(this->hostFd, (struct sockaddr*) &address, &addrLen);
    if (this->clientFd < 0) {
        perror("accept");
        exit(1);
    }
    this->isConnectedFlag = true;
}

/**
 * Efficiency and consistency centric loop to:
 *  - Read lots of data from the stream into a big buffer
 *  - For each byte in the buffer, check validity and add to an atomic running count
 */
void ByteProcessor::doProcessing(int port, std::atomic<unsigned long long> &runningTotal, std::atomic<unsigned long long> &numInvalid, std::atomic<unsigned long long> &totalOperations) {
    // Set up the socket first
    this->listenForInputStream(port);

    unsigned char buf[BUF_SIZE];
    while (true) {
        // Read from the socket
        int bytesRead = recv(this->clientFd, buf, BUF_SIZE, 0);

        // End the process when the stream stops
        if (bytesRead <= 0)
            exit(0);

        // runningTotal and numInvalid live in memory, so let's keep this iteration's sums in local variables so the compiler keeps them in registers
        int localSum = 0;
        int localInvalidCount = 0;

        // For each byte we received, either add it to the total if valid, or increment invalid count
        for (int curByte = 0; curByte < bytesRead; curByte++) {
            unsigned char distanceFromAsciiZero = buf[curByte] - '0';
            if (distanceFromAsciiZero <= 9) {
                //std::cout << "added " << ((int)distanceFromAsciiZero) << std::endl;
                localSum += distanceFromAsciiZero;
            }
            else
                localInvalidCount++;
        }

        // Add this iteration's sums to our atomic counts
        runningTotal += localSum;
        numInvalid += localInvalidCount;
        totalOperations += bytesRead;
    }
}

ByteProcessor::ByteProcessor(std::atomic<bool> &isConnectedFlag) : isConnectedFlag(isConnectedFlag) {}
