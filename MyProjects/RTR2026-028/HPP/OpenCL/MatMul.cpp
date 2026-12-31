#include<stdio.h>
#include<math.h>
#include<stdlib.h>

// OpenCL headers
#include<CL/opencl.h>

#include "helper_timer.h"

// Macros
#define BLOCK_WIDTH 64

// Global Variables
cl_platform_id oclPlatformID;
cl_device_id oclDeviceID;

cl_context oclContext;
cl_command_queue oclCommandQueue;

cl_program oclProgram;
cl_kernel oclKernel;

int *hostA = NULL;
int *hostB = NULL;
int *hostC = NULL;
int *gold = NULL;

cl_mem deviceA = NULL;
cl_mem deviceB = NULL;
cl_mem deviceC = NULL;

float timeOnCPU = 0.0f;
float timeOnGPU = 0.0f;

// OpenCL kernel

const char* oclSource = 
"__kernel void matMulGPU(__global int *A, __global int *B, __global int *C, int numARows, int numAColumns, int numBColumns, int numCColumns)" \
"{"\
"int row = get_global_id(0);" \
"int column = get_global_id(1);" \
"if((row < numARows) && (column < numBColumns))" \
"{"\
"int value = 0;"\
"for(int k = 0; k < numAColumns; k++)"\
"{"\
"int a = A[row * numAColumns + k];"\
"int b = B[k * numBColumns + column];"\
"value += a * b;"\
"}"\
"C[row * numCColumns + column] = value;"\
"}"\
"}";



int main(void)
{
    // Function Declarations
    void InitA(int *data, int, int);
    void InitB(int *data, int, int);
    void matMulCPU(int*, int*, int*, int, int, int, int);
    void cleanup(void);

    // variables declaration
    int numARows = BLOCK_WIDTH;
    int numAColumns = BLOCK_WIDTH;
    int numBColumns = BLOCK_WIDTH;
    int numBRows = BLOCK_WIDTH;

    int numCRows = numARows;
    int numCColumns = numBColumns;

    int numGoldRows = numARows;
    int numGoldColumns = numBColumns;

    int sizeA = numARows * numAColumns * sizeof(int);
    int sizeB = numBRows * numBColumns * sizeof(int);
    int sizeC = numCRows * numCColumns * sizeof(int);
    int sizeGold = numGoldRows * numGoldColumns * sizeof(int);

    cl_int result;

    //code
    // host memory allocation

    hostA = (int *)malloc(sizeA);
    if(hostA == NULL)
    {
        printf("Host Memory allocation is failed for hostA matrix.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    hostB = (int *)malloc(sizeB);
    if(hostB == NULL)
    {
        printf("Host Memory allocation is failed for hostB matrix.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    hostC = (int *)malloc(sizeC);
    if(hostB == NULL)
    {
        printf("Host Memory allocation is failed for hostC matrix.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    gold = (int *)malloc(sizeGold);
    if(gold == NULL)
    {
        printf("Host Memory allocation is failed for gold matrix.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    // printing matrix dimensions and sizes;

    printf("The dimensions of matrix 'hostA' are : %d x %d\n",numARows, numAColumns);
    printf("The dimensions of matrix 'hostB' are : %d x %d\n",numBRows, numBColumns);
    printf("The dimensions of matrix 'hostC' are : %d x %d\n",numCRows, numCColumns);
    printf("The dimensions of matrix 'Gold' are : %d x %d\n",numGoldRows, numGoldColumns);

    printf("Size of matrix hostA = %d\n",sizeA);
    printf("Size of matrix hostB = %d\n",sizeB);
    printf("Size of matrix hostC = %d\n",sizeC);

    printf("Size of matrix gold = %d\n",sizeGold);

    // filling source matrices
    InitA(hostA, numARows, numAColumns);
    InitB(hostB, numBRows, numBColumns);


    // get OpenCL supporting platform's ID
    result = clGetPlatformIDs(1, &oclPlatformID, NULL);
    if(result != CL_SUCCESS)
    {
        printf("clGetPlatformIDs() Failed : %d\n", result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // get OpenCL supporting CPU Device's ID
    result = clGetDeviceIDs(oclPlatformID, CL_DEVICE_TYPE_GPU, 1, &oclDeviceID, NULL);
    if(result != CL_SUCCESS)
    {
        printf("clGetDeviceIDs() Failed : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // create OpenCL compute context
    oclContext = clCreateContext(NULL, 1, &oclDeviceID, NULL, NULL, &result);
    if(result != CL_SUCCESS)
    {
        printf("clCreateContext() Failed : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // create Command queue
    oclCommandQueue = clCreateCommandQueue(oclContext, oclDeviceID, 0, &result);
    if(result != CL_SUCCESS)
    {
        printf("clCreateCommandQueue() failed : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // create OpenCL program from .cl
    oclProgram = clCreateProgramWithSource(oclContext, 1, (const char **)&oclSource, NULL, &result);

    if(result != CL_SUCCESS)
    {
        printf("clCreateProgramWithSource() failed : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    //build OpenCL program
    result = clBuildProgram(oclProgram,0,NULL,NULL,NULL,NULL);

    if(result != CL_SUCCESS)
    {
        size_t len;
        char buffer[2048];
        clGetProgramBuildInfo(oclProgram, oclDeviceID, CL_PROGRAM_BUILD_LOG, sizeof(buffer), buffer, &len);
        printf("Program Build Log: %s\n",buffer);
        printf("clBuildProgram() Failed : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // create OPenCL kernel By passing kernel function name that we used in .cl file
    oclKernel = clCreateKernel(oclProgram, "matMulGPU", &result);
    if(result != CL_SUCCESS)
    {
        printf("clCreatekernel() Failed : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // device Memory allocation
    deviceA = clCreateBuffer(oclContext, CL_MEM_READ_ONLY, sizeA, NULL, &result);

    if(result != CL_SUCCESS)
    {
        printf("clCreateBuffer() failed for 1st Input matrix: %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    deviceB = clCreateBuffer(oclContext, CL_MEM_READ_ONLY, sizeB, NULL, &result);

    if(result != CL_SUCCESS)
    {
        printf("clCreateBuffer() failed for 2nd Input matrix: %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    deviceC = clCreateBuffer(oclContext, CL_MEM_READ_ONLY, sizeC, NULL, &result);

    if(result != CL_SUCCESS)
    {
        printf("clCreateBuffer() failed for Output matrix: %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 0th argument ie deviceA
    result = clSetKernelArg(oclKernel,0,sizeof(cl_mem), (void *)&deviceA);

    if(result != CL_SUCCESS)
    {
        printf("clSetKernelArg() failed for 1st argument : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 1st argument ie deviceB
    result = clSetKernelArg(oclKernel,1,sizeof(cl_mem), (void *)&deviceB);

    if(result != CL_SUCCESS)
    {
        printf("clSetKernelArg() failed for 2nd argument : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 2nd argument ie deviceC
    result = clSetKernelArg(oclKernel,2,sizeof(cl_mem), (void *)&deviceC);

    if(result != CL_SUCCESS)
    {
        printf("clSetKernelArg() failed for 3rd argument : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 4rd argument ie numARows
    result = clSetKernelArg(oclKernel,3,sizeof(cl_int), (void *)&numARows);

    if(result != CL_SUCCESS)
    {
        printf("clSetKernelArg() failed for 4th argument : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 4th argument ie numAColumns
    result = clSetKernelArg(oclKernel,4,sizeof(cl_int), (void *)&numAColumns);

    if(result != CL_SUCCESS)
    {
        printf("clSetKernelArg() failed for 4th argument : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 5th argument ie numBColumns
    result = clSetKernelArg(oclKernel,5,sizeof(cl_int), (void *)&numBColumns);

    if(result != CL_SUCCESS)
    {
        printf("clSetKernelArg() failed for 5th argument : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 4th argument ie numCColumns
    result = clSetKernelArg(oclKernel,6,sizeof(cl_int), (void *)&numCColumns);

    if(result != CL_SUCCESS)
    {
        printf("clSetKernelArg() failed for 4th argument : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }


    result = clEnqueueWriteBuffer(oclCommandQueue, deviceA, CL_FALSE, 0, sizeA, hostA, 0, NULL,NULL);
    if(result != CL_SUCCESS)
    {
        printf("clEnqueueWriteBuffer() Failed for 1st Input Device Buffer : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    result = clEnqueueWriteBuffer(oclCommandQueue, deviceB, CL_FALSE,0, sizeB, hostB, 0, NULL, NULL);
    if(result != CL_SUCCESS)
    {
        printf("clEnqueueWriteBuffer() Failed for 2nd Input Device Buffer : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }


    // kernel Configuration
    size_t globalWorkSize[2];
    globalWorkSize[0] = BLOCK_WIDTH;
    globalWorkSize[1] = BLOCK_WIDTH;

    // Start Timer
    StopWatchInterface* timer = NULL;
    sdkCreateTimer(&timer);
    sdkStartTimer(&timer);

    result = clEnqueueNDRangeKernel(oclCommandQueue, oclKernel, 2, NULL, globalWorkSize, NULL, 0, NULL, NULL);

    if(result != CL_SUCCESS)
    {
        printf("clEnqueueNDRangeKernel() failed : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    clFinish(oclCommandQueue);

    // stop timer
    sdkStopTimer(&timer);
    timeOnGPU = sdkGetTimerValue(&timer);
    sdkDeleteTimer(&timer);


    result = clEnqueueReadBuffer(oclCommandQueue, deviceC, CL_TRUE, 0, sizeC, hostC, 0, NULL, NULL);
    if(result != CL_SUCCESS)
    {
        printf("clEnqueueReadBuffer() failed : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    matMulCPU(hostA, hostB, gold, numARows, numAColumns, numBColumns, numCColumns);

    const float epsilon = 0.000001f;

    int breakValue = -1;
    bool bAccuracy = true;

    for(int i = 0; i <  numCRows * numCColumns; i++)
    {
        int val1 = gold[i];
        int val2 = hostC[i];

        if(val1 != val2)
        {
            bAccuracy = false;
            breakValue = i;
            break;
        }
    }

    char str[128];

    if(bAccuracy == false)
    {
        sprintf(str, "Comparison of CPU and GPU Matrix multiplication is not accurate at array index %d", breakValue);
    }
    else
    {
        sprintf(str, "Comparison of CPU and GPU Matrix multiplication is accurate");
    }

    printf("Time taken for vector addition on CPU = %.6f\n", timeOnCPU);
    printf("Time taken for vector addition on GPU = %.6f\n", timeOnGPU);
    printf("%s\n",str);

    // Cleanup
    cleanup();

    return 0;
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

void InitA(int *data, int row, int col)
{
    int num = 1;

    for(int i = 0; i < row; i++)
    {
        for(int j = 0; j < col; j++)
        {
            *(data + i * col + j) = num;
            num++;
        }
    }
}

void InitB(int *data, int row, int col)
{
    int num = BLOCK_WIDTH;

    for(int i = 0; i < row; i++)
    {
        for(int j = 0; j < col; j++)
        {
            *(data + i * col + j) = num;
            num--;
        }
    }
}

void matMulCPU(int *A, int *B, int *C, int numARows, int numAColumns, int numBColumns, int numCColumns)
{
    StopWatchInterface* timer = NULL;
    sdkCreateTimer(&timer);
    sdkStartTimer(&timer);

    for(int i = 0; i < numARows; i++)
    {
        for(int j = 0; j < numBColumns; j++)
        {
            int value = 0.0f;
            for(int k = 0; k < numAColumns; k++)
            {
                int a = A[i * numAColumns + k];
                int b = B[k * numBColumns + j];
                value += a * b;
            }
            C[i * numCColumns + j] = value;
        }
    }

    sdkStopTimer(&timer);
    timeOnCPU = sdkGetTimerValue(&timer);
    sdkDeleteTimer(&timer);

    timer = NULL;
}

void cleanup(void)
{
    // code
    if(deviceC)
    {
        clReleaseMemObject(deviceC);
        deviceC = NULL;
    }
        
    if(deviceB)
    {
        clReleaseMemObject(deviceB);
        deviceB = NULL;
    }
        
    if(deviceA)
    {
        clReleaseMemObject(deviceA);
        deviceA = NULL;
    }

    if(oclKernel)
    {
        clReleaseKernel(oclKernel);
        oclKernel = NULL;
    }

    if(oclProgram)
    {
        clReleaseProgram(oclProgram);
        oclProgram = NULL;
    }

    if(oclCommandQueue)
    {
        clReleaseCommandQueue(oclCommandQueue);
        oclCommandQueue = NULL;
    }

    if(oclContext)
    {
        clReleaseContext(oclContext);
        oclContext = NULL;
    }

    if(gold)
    {
        free(gold);
        gold = NULL;
    }

    if(hostC)
    {
        free(hostC);
        hostC = NULL;
    }

    if(hostB)
    {
        free(hostB);
        hostB = NULL;
    }
    
    if(hostA)
    {
        free(hostA);
        hostA = NULL;
    }
}

/*
    command : clang++ MatMul.cpp -I/opt/homebrew/opt/opencl-headers/include -framework OpenCL -o MatMul

    command to supress the warning -> clang++ MatMul.cpp -I/opt/homebrew/opt/opencl-headers/include -framework OpenCL -Wno-everything -o MatMul
*/