#ifndef PRODUCER_H
#define PRODUCER_H

#include "ThreadSafeQueue.h"
#include <string>

class Producer {
public:
    Producer(ThreadSafeQueue<std::string>& queue, const std::string& inputDir, int numWorkers);
    void run();

private:
    ThreadSafeQueue<std::string>& queue_;
    std::string inputDir_;
    int numWorkers_;
};

#endif // PRODUCER_H