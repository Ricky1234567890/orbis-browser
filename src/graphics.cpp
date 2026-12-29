#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "graphics.h"

Scene2D::Scene2D(int w,int h,int pixelDepth)
: width(w),height(h),depth(pixelDepth),video(-1),directMemOff(0),
  directMemAllocationSize(0),videoMemSP(0),videoMem(nullptr),
  frameBuffers(nullptr),frameBufferSize(w*h*pixelDepth),activeFrameBufferIdx(0) {}

bool Scene2D::Init(size_t memSize,int numFrameBuffers) {
    video=sceVideoOutOpen(ORBIS_VIDEO_USER_MAIN,ORBIS_VIDEO_OUT_BUS_MAIN,0,0);
    if(video<0) return false;
    if(!initFlipQueue()) return false;
    if(!allocateVideoMem(memSize,0x200000)) return false;
    if(!allocateFrameBuffers(numFrameBuffers)) return false;
    sceVideoOutSetFlipRate(video,0);
    return true;
}

bool Scene2D::initFlipQueue() {
    if(sceKernelCreateEqueue(&flipQueue,"orbis-browser-flip")<0) return false;
    return sceVideoOutAddFlipEvent(flipQueue,video,0)==0;
}

bool Scene2D::allocateVideoMem(size_t size,int alignment) {
    directMemAllocationSize=(size+alignment-1)/alignment*alignment;
    if(sceKernelAllocateDirectMemory(0,sceKernelGetDirectMemorySize(),
       directMemAllocationSize,alignment,3,&directMemOff)<0) return false;
    if(sceKernelMapDirectMemory(&videoMem,directMemAllocationSize,0x33,0,
       directMemOff,alignment)<0) {
        sceKernelReleaseDirectMemory(directMemOff,directMemAllocationSize);
        return false;
    }
    videoMemSP=(uintptr_t)videoMem;
    return true;
}

char* Scene2D::allocateDisplayMem(size_t size) {
    char* p=(char*)videoMemSP;
    videoMemSP+=size;
    return p;
}

bool Scene2D::allocateFrameBuffers(int count) {
    frameBuffers=new char*[count];
    for(int i=0;i<count;i++) frameBuffers[i]=allocateDisplayMem(frameBufferSize);
    sceVideoOutSetBufferAttribute(&attr,0x80000000,1,0,width,height,width);
    return sceVideoOutRegisterBuffers(video,0,(void**)frameBuffers,count,&attr)==0;
}

void Scene2D::SubmitFlip(int frameID) {
    sceVideoOutSubmitFlip(video,activeFrameBufferIdx,ORBIS_VIDEO_OUT_FLIP_VSYNC,frameID);
}

void Scene2D::FrameWait(int frameID) {
    OrbisKernelEvent event;
    int count=0;
    for(int i=0;i<1000;i++) {
        OrbisVideoOutFlipStatus status;
        if(sceVideoOutGetFlipStatus(video,&status)==0 && status.flipArg==frameID) return;
        if(sceKernelWaitEqueue(flipQueue,&event,1,&count,0)!=0) break;
    }
}

void Scene2D::FrameBufferSwap() { activeFrameBufferIdx=(activeFrameBufferIdx+1)%2; }

void Scene2D::FrameBufferFill(Color c) { DrawRectangle(0,0,width,height,c); }

void Scene2D::DrawPixel(int x,int y,Color c) {
    if(x<0||y<0||x>=width||y>=height) return;
    uint32_t value=0x80000000u|((uint32_t)c.r<<16)|((uint32_t)c.g<<8)|c.b;
    ((uint32_t*)frameBuffers[activeFrameBufferIdx])[y*width+x]=value;
}

void Scene2D::DrawRectangle(int x,int y,int w,int h,Color c) {
    int x0=x<0?0:x, y0=y<0?0:y;
    int x1=x+w>width?width:x+w, y1=y+h>height?height:y+h;
    uint32_t value=0x80000000u|((uint32_t)c.r<<16)|((uint32_t)c.g<<8)|c.b;
    uint32_t* pixels=(uint32_t*)frameBuffers[activeFrameBufferIdx];
    for(int yy=y0;yy<y1;yy++)
        for(int xx=x0;xx<x1;xx++) pixels[yy*width+xx]=value;
}
