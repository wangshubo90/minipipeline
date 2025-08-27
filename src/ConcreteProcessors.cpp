#include "ConcreteProcessors.h"
#include "kernels.h"

void GrayscaleProcessor::process(ImageData& img) {
    launch_grayscale_kernel(img);
}

void BlurProcessor::process(ImageData& img) {
    launch_blur_kernel(img);
}