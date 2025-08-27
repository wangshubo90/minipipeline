#include "kernels.h"
#include "kernels.cuh"
#include <iostream>

__global__ void grayscale_kernel(unsigned char* data, int width, int height, int channels) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x < width && y < height) {
        int idx = (y * width + x) * channels;
        unsigned char r = data[idx];
        unsigned char g = data[idx + 1];
        unsigned char b = data[idx + 2];
        unsigned char gray = 0.299f * r + 0.587f * g + 0.114f * b;
        data[idx] = gray;
        data[idx + 1] = gray;
        data[idx + 2] = gray;
    }
}

__global__ void blur_kernel(const unsigned char* input, unsigned char* output, int width, int height, int channels) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x < width && y < height) {
        float r = 0, g = 0, b = 0;
        int count = 0;
        for (int j = -1; j <= 1; ++j) {
            for (int i = -1; i <= 1; ++i) {
                int nx = x + i;
                int ny = y + j;
                if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                    int idx = (ny * width + nx) * channels;
                    r += input[idx];
                    g += input[idx + 1];
                    b += input[idx + 2];
                    count++;
                }
            }
        }
        int idx = (y * width + x) * channels;
        output[idx] = r / count;
        output[idx + 1] = g / count;
        output[idx + 2] = b / count;
    }
}


void launch_grayscale_kernel(ImageData& img) {
    std::cout << "Launching grayscale kernel for " << img.filePath << std::endl;
    size_t size = img.width * img.height * img.channels;
    unsigned char* d_data;
    cudaMalloc(&d_data, size);
    cudaMemcpy(d_data, img.data, size, cudaMemcpyHostToDevice);

    dim3 threadsPerBlock(16, 16);
    dim3 numBlocks((img.width + threadsPerBlock.x - 1) / threadsPerBlock.x, (img.height + threadsPerBlock.y - 1) / threadsPerBlock.y);

    grayscale_kernel<<<numBlocks, threadsPerBlock>>>(d_data, img.width, img.height, img.channels);

    cudaDeviceSynchronize();
    cudaMemcpy(img.data, d_data, size, cudaMemcpyDeviceToHost);
    cudaFree(d_data);
}

void launch_blur_kernel(ImageData& img) {
    std::cout << "Launching blur kernel for " << img.filePath << std::endl;
    size_t size = img.width * img.height * img.channels;
    unsigned char* d_input;
    unsigned char* d_output;
    cudaMalloc(&d_input, size);
    cudaMalloc(&d_output, size);
    cudaMemcpy(d_input, img.data, size, cudaMemcpyHostToDevice);

    dim3 threadsPerBlock(16, 16);
    dim3 numBlocks((img.width + threadsPerBlock.x - 1) / threadsPerBlock.x, (img.height + threadsPerBlock.y - 1) / threadsPerBlock.y);

    blur_kernel<<<numBlocks, threadsPerBlock>>>(d_input, d_output, img.width, img.height, img.channels);

    cudaDeviceSynchronize();
    cudaMemcpy(img.data, d_output, size, cudaMemcpyDeviceToHost);
    cudaFree(d_input);
    cudaFree(d_output);
}