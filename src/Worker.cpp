#include "Worker.h"
#include <iostream>

Worker::Worker(ThreadSafeQueue<std::string>& queue, std::vector<std::unique_ptr<ImageProcessor>>& processors)
    : queue_(queue), processors_(processors) {}

void Worker::run() {
    while (true) {
        std::string filePath;
        queue_.pop(filePath);

        if (filePath.empty()) {
            break;
        }

        int width = 1920;
        int height = 1080;
        int channels = 3;
        size_t size = width * height * channels;
        unsigned char* data = new unsigned char[size];
        // Fill with some dummy data
        for(size_t i = 0; i < size; ++i) data[i] = i % 256;

        ImageData img{filePath, data, width, height, channels};
        for (const auto& processor : processors_) {
            processor->process(img);
        }
        delete[] data;
    }
}
