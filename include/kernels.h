#ifndef KERNELS_H
#define KERNELS_H

#include "ImageProcessor.h"

void launch_grayscale_kernel(ImageData& img);
void launch_blur_kernel(ImageData& img);

#endif // KERNELS_H
