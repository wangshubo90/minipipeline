#include "Producer.h"
#include <iostream>

Producer::Producer(ThreadSafeQueue<std::string>& queue, const std::string& inputDir, int numWorkers)
    : queue_(queue), inputDir_(inputDir), numWorkers_(numWorkers) {}

void Producer::run() {
    for (int i = 0; i < 10; ++i) {
        std::string filePath = inputDir_ + "/image_" + std::to_string(i) + ".jpg";
        queue_.push(filePath);
    }
    // Signal that the producer is done by pushing a special value for each worker
    for (int i = 0; i < numWorkers_; ++i) {
        queue_.push("");
    }
}