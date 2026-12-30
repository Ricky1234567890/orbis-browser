#include "graphics.h"
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include <cstdio>
#include <cstdlib>

static const Color BG{13,18,29}, PANEL{24,34,50}, PANEL2{31,44,64};
static const Color EDGE{48,68,92}, CYAN{65,190,245}, WHITE{230,238,247}, MUTED{112,135,160};
static int selected=3;
static int activated=-1;

static void rect(Scene2D& s,int x,int y,int w,int h,Color c){s.DrawRectangle(x,y,w,h,c);}
static void button(Scene2D& s,int x,int y,int w,int h,int id) {
    bool active=(selected==id);
    rect(s,x,y,w,h,active?Color{30,91,126}:PANEL2);
    rect(s,x,y, w, active?5:3, active?CYAN:EDGE);
    if(active){rect(s,x-3,y-3,w+6,3,CYAN);rect(s,x-3,y+h,w+6,3,CYAN);}
}
static void drawHome(Scene2D& s,bool padReady) {
    s.FrameBufferFill(BG);
    rect(s,0,0,1920,92,Color{17,25,39}); rect(s,0,89,1920,3,EDGE);
    rect(s,52,28,38,38,CYAN); rect(s,61,37,20,20,BG);
    rect(s,108,38,190,14,WHITE); rect(s,108,60,125,6,MUTED);

    button(s,52,118,58,54,0); button(s,120,118,58,54,1); button(s,188,118,58,54,2);
    rect(s,270,118,1325,54,selected==3?Color{36,61,82}:PANEL);
    rect(s,292,143,14,14,CYAN); rect(s,324,140,720,9,MUTED);
    button(s,1610,118,110,54,4); button(s,1734,118,134,54,5);

    rect(s,52,194,1816,48,Color{18,27,41});
    for(int i=0;i<6;i++){int x=72+i*205;rect(s,x,208,20,20,i==0?CYAN:MUTED);rect(s,x+32,214,120+(i%2)*35,8,WHITE);}

    rect(s,52,274,1816,260,PANEL); rect(s,52,274,8,260,CYAN);
    rect(s,104,324,440,24,WHITE); rect(s,104,370,690,10,MUTED); rect(s,104,394,560,10,MUTED);
    button(s,104,446,210,52,6); button(s,330,446,170,52,7);

    rect(s,52,568,1816,3,EDGE); rect(s,52,602,260,16,WHITE);
    for(int i=0;i<5;i++){
        int x=52+i*366; button(s,x,646,340,210,8+i);
        rect(s,x+22,670,52,52,Color{38,83,112}); rect(s,x+92,684,180,10,WHITE);
        rect(s,x+92,708,125,7,MUTED); rect(s,x+22,754,290,5,EDGE); rect(s,x+22,778,230,5,EDGE);
    }
    rect(s,0,1018,1920,62,Color{17,25,39});
    rect(s,52,1044,12,12,padReady?Color{70,205,135}:Color{220,160,65});
    rect(s,80,1047,300,7,MUTED); rect(s,1740,1047,128,7,MUTED);
    // A visible selection marker and temporary activation indicator.
    rect(s,selected==3?270:selected==4?1610:selected==5?1734:selected==6?104:selected==7?330:selected>=8?52+(selected-8)*366:52,
        selected==3||selected<=5?177:selected<=7?504:861, 70, 4, CYAN);
    if(activated>=0){rect(s,1450,970,350,8,CYAN);}
}
int main(){
    setvbuf(stdout,nullptr,_IONBF,0);
    Scene2D scene(1920,1080,4);
    if(!scene.Init(0xC000000,2)){for(;;)sceKernelUsleep(1000000);}
    int pad=-1,userId=0;
    bool padReady=false;
    if(sceUserServiceInitialize(nullptr)>=0 && sceUserServiceGetInitialUser(&userId)>=0 &&
       scePadInit()>=0){
        pad=scePadOpen(userId,ORBIS_PAD_PORT_TYPE_STANDARD,0,nullptr);
        padReady=pad>=0;
    }
    uint32_t previous=0;
    int frame=0;
    for(;;){
        if(padReady){
            OrbisPadData data{};
            if(scePadReadState(pad,&data)==0 && data.connected){
                uint32_t now=data.buttons;
                uint32_t pressed=now & ~previous;
                if(pressed & ORBIS_PAD_BUTTON_RIGHT) selected=(selected+1)%13;
                if(pressed & ORBIS_PAD_BUTTON_LEFT) selected=(selected+12)%13;
                if(pressed & ORBIS_PAD_BUTTON_DOWN) selected=(selected+5)%13;
                if(pressed & ORBIS_PAD_BUTTON_UP) selected=(selected+8)%13;
                if(pressed & ORBIS_PAD_BUTTON_CROSS) activated=selected;
                if(pressed & ORBIS_PAD_BUTTON_CIRCLE) {selected=3;activated=-1;}
                previous=now;
            }
        }
        drawHome(scene,padReady);
        scene.SubmitFlip(frame); scene.FrameWait(frame); scene.FrameBufferSwap(); ++frame;
        sceKernelUsleep(16000);
    }
}
