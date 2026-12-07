module;
#include "OpenCLGPUController/OpenCLHeaders.h"

export module GPUController.OpenCLGPUController.OpenCLGPUController;

import std;
import Core.Logging;
import Core.Containers.Array;
import Core.Containers.ResizableArray;
import Core.MemoryManagement.GeneralMemoryManager;
import Core.String;
import Platform.PlatformWindow;
import Platform.PlatformMutex;
import Platform.PlatformMutexJanitor;
import Platform.PlatformSynchronization;
import GPUController.OpenCLGPUController.OpenCLUtility;
import GPUController.GPUController;
import GPUController.OpenCLGPUController.OpenCLGPUBuffer;
import GPUController.OpenCLGPUController.OpenCLGPUShader;
import GPUController.OpenCLGPUController.OpenCLGPUQueue;

namespace forge
{
	export class OpenCLGPUController : public GPUController
	{
	public:

		OpenCLGPUController(PlatformWindow *platformWindow, PlatformSynchronization *platformSynchronization) :
		mPlatformWindow(platformWindow),
		mPlatformMutex(platformSynchronization->createMutex())
		{
			// Used to store the return code from various OpenCL functions
			cl_int returnCode;

			this->selectPlatformAndDevice();

			// Create the context
			mContext = clCreateContext(NULL, 1, &mDeviceID, NULL, NULL, &returnCode);
			openCLErrorCheck(returnCode);

			// Create the frame image buffer
			mFrameImageBuffer = this->allocateBuffer(mPlatformWindow->getResolution().mX * mPlatformWindow->getResolution().mY * 4 * sizeof(std::uint8_t));
			mPresentFrameImageQueue = this->createQueue();
		}

		~OpenCLGPUController() override
		{
			mPlatformMutex->lock();
			for (std::size_t i = 0; i < mQueues.getElementCount(); ++i) {
				GeneralMemoryManager::getInstance().destroyObject(mQueues[i]);
			}
			for (std::size_t i = 0; i < mShaders.getElementCount(); ++i) {
				GeneralMemoryManager::getInstance().destroyObject(mShaders[i]);
			}
			for (std::size_t i = 0; i < mBuffers.getElementCount(); ++i) {
				GeneralMemoryManager::getInstance().destroyObject(mBuffers[i]);
			}
			openCLErrorCheck(clReleaseContext(mContext));
			mPlatformMutex->unlock();
			GeneralMemoryManager::getInstance().destroyObject(mPlatformMutex);
		}

		OpenCLGPUBuffer* allocateBuffer(std::size_t size) override
		{
			OpenCLGPUBuffer *openCLGPUBuffer = GeneralMemoryManager::getInstance().createObject<OpenCLGPUBuffer>(mContext, size);
			PlatformMutexJanitor platformMutexJanitor(mPlatformMutex);
			mBuffers.append(openCLGPUBuffer);
			return openCLGPUBuffer;
		}

        OpenCLGPUShader* createShader(const char8_t *shaderSourceAddress) override
		{
			OpenCLGPUShader *openCLGPUShader = GeneralMemoryManager::getInstance().createObject<OpenCLGPUShader>(mDeviceID, mContext, shaderSourceAddress);
			PlatformMutexJanitor platformMutexJanitor(mPlatformMutex);
			mShaders.append(openCLGPUShader);
			return openCLGPUShader;
		}

		OpenCLGPUQueue* createQueue() override
		{
			OpenCLGPUQueue *openCLGPUQueue = GeneralMemoryManager::getInstance().createObject<OpenCLGPUQueue>(mDeviceID, mContext);
			PlatformMutexJanitor platformMutexJanitor(mPlatformMutex);
			mQueues.append(openCLGPUQueue);
			return openCLGPUQueue;
		}

        OpenCLGPUBuffer* getFrameImageBuffer() const override
		{
			return mFrameImageBuffer;
		}

        void presentFrameImage() override
		{
			// Copy the pixels from device memory to the backbuffer
			mPresentFrameImageQueue->enqueueBufferRead(mFrameImageBuffer,
													   0,
													   mPlatformWindow->getWindowPixelColors(),
													   mPlatformWindow->getResolution().mX * mPlatformWindow->getResolution().mY * 4 * sizeof(std::uint8_t));
			mPresentFrameImageQueue->execute();
			mPlatformWindow->updateWindowPixelColors();
		}

	private:

		void selectPlatformAndDevice()
		{
			// Used to store the return code from various OpenCL functions
			cl_int returnCode;

			// Get the IDs for the available platforms
			cl_uint numberOfPlatforms;
			openCLErrorCheck(clGetPlatformIDs(0, NULL, &numberOfPlatforms));
			Array<cl_platform_id> platformIDs(numberOfPlatforms);
			openCLErrorCheck(clGetPlatformIDs(numberOfPlatforms, &platformIDs[0], NULL));

			bool suitableDeviceFound = false;
			cl_platform_id bestDevicePlatformID = cl_platform_id();
			cl_device_id bestDeviceID = cl_device_id();
			cl_uint bestDeviceMaxComputeUnitCount = 0;

			// For each of available platforms
			for (std::size_t platformIndex = 0; platformIndex < platformIDs.getElementCount(); ++platformIndex) {
				// Get all the devices available on the platform
				cl_uint numberOfDevices;
				openCLErrorCheck(clGetDeviceIDs(platformIDs[platformIndex], CL_DEVICE_TYPE_ALL, 0, NULL, &numberOfDevices));
				Array<cl_device_id> deviceIDs(numberOfDevices);
				openCLErrorCheck(clGetDeviceIDs(platformIDs[platformIndex], CL_DEVICE_TYPE_ALL, numberOfDevices, &deviceIDs[0], NULL));

				// For each of the devices available on the platform
				for (std::size_t deviceIndex = 0; deviceIndex < deviceIDs.getElementCount(); ++deviceIndex) {
					cl_device_type deviceType;
					openCLErrorCheck(clGetDeviceInfo(deviceIDs[deviceIndex], CL_DEVICE_TYPE, sizeof(deviceType), &deviceType, NULL));
					cl_uint deviceMaxComputeUnitCount;
					openCLErrorCheck(clGetDeviceInfo(deviceIDs[deviceIndex], CL_DEVICE_MAX_COMPUTE_UNITS, sizeof(deviceMaxComputeUnitCount), &deviceMaxComputeUnitCount, NULL));

					if (deviceType == CL_DEVICE_TYPE_GPU && deviceMaxComputeUnitCount > bestDeviceMaxComputeUnitCount) {
						suitableDeviceFound = true;
						bestDevicePlatformID = platformIDs[platformIndex];
						bestDeviceID = deviceIDs[deviceIndex];
						bestDeviceMaxComputeUnitCount = deviceMaxComputeUnitCount;
					}
				}
			}

			if (!suitableDeviceFound) {
				Logging::logError()(u8"A suitable OpenCL device could not be found");
				return;
			}

			mPlatformID = bestDevicePlatformID;
			mDeviceID = bestDeviceID;

			{ // Debug log the names of the selected platform and device
				// Get the name of the platform
				size_t platformNameSize;
				openCLErrorCheck(clGetPlatformInfo(bestDevicePlatformID, CL_PLATFORM_NAME, 0, NULL, &platformNameSize));
				Array<char> platformName(platformNameSize);
				openCLErrorCheck(clGetPlatformInfo(bestDevicePlatformID, CL_PLATFORM_NAME, platformNameSize, &platformName[0], NULL));

				// Log the name of the platform
				Logging::logLine()(u8"Selected OpenCL platform : ", reinterpret_cast<const char8_t*>(&platformName[0]));

				// Get the name of the device
				size_t deviceNameSize;
				openCLErrorCheck(clGetDeviceInfo(bestDeviceID, CL_DEVICE_NAME, 0, NULL, &deviceNameSize));
				Array<char> devicename(deviceNameSize);
				openCLErrorCheck(clGetDeviceInfo(bestDeviceID, CL_DEVICE_NAME, deviceNameSize, &devicename[0], NULL));

				// Log the name of the device
				Logging::logLine()(u8"Selected OpenCL device : ", reinterpret_cast<const char8_t*>(&devicename[0]));
			}
		}

		PlatformWindow *const mPlatformWindow;
		PlatformMutex *const mPlatformMutex;
		cl_platform_id mPlatformID;
		cl_device_id mDeviceID;
		cl_context mContext;
		ResizableArray<OpenCLGPUBuffer*> mBuffers;
		ResizableArray<OpenCLGPUShader*> mShaders;
		ResizableArray<OpenCLGPUQueue*> mQueues;
		OpenCLGPUBuffer *mFrameImageBuffer;
		OpenCLGPUQueue *mPresentFrameImageQueue;
	};
}