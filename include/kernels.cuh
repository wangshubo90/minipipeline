#ifndef KERNELS_CUH
#define KERNELS_CUH

#include "ImageProcessor.h"

__global__ void grayscale_kernel(unsigned char* data, int width, int height, int channels);
__global__ void blur_kernel(const unsigned char* input, unsigned char* output, int width, int height, int channels);

#endif // KERNELS_CUH
