#include<stdio.h>
#include<stdlib.h>

// OpenCL headers
#include<CL/opencl.h>

// Global Variables
const int iNumberOfArraysElement = 5;

cl_platform_id oclPlatformID;
cl_device_id oclDeviceID;

cl_context oclContext;
cl_command_queue oclCommandQueue;

cl_program oclProgram;
cl_kernel oclKernel;

float *hostInput1 = NULL;
float *hostInput2 = NULL;
float *hostOutput = NULL;

cl_mem deviceInput1 = NULL;
cl_mem deviceInput2 = NULL;
cl_mem deviceOutput = NULL;

// OpenCL kernel

const char* oclSource = 
"__kernel void vecAddGPU(__global float *in1, __global float *in2, __global float *out, int len)" \
"{"\
"int i = get_global_id(0);"\
"if(i < len)"\
"{"\
"out[i] = in1[i] + in2[i];"\
"}"\
"}";

int main(void)
{
    void cleanup(void);

    int size = iNumberOfArraysElement * sizeof(float);

    cl_int result;

    //code
    // host memory allocation

    hostInput1 = (float*)malloc(size);
    if(hostInput1 == NULL)
    {
        printf("Host Memory allocation is failed for hostInput1 array.\n");
        cleanup();
        exit(EXIT_FAILURE);
    }

    hostInput2 = (float*)malloc(size);
    if(hostInput2 == NULL)
    {
        printf("Host Memory allocation is failed for hostInput2 array.\n");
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

    // filling values into host arrays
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
    oclKernel = clCreateKernel(oclProgram, "vecAddGPU", &result);
    if(result != CL_SUCCESS)
    {
        printf("clCreatekernel() Failed : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // device Memory allocation
    deviceInput1 = clCreateBuffer(oclContext, CL_MEM_READ_ONLY, size, NULL, &result);

    if(result != CL_SUCCESS)
    {
        printf("clCreateBuffer() failed for 1st Input array: %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    deviceInput2 = clCreateBuffer(oclContext, CL_MEM_READ_ONLY, size, NULL, &result);

    if(result != CL_SUCCESS)
    {
        printf("clCreateBuffer() failed for 2nd Input array: %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    deviceOutput = clCreateBuffer(oclContext, CL_MEM_READ_ONLY, size, NULL, &result);

    if(result != CL_SUCCESS)
    {
        printf("clCreateBuffer() failed for Output array: %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 0th argument ie deviceInput1
    result = clSetKernelArg(oclKernel,0,sizeof(cl_mem), (void *)&deviceInput1);

    if(result != CL_SUCCESS)
    {
        printf("clSetKernelArg() failed for 1st argument : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 1st argument ie deviceInput2
    result = clSetKernelArg(oclKernel,1,sizeof(cl_mem), (void *)&deviceInput2);

    if(result != CL_SUCCESS)
    {
        printf("clSetKernelArg() failed for 2nd argument : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 2nd argument ie deviceOutput
    result = clSetKernelArg(oclKernel,2,sizeof(cl_mem), (void *)&deviceOutput);

    if(result != CL_SUCCESS)
    {
        printf("clSetKernelArg() failed for 3rd argument : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // set 0 based 4rd argument ie deviceInput2
    result = clSetKernelArg(oclKernel,3,sizeof(cl_int), (void *)&iNumberOfArraysElement);

    if(result != CL_SUCCESS)
    {
        printf("clSetKernelArg() failed for 4th argument : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }


    result = clEnqueueWriteBuffer(oclCommandQueue, deviceInput1, CL_FALSE, 0, size, hostInput1, 0, NULL,NULL);
    if(result != CL_SUCCESS)
    {
        printf("clEnqueueWriteBuffer() Failed for 1st Input Device Buffer : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    result = clEnqueueWriteBuffer(oclCommandQueue, deviceInput2, CL_FALSE,0, size, hostInput2, 0, NULL, NULL);
    if(result != CL_SUCCESS)
    {
        printf("clEnqueueWriteBuffer() Failed for 2nd Input Device Buffer : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }


    // kernel Configuration
    size_t global_size = 5;
    result = clEnqueueNDRangeKernel(oclCommandQueue, oclKernel, 1, NULL, &global_size, NULL, 0, NULL, NULL);

    if(result != CL_SUCCESS)
    {
        printf("clEnqueueNDRangeKernel() failed : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    clFinish(oclCommandQueue);

    result = clEnqueueReadBuffer(oclCommandQueue, deviceOutput, CL_TRUE, 0, size, hostOutput, 0, NULL, NULL);
    if(result != CL_SUCCESS)
    {
        printf("clEnqueueReadBuffer() failed : %d\n",result);
        cleanup();
        exit(EXIT_FAILURE);
    }

    // display results
    int i;
    for(i = 0; i < iNumberOfArraysElement; i++)
    {
        printf("%f + %f = %f\n",hostInput1[i], hostInput2[i], hostOutput[i]);
    }

    cleanup();

    return 0;
}

void cleanup(void)
{
    // code
    if(deviceOutput)
    {
        clReleaseMemObject(deviceOutput);
        deviceOutput = NULL;
    }
        
    if(deviceInput2)
    {
        clReleaseMemObject(deviceInput2);
        deviceInput2 = NULL;
    }
        
    if(deviceInput1)
    {
        clReleaseMemObject(deviceInput1);
        deviceInput1 = NULL;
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

/*
    Commands: Windows
    1) Compilation: -> cl /c HelloOpenCL.c /I"C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v13.4\include"
    2) Linking: -> link HelloOpenCL.obj /LIBPATH:"C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v13.4\lib\x64" OpenCL.lib /OUT:HelloOpenCL.exe

    Command Mac:
    clang HelloOpenCL.c -I/opt/homebrew/opt/opencl-headers/include -framework OpenCL -o HelloOpenCL
*/