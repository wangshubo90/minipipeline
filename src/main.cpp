#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <memory>

#include "ThreadSafeQueue.h"
#include "ImageProcessor.h"
#include "ConcreteProcessors.h"
#include "Producer.h"
#include "Worker.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_dir> <output_dir>" << std::endl;
        return 1;
    }

    std::string inputDir = argv[1];
    std::string outputDir = argv[2];

    const int num_workers = 4;

    ThreadSafeQueue<std::string> queue;
    std::vector<std::unique_ptr<ImageProcessor>> processors;
    processors.push_back(std::make_unique<GrayscaleProcessor>());
    processors.push_back(std::make_unique<BlurProcessor>());

    Producer producer(queue, inputDir, num_workers);
    std::thread producerThread(&Producer::run, &producer);

    std::vector<std::thread> workerThreads;
    for (int i = 0; i < num_workers; ++i) {
        Worker worker(queue, processors);
        workerThreads.emplace_back(&Worker::run, std::move(worker));
    }

    producerThread.join();
    for (auto& t : workerThreads) {
        t.join();
    }

    return 0;
}