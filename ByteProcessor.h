//
// Created by dbusn on 4/11/2026.
//

#ifndef DOBLE_CODE_INTERVIEW_BYTEPROCESSOR_H
#define DOBLE_CODE_INTERVIEW_BYTEPROCESSOR_H


#include <string>
#include <atomic>

const int BUF_SIZE = 1024;

class ByteProcessor {
private:
    int hostFd{};
    int clientFd{};
    void listenForInputStream(int port);
    std::atomic<bool> &isConnectedFlag;
public:
    ByteProcessor(std::atomic<bool> &isConnectedFlag);
    void doProcessing(int port, std::atomic<unsigned long long> &runningTotal, std::atomic<unsigned long long> &numInvalid, std::atomic<unsigned long long> &totalOperations);
};


#endif //DOBLE_CODE_INTERVIEW_BYTEPROCESSOR_H
