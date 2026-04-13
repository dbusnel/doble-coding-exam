//
// Created by dbusn on 4/11/2026.
//

#ifndef DOBLE_CODE_INTERVIEW_STATVIEWER_H
#define DOBLE_CODE_INTERVIEW_STATVIEWER_H


#include <atomic>

class StatViewer {
private:
    std::atomic<unsigned long long> &runningTotal;
    std::atomic<unsigned long long> &numInvalid;
    std::atomic<unsigned long long> &totalBytesReadRef;
    std::atomic<int> &statDisplayDeltaMilliseconds;
public:
    void runViewer();
    StatViewer(std::atomic<int> &statDisplayDeltaRef, std::atomic<unsigned long long> &runningTotalRef,
               std::atomic<unsigned long long> &numInvalidRef, std::atomic<unsigned long long> &totalBytesReadRef);
};


#endif //DOBLE_CODE_INTERVIEW_STATVIEWER_H
