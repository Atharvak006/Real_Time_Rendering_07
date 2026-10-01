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

// CPU/Host arrays
float* hostInput1 = NULL;
float* hostInput2 = NULL;
float* hostOutput = NULL;

// Device Arrays
float* deviceInput1 = NULL;
float* deviceInput2 = NULL;
float* deviceOutput = NULL;

// global Variables
const int iNumberOfArrayElements = 5;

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

    // Filling values into host arrays
    hostInput1[0] = 101.0f;
    hostInput1[1] = 102.0f;
    hostInput1[2] = 103.0f;
    hostInput1[3] = 104.0f;
    hostInput1[4] = 105.0f;

    hostInput2[0] = 201.0f;
    hostInput2[1] = 202.0f;
    hostInput2[2] = 203.0f;
    hostInput2[3] = 204.0f;
    hostInput2[4] = 205.0f;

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
    dim3 dimGrid = dim3(iNumberOfArrayElements,1,1);
    dim3 dimBlock = dim3(1,1,1);

    // CUDA Kernel for Vector Addition
    
    vecAddGPU <<<dimGrid, dimBlock>>> (deviceInput1, deviceInput2, deviceOutput, iNumberOfArrayElements);
    
    result = cudaMemcpy(hostOutput,deviceOutput,size,cudaMemcpyDeviceToHost);

    if(result != cudaSuccess)
    {
        printf("Device to host Data copy is failed for hostOutput array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    for(int i = 0; i < iNumberOfArrayElements; i++)
    {
        printf("%f + %f = %f\n",hostInput1[i],hostInput2[i],hostOutput[i]);
    }

    cleanup();

    return(0);
    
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
