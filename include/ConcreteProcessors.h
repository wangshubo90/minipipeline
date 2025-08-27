#ifndef CONCRETE_PROCESSORS_H
#define CONCRETE_PROCESSORS_H

#include "ImageProcessor.h"
#include <iostream>
#include <thread>
#include <chrono>

class GrayscaleProcessor : public ImageProcessor {
public:
    void process(ImageData& img) override;
};

class BlurProcessor : public ImageProcessor {
public:
    void process(ImageData& img) override;
};

#endif // CONCRETE_PROCESSORS_H
