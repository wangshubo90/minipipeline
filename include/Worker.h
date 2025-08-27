#ifndef WORKER_H
#define WORKER_H

#include "ThreadSafeQueue.h"
#include "ImageProcessor.h"
#include <string>
#include <vector>
#include <memory>

class Worker {
public:
    Worker(ThreadSafeQueue<std::string>& queue, std::vector<std::unique_ptr<ImageProcessor>>& processors);
    void run();

private:
    ThreadSafeQueue<std::string>& queue_;
    std::vector<std::unique_ptr<ImageProcessor>>& processors_;
};

#endif // WORKER_H
