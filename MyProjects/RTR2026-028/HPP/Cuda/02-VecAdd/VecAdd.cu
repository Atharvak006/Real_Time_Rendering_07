/*

Steps/Algorithm

1. General Header File Declarations
2. Cuda Header File Declarations
3. Global Variable Declarations
4. Cuda kernel Defination
5. Entry Point Function
6. Local Function user defined function declarations
7. Memory Allocation For host/CPU arrays
8. Initialisation of host/CPU arrays
9. Device memory Allocation of device arrays
10. Copying data from host input arrays to host 
11. Grid and block configuration
12. Call to cuda kernel
13. Getting output data to host output
14. Displaying the result
15. Call to clean up function
16. Defination of clean up function.

*/

//Header files
#include<stdio.h>

// cuda Headers
#include<cuda.h>

#include "helper_timer.h"

// CPU/Host arrays
float* hostInput1 = NULL;
float* hostInput2 = NULL;
float* hostOutput = NULL;
float* gold = NULL;

// Device Arrays
float* deviceInput1 = NULL;
float* deviceInput2 = NULL;
float* deviceOutput = NULL;

float timeOnCPU = 0.0f;
float timeOnGPU = 0.0f;

// global Variables
const int iNumberOfArrayElements = 11444777;

// CUDA Kernel defination

/*
   __global__ is Cuda specifier -> call in host and run on device(GPU)
   __host__ is also cuda Specifier  -> call in host and run on host
   __device__ is also cuda specifier -> call in device(GPU) and run on device(GPU)
*/

__global__ void vecAddGPU(float* input1, float* input2, float* output, int len)
{
    // Code

    // row * width + column
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if(i < len)
    {
        output[i] = input1[i] + input2[i];
    }
}


// Entry Point function
int main(void)
{
    // Function declaration
    void fillFloatArrayWithRandomNumbers(float*, int);
    void vecAddCPU(const float*, const float*, float*, int);
    void cleanup(void);

    // Variable Declarations
    int size = iNumberOfArrayElements * sizeof(float);
    cudaError_t result = cudaSuccess;

    // code
    // Host memory allocation
    hostInput1 = (float*)malloc(size);

    if(hostInput1 == NULL)
    {
        printf("Host Memory allocation is failed for hostinput1 array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    hostInput2 = (float*)malloc(size);

    if(hostInput2 == NULL)
    {
        printf("Host Memory allocation is failed for hostinput2 array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    hostOutput = (float*)malloc(size);

    if(hostOutput == NULL)
    {
        printf("Host Memory allocation is failed for hostOutput array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    gold = (float*)malloc(size);

    if(gold == NULL)
    {
        printf("Host Memory allocation is failed for gold array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }


    // Filling values into host arrays
    fillFloatArrayWithRandomNumbers(hostInput1,iNumberOfArrayElements);
    fillFloatArrayWithRandomNumbers(hostInput2,iNumberOfArrayElements);

    // Device Memory Allocation
    // vRam madhe memory milnar because we are using cudaMalloc
    // address is holding another address hence void**
    result = cudaMalloc((void**)&deviceInput1, size);

    if(result != cudaSuccess)
    {
        printf("Device Memory allocation is failed for deviceInput1 array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    result = cudaMalloc((void**)&deviceInput2, size);

    if(result != cudaSuccess)
    {
        printf("Device Memory allocation is failed for deviceInput2 array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }
    
    result = cudaMalloc((void**)&deviceOutput, size);

    if(result != cudaSuccess)
    {
        printf("Device Memory allocation is failed for deviceOutput array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Copy Data from host arrays into device arrays
    
    //                  destination , Source,  how much , host to device(flow)   
    result = cudaMemcpy(deviceInput1, hostInput1,size,cudaMemcpyHostToDevice);

    if(result != cudaSuccess)
    {
        printf("Host to device data copy failed for deviceInput1 array\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    //                  destination , Source,  how much , host to device(flow)   
    result = cudaMemcpy(deviceInput2, hostInput2,size,cudaMemcpyHostToDevice);

    if(result != cudaSuccess)
    {
        printf("Host to device data copy failed for deviceInput2 array\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    // thread -> block -> grid

    // Create 5 blocks in x axis
    dim3 dimGrid = dim3((int)ceil((float)iNumberOfArrayElements / (float)256.0f),1,1);
    dim3 dimBlock = dim3(256,1,1);

    StopWatchInterface* timer = NULL;
    sdkCreateTimer(&timer);
    sdkStartTimer(&timer);

    // CUDA Kernel for Vector Addition call
    vecAddGPU <<<dimGrid, dimBlock>>> (deviceInput1, deviceInput2, deviceOutput, iNumberOfArrayElements);
    
    sdkStopTimer(&timer);
    timeOnGPU = sdkGetTimerValue(&timer);
    sdkDeleteTimer(&timer);
    timer = NULL;

    result = cudaMemcpy(hostOutput,deviceOutput,size,cudaMemcpyDeviceToHost);

    if(result != cudaSuccess)
    {
        printf("Device to host Data copy is failed for hostOutput array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    // vector addition on host

    vecAddCPU(hostInput1,hostInput2, gold, iNumberOfArrayElements);

    // comparison
    const float epsilon = 0.000001f;
    int breakValue = -1;
    bool bAccuracy = true;

    for(int i = 0; i < iNumberOfArrayElements; i++)
    {
        float val1 = gold[i];
        float val2 = hostOutput[i];

        if(fabs(val1 - val2) > epsilon)
        {
            bAccuracy = false;
            breakValue = i;
            break;
        }
    }

    char str[128];

    if(bAccuracy == false)
    {
        sprintf(str,"Comparison of CPU and GPU Vector Addition is not within accuracy of 0.000001 at array index %d",breakValue);
    }
    else
    {
        sprintf(str,"Comparison of CPU and GPU Vector Addition is within accuracy of 0.000001");
    }

    // Output
    printf("Array1 begins from 0th index %.6f to %dth index %.6f\n",hostInput1[0], iNumberOfArrayElements - 1, hostInput1[iNumberOfArrayElements - 1]);
    printf("Array2 begins from 0th index %.6f to %dth index %.6f\n",hostInput2[0], iNumberOfArrayElements - 1, hostInput2[iNumberOfArrayElements - 1]);


    printf("CUDA Kernel Grid Dimension = %d, %d, %d and Block dimension = %d, %d, %d\n",dimGrid.x, dimGrid.y, dimGrid.z, dimBlock.x, dimBlock.y, dimBlock.z);

    printf("Output begins from 0th index %.6f to %dth index %.6f\n",hostOutput[0], iNumberOfArrayElements - 1, hostOutput[iNumberOfArrayElements - 1]);
    printf("Time taken for vector addition on CPU = %.6f\n",timeOnCPU);
    printf("Time taken for vector addition on GPU = %.6f\n",timeOnGPU);

    cleanup();

    return(0);
    
}

void fillFloatArrayWithRandomNumbers(float* arr, int len)
{
    // code
    const float fscale = 1.0f / (float)RAND_MAX;
    for(int i = 0; i < len; i++)
    {
        arr[i] = fscale * rand();
    }
}

void vecAddCPU(const float* arr1, const float* arr2, float* out, int len)
{
    StopWatchInterface* timer = NULL;
    sdkCreateTimer(&timer);
    sdkStartTimer(&timer);

    for(int i = 0; i < len; i++)
    {
        out[i] = arr1[i] + arr2[i];
    }

    sdkStopTimer(&timer);
    timeOnCPU = sdkGetTimerValue(&timer);
    sdkDeleteTimer(&timer);
    timer = NULL;
}
void cleanup(void)
{
    // Code
    if(deviceOutput)
    {
        cudaFree(deviceOutput);
        deviceOutput = NULL;
    }

    if(deviceInput2)
    {
        cudaFree(deviceInput2);
        deviceInput2 = NULL;
    }

    if(deviceInput1)
    {
        cudaFree(deviceInput1);
        deviceInput1 = NULL;
    }

    if(gold)
    {
        cudaFree(gold);
        gold = NULL;
    }

    if(hostOutput)
    {
        free(hostOutput);
        hostOutput = NULL;
    }

    if(hostInput2)
    {
        free(hostInput2);
        hostInput2 = NULL;
    }

    if(hostInput1)
    {
        free(hostInput1);
        hostInput1 = NULL;
    }

}
