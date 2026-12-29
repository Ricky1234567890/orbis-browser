#ifndef ORBIS_BROWSER_GRAPHICS_H
#define ORBIS_BROWSER_GRAPHICS_H
#include <stdint.h>
#include <orbis/libkernel.h>
#include <orbis/VideoOut.h>
#include <orbis/Sysmodule.h>

struct Color { uint8_t r,g,b; };

class Scene2D {
    int width, height, depth, video;
    off_t directMemOff;
    size_t directMemAllocationSize;
    uintptr_t videoMemSP;
    void* videoMem;
    char** frameBuffers;
    OrbisKernelEqueue flipQueue;
    OrbisVideoOutBufferAttribute attr;
    int frameBufferSize;
    int activeFrameBufferIdx;
    bool initFlipQueue();
    bool allocateFrameBuffers(int count);
    char* allocateDisplayMem(size_t size);
    bool allocateVideoMem(size_t size, int alignment);
public:
    Scene2D(int w,int h,int pixelDepth);
    bool Init(size_t memSize,int numFrameBuffers);
    void SubmitFlip(int frameID);
    void FrameWait(int frameID);
    void FrameBufferSwap();
    void FrameBufferFill(Color color);
    void DrawPixel(int x,int y,Color color);
    void DrawRectangle(int x,int y,int w,int h,Color color);
};
#endif
