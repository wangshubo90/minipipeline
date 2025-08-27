#ifndef IMAGE_PROCESSOR_H
#define IMAGE_PROCESSOR_H

#include <string>

struct ImageData {
    std::string filePath;
    unsigned char* data; // Image data
    int width, height, channels;
};

class ImageProcessor {
public:
    virtual ~ImageProcessor() = default;
    virtual void process(ImageData& img) = 0;
};

#endif // IMAGE_PROCESSOR_H
