#include <iostream>
#include <vector>
#include <cstdlib>
#include <CL/cl.h>

using namespace std;

// =====================================================
// OPENCL KERNEL 1: CONVOLUTION
// =====================================================

const char* convolutionKernel = R"CLC(

__kernel void convolution(
    __global const float* input,
    __global const float* filter,
    __global float* output,
    const int width,
    const int height,
    const int filterSize)
{
    // Get the output position assigned to this work-item
    int x = get_global_id(0);
    int y = get_global_id(1);

    int outputWidth = width - filterSize + 1;
    int outputHeight = height - filterSize + 1;

    if (x < outputWidth && y < outputHeight)
    {
        float sum = 0.0f;

        // Apply filter to the image region
        for (int i = 0; i < filterSize; i++)
        {
            for (int j = 0; j < filterSize; j++)
            {
                int imageIndex =
                    (y + i) * width + (x + j);

                int filterIndex =
                    i * filterSize + j;

                sum += input[imageIndex] *
                       filter[filterIndex];
            }
        }

        // Store convolution result
        output[y * outputWidth + x] = sum;
    }
}

)CLC";


// =====================================================
// OPENCL KERNEL 2: RELU ACTIVATION
// =====================================================

const char* reluKernel = R"CLC(

__kernel void relu(
    __global const float* input,
    __global float* output,
    const int size)
{
    int id = get_global_id(0);

    if (id < size)
    {
        output[id] = fmax(input[id], 0.0f);
    }
}

)CLC";


// =====================================================
// ERROR CHECKING FUNCTION
// =====================================================

void checkError(cl_int error, const char* message)
{
    if (error != CL_SUCCESS)
    {
        cerr << message << " Error: " << error << endl;
        exit(EXIT_FAILURE);
    }
}


// =====================================================
// FUNCTION TO DISPLAY A MATRIX
// =====================================================

void displayMatrix(
    const vector<float>& matrix,
    int rows,
    int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << matrix[i * cols + j] << "\t";
        }

        cout << endl;
    }
}


// =====================================================
// MAIN FUNCTION
// =====================================================

int main()
{
    cl_int err;

    // -------------------------------------------------
    // 1. INPUT IMAGE
    // -------------------------------------------------

    const int width = 4;
    const int height = 4;
    const int filterSize = 3;

    vector<float> image = {
         1,  2,  3,  4,
         5,  6,  7,  8,
         9, 10, 11, 12,
        13, 14, 15, 16
    };


    // -------------------------------------------------
    // 2. CNN FILTER / KERNEL
    // -------------------------------------------------

    vector<float> filter = {
         1, 0, -1,
         1, 0, -1,
         1, 0, -1
    };


    // -------------------------------------------------
    // 3. CALCULATE OUTPUT DIMENSIONS
    // -------------------------------------------------

    const int outputWidth =
        width - filterSize + 1;

    const int outputHeight =
        height - filterSize + 1;

    const int outputSize =
        outputWidth * outputHeight;

    vector<float> convolutionOutput(outputSize);
    vector<float> finalOutput(outputSize);


    // -------------------------------------------------
    // 4. DISPLAY INPUT IMAGE AND FILTER
    // -------------------------------------------------

    cout << "\n====================================\n";
    cout << "       CNN OPENCL DEMONSTRATION\n";
    cout << "====================================\n";

    cout << "\nInput Image (4 x 4):\n";
    displayMatrix(image, height, width);

    cout << "\nCNN Filter (3 x 3):\n";
    displayMatrix(filter, filterSize, filterSize);


    // -------------------------------------------------
    // 5. SELECT OPENCL PLATFORM
    // -------------------------------------------------

    cl_platform_id platform;

    err = clGetPlatformIDs(
        1,
        &platform,
        nullptr
    );

    checkError(err, "Platform selection failed");


    // -------------------------------------------------
    // 6. SELECT GPU DEVICE
    // -------------------------------------------------

    cl_device_id device;

    err = clGetDeviceIDs(
        platform,
        CL_DEVICE_TYPE_GPU,
        1,
        &device,
        nullptr
    );

    checkError(err, "GPU device selection failed");


    // Display GPU name
    char deviceName[256] = {};

    err = clGetDeviceInfo(
        device,
        CL_DEVICE_NAME,
        sizeof(deviceName),
        deviceName,
        nullptr
    );

    checkError(err, "GPU information retrieval failed");

    cout << "\nGPU Device: " << deviceName << endl;


    // -------------------------------------------------
    // 7. CREATE OPENCL CONTEXT
    // -------------------------------------------------

    cl_context context = clCreateContext(
        nullptr,
        1,
        &device,
        nullptr,
        nullptr,
        &err
    );

    checkError(err, "Context creation failed");


    // -------------------------------------------------
    // 8. CREATE COMMAND QUEUE
    // -------------------------------------------------

    cl_command_queue queue = clCreateCommandQueue(
        context,
        device,
        0,
        &err
    );

    checkError(err, "Command queue creation failed");


    // -------------------------------------------------
    // 9. CREATE CONVOLUTION PROGRAM
    // -------------------------------------------------

    cl_program convProgram = clCreateProgramWithSource(
        context,
        1,
        &convolutionKernel,
        nullptr,
        &err
    );

    checkError(err, "Convolution program creation failed");


    // Build convolution program
    err = clBuildProgram(
        convProgram,
        1,
        &device,
        nullptr,
        nullptr,
        nullptr
    );

    if (err != CL_SUCCESS)
    {
        size_t logSize = 0;

        clGetProgramBuildInfo(
            convProgram,
            device,
            CL_PROGRAM_BUILD_LOG,
            0,
            nullptr,
            &logSize
        );

        vector<char> log(logSize);

        clGetProgramBuildInfo(
            convProgram,
            device,
            CL_PROGRAM_BUILD_LOG,
            logSize,
            log.data(),
            nullptr
        );

        cerr << "\nOpenCL Build Log:\n" << log.data() << endl;

        checkError(err, "Convolution build failed");
    }


    // -------------------------------------------------
    // 10. CREATE CONVOLUTION KERNEL
    // -------------------------------------------------

    cl_kernel conv = clCreateKernel(
        convProgram,
        "convolution",
        &err
    );

    checkError(err, "Convolution kernel creation failed");


    // -------------------------------------------------
    // 11. CREATE GPU MEMORY BUFFERS
    // -------------------------------------------------

    cl_mem inputBuffer = clCreateBuffer(
        context,
        CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR,
        image.size() * sizeof(float),
        image.data(),
        &err
    );

    checkError(err, "Input buffer creation failed");


    cl_mem filterBuffer = clCreateBuffer(
        context,
        CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR,
        filter.size() * sizeof(float),
        filter.data(),
        &err
    );

    checkError(err, "Filter buffer creation failed");


    cl_mem convBuffer = clCreateBuffer(
        context,
        CL_MEM_WRITE_ONLY,
        outputSize * sizeof(float),
        nullptr,
        &err
    );

    checkError(err, "Convolution buffer creation failed");


    // -------------------------------------------------
    // 12. SET CONVOLUTION KERNEL ARGUMENTS
    // -------------------------------------------------

    clSetKernelArg(conv, 0, sizeof(cl_mem), &inputBuffer);
    clSetKernelArg(conv, 1, sizeof(cl_mem), &filterBuffer);
    clSetKernelArg(conv, 2, sizeof(cl_mem), &convBuffer);
    clSetKernelArg(conv, 3, sizeof(int), &width);
    clSetKernelArg(conv, 4, sizeof(int), &height);
    clSetKernelArg(conv, 5, sizeof(int), &filterSize);


    // -------------------------------------------------
    // 13. EXECUTE CONVOLUTION ON GPU
    // -------------------------------------------------

    size_t globalSize[2] = {
        (size_t)outputWidth,
        (size_t)outputHeight
    };

    cout << "\nExecuting Convolution on GPU...\n";

    err = clEnqueueNDRangeKernel(
        queue,
        conv,
        2,
        nullptr,
        globalSize,
        nullptr,
        0,
        nullptr,
        nullptr
    );

    checkError(err, "Convolution execution failed");


    // -------------------------------------------------
    // 14. READ CONVOLUTION OUTPUT BEFORE RELU
    // -------------------------------------------------

    err = clEnqueueReadBuffer(
        queue,
        convBuffer,
        CL_TRUE,
        0,
        outputSize * sizeof(float),
        convolutionOutput.data(),
        0,
        nullptr,
        nullptr
    );

    checkError(err, "Reading convolution output failed");


    // Display convolution output
    cout << "\nConvolution Output (Before ReLU):\n";

    displayMatrix(
        convolutionOutput,
        outputHeight,
        outputWidth
    );


    // -------------------------------------------------
    // 15. CREATE RELU PROGRAM
    // -------------------------------------------------

    cl_program reluProgram = clCreateProgramWithSource(
        context,
        1,
        &reluKernel,
        nullptr,
        &err
    );

    checkError(err, "ReLU program creation failed");


    // Build ReLU program
    err = clBuildProgram(
        reluProgram,
        1,
        &device,
        nullptr,
        nullptr,
        nullptr
    );

    if (err != CL_SUCCESS)
    {
        size_t logSize = 0;

        clGetProgramBuildInfo(
            reluProgram,
            device,
            CL_PROGRAM_BUILD_LOG,
            0,
            nullptr,
            &logSize
        );

        vector<char> log(logSize);

        clGetProgramBuildInfo(
            reluProgram,
            device,
            CL_PROGRAM_BUILD_LOG,
            logSize,
            log.data(),
            nullptr
        );

        cerr << "\nOpenCL Build Log:\n" << log.data() << endl;

        checkError(err, "ReLU build failed");
    }


    // -------------------------------------------------
    // 16. CREATE RELU KERNEL
    // -------------------------------------------------

    cl_kernel relu = clCreateKernel(
        reluProgram,
        "relu",
        &err
    );

    checkError(err, "ReLU kernel creation failed");


    // -------------------------------------------------
    // 17. CREATE RELU OUTPUT BUFFER
    // -------------------------------------------------

    cl_mem reluBuffer = clCreateBuffer(
        context,
        CL_MEM_WRITE_ONLY,
        outputSize * sizeof(float),
        nullptr,
        &err
    );

    checkError(err, "ReLU buffer creation failed");


    // -------------------------------------------------
    // 18. SET RELU KERNEL ARGUMENTS
    // -------------------------------------------------

    clSetKernelArg(relu, 0, sizeof(cl_mem), &convBuffer);
    clSetKernelArg(relu, 1, sizeof(cl_mem), &reluBuffer);
    clSetKernelArg(relu, 2, sizeof(int), &outputSize);


    // -------------------------------------------------
    // 19. EXECUTE RELU ON GPU
    // -------------------------------------------------

    size_t reluGlobalSize = outputSize;

    cout << "\nExecuting ReLU on GPU...\n";

    err = clEnqueueNDRangeKernel(
        queue,
        relu,
        1,
        nullptr,
        &reluGlobalSize,
        nullptr,
        0,
        nullptr,
        nullptr
    );

    checkError(err, "ReLU execution failed");


    // -------------------------------------------------
    // 20. READ FINAL OUTPUT FROM GPU
    // -------------------------------------------------

    err = clEnqueueReadBuffer(
        queue,
        reluBuffer,
        CL_TRUE,
        0,
        outputSize * sizeof(float),
        finalOutput.data(),
        0,
        nullptr,
        nullptr
    );

    checkError(err, "Reading final output failed");


    // -------------------------------------------------
    // 21. DISPLAY FINAL FEATURE MAP
    // -------------------------------------------------

    cout << "\nFinal Feature Map (After ReLU):\n";

    displayMatrix(
        finalOutput,
        outputHeight,
        outputWidth
    );


    // -------------------------------------------------
    // 22. RELEASE OPENCL RESOURCES
    // -------------------------------------------------

    clReleaseMemObject(inputBuffer);
    clReleaseMemObject(filterBuffer);
    clReleaseMemObject(convBuffer);
    clReleaseMemObject(reluBuffer);

    clReleaseKernel(conv);
    clReleaseKernel(relu);

    clReleaseProgram(convProgram);
    clReleaseProgram(reluProgram);

    clReleaseCommandQueue(queue);
    clReleaseContext(context);


    cout << "\n====================================\n";
    cout << "       EXECUTION COMPLETED\n";
    cout << "====================================\n";

    return 0;
}


/*
    command : clang++ CNN.cpp -I/opt/homebrew/opt/opencl-headers/include -framework OpenCL -o CNN
*/