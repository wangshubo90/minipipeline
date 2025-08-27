#include <gtest/gtest.h>
#include "kernels.cuh"
#include <cuda_runtime.h>

TEST(GrayscaleKernelTest, BasicConversion) {
    // 1. Set Up
    int width = 2;
    int height = 1;
    int channels = 3;
    size_t size = width * height * channels;

    // Host data (e.g., one red pixel, one blue pixel)
    unsigned char h_input[] = {255, 0, 0, 0, 0, 255};
    unsigned char h_output[size];

    // Expected output (calculated manually)
    // Y = 0.299*R + 0.587*G + 0.114*B
    // For red (255,0,0): Y = 76.245 -> 76
    // For blue (0,0,255): Y = 29.07 -> 29
    unsigned char h_expected[] = {76, 76, 76, 29, 29, 29};

    // Allocate device memory and copy data (error handling omitted for brevity)
    unsigned char *d_data;
    cudaMalloc(&d_data, size);
    cudaMemcpy(d_data, h_input, size, cudaMemcpyHostToDevice);

    // 2. Execute
    dim3 threadsPerBlock(2, 1);
    dim3 numBlocks(1, 1);
    grayscale_kernel<<<numBlocks, threadsPerBlock>>>(d_data, width, height, channels);
    cudaDeviceSynchronize();

    // 3. Verify
    cudaMemcpy(h_output, d_data, size, cudaMemcpyDeviceToHost);
    for (size_t i = 0; i < size; ++i) {
        ASSERT_EQ(h_output[i], h_expected[i]);
    }

    // 4. Tear Down
    cudaFree(d_data);
}
