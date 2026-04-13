//
// Created by dbusn on 4/11/2026.
//

#include <chrono>
#include <thread>
#include <cstdio>
#include "StatViewer.h"

void StatViewer::runViewer() {
    unsigned long long lastTotal = 0;
    while (true)
    {
        unsigned long long curTotal = totalBytesReadRef.load();
        printf("Sum: %12llu | Invalid: %12llu | Total: %12llu | This period: %12llu \n", runningTotal.load(), numInvalid.load(), curTotal, curTotal - lastTotal);
        lastTotal = curTotal;
        std::this_thread::sleep_for(std::chrono::milliseconds(this->statDisplayDeltaMilliseconds));
    }
}

StatViewer::StatViewer(std::atomic<int> &initialStatDisplayDeltaMilliseconds, std::atomic<unsigned long long> &runningTotalRef,
                       std::atomic<unsigned long long> &numInvalidRef, std::atomic<unsigned long long> &totalBytesReadRef):
                       runningTotal(runningTotalRef), numInvalid(numInvalidRef), statDisplayDeltaMilliseconds(initialStatDisplayDeltaMilliseconds),
                       totalBytesReadRef(totalBytesReadRef) { }
