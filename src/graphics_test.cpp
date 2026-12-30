#include "graphics.h"
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include <cstdio>
#include <cstdlib>

static const Color BG{13,18,29}, PANEL{24,34,50}, PANEL2{31,44,64};
static const Color EDGE{48,68,92}, CYAN{65,190,245}, WHITE{230,238,247}, MUTED{145,164,186};
static int selected=3;
static int activated=-1;
static bool keyboardOpen=false;
static int keyFocus=0;
static char address[64]={0};
static int addressLen=0;
static bool uppercase=true;
static bool addressSubmitted=false;

struct Glyph { char c; uint8_t r[7]; };
static const Glyph font[] = {
 {' ',{0,0,0,0,0,0,0}}, {'A',{14,17,17,31,17,17,17}}, {'B',{30,17,17,30,17,17,30}},
 {'C',{14,17,16,16,16,17,14}}, {'D',{30,17,17,17,17,17,30}}, {'E',{31,16,16,30,16,16,31}},
 {'F',{31,16,16,30,16,16,16}}, {'G',{14,17,16,23,17,17,15}}, {'H',{17,17,17,31,17,17,17}},
 {'I',{14,4,4,4,4,4,14}}, {'J',{7,2,2,2,18,18,12}}, {'K',{17,18,20,24,20,18,17}},
 {'L',{16,16,16,16,16,16,31}}, {'M',{17,27,21,21,17,17,17}}, {'N',{17,25,21,19,17,17,17}},
 {'O',{14,17,17,17,17,17,14}}, {'P',{30,17,17,30,16,16,16}}, {'Q',{14,17,17,17,21,18,13}},
 {'R',{30,17,17,30,20,18,17}}, {'S',{15,16,16,14,1,1,30}}, {'T',{31,4,4,4,4,4,4}},
 {'U',{17,17,17,17,17,17,14}}, {'V',{17,17,17,17,17,10,4}}, {'W',{17,17,17,21,21,21,10}},
 {'X',{17,17,10,4,10,17,17}}, {'Y',{17,17,10,4,4,4,4}}, {'Z',{31,1,2,4,8,16,31}},
 {'a',{0,0,14,1,15,17,15}}, {'b',{16,16,30,17,17,17,30}},
 {'c',{0,0,14,16,16,17,14}}, {'d',{1,1,15,17,17,17,15}}, {'e',{0,0,14,17,31,16,14}},
 {'f',{6,9,8,28,8,8,8}}, {'g',{0,15,17,17,15,1,14}}, {'h',{16,16,30,17,17,17,17}},
 {'i',{4,0,12,4,4,4,14}}, {'j',{2,0,6,2,2,18,12}}, {'k',{16,16,18,20,24,20,18}},
 {'l',{12,4,4,4,4,4,14}}, {'m',{0,0,26,21,21,21,21}}, {'n',{0,0,30,17,17,17,17}},
 {'o',{0,0,14,17,17,17,14}}, {'p',{0,30,17,17,30,16,16}}, {'q',{0,15,17,17,15,1,1}},
 {'r',{0,0,22,25,16,16,16}}, {'s',{0,0,15,16,14,1,30}}, {'t',{8,8,28,8,8,9,6}},
 {'u',{0,0,17,17,17,19,13}}, {'v',{0,0,17,17,17,10,4}}, {'w',{0,0,17,17,21,21,10}},
 {'x',{0,0,17,10,4,10,17}}, {'y',{0,17,17,17,15,1,14}}, {'z',{0,0,31,2,4,8,31}},
 {'0',{14,17,19,21,25,17,14}}, {'1',{4,12,4,4,4,4,14}}, {'2',{14,17,1,2,4,8,31}},
 {'3',{30,1,1,14,1,1,30}}, {'4',{2,6,10,18,31,2,2}}, {'5',{31,16,16,30,1,1,30}},
 {'6',{14,16,16,30,17,17,14}}, {'7',{31,1,2,4,8,8,8}}, {'8',{14,17,17,14,17,17,14}},
 {'9',{14,17,17,15,1,1,14}}, {':',{0,4,4,0,4,4,0}}, {'/',{1,2,2,4,8,8,16}},
 {'.',{0,0,0,0,0,12,12}}, {'-',{0,0,0,31,0,0,0}}
};
static void rect(Scene2D& s,int x,int y,int w,int h,Color c){s.DrawRectangle(x,y,w,h,c);}
static const Glyph* findGlyph(char c){
    for(const auto& g:font) if(g.c==c) return &g;
    return &font[0];
}
static void text(Scene2D& s,int x,int y,const char* value,int scale,Color color){
    for(;*value;++value,x+=6*scale){
        const Glyph* g=findGlyph(*value);
        for(int row=0;row<7;row++) for(int col=0;col<5;col++)
            if(g->r[row] & (1<<(4-col))) rect(s,x+col*scale,y+row*scale,scale,scale,color);
    }
}
static void button(Scene2D& s,int x,int y,int w,int h,int id,const char* label){
    bool active=(selected==id);
    rect(s,x,y,w,h,active?Color{30,91,126}:PANEL2);
    rect(s,x,y,w,active?5:3,active?CYAN:EDGE);
    if(active){rect(s,x-3,y-3,w+6,3,CYAN);rect(s,x-3,y+h,w+6,3,CYAN);}
    int len=0; while(label[len]) ++len;
    text(s,x+(w-len*18)/2,y+(h-21)/2,label,3,WHITE);
}
static void drawHome(Scene2D& s,bool padReady){
    s.FrameBufferFill(BG);
    rect(s,0,0,1920,92,Color{17,25,39}); rect(s,0,89,1920,3,EDGE);
    rect(s,52,28,38,38,CYAN); rect(s,61,37,20,20,BG);
    text(s,108,27,"ORBIS BROWSER",4,WHITE);
    text(s,108,61,"HOME",2,MUTED);

    button(s,52,118,58,54,0,"B"); button(s,120,118,58,54,1,"L"); button(s,188,118,58,54,2,"R");
    rect(s,270,118,1325,54,selected==3?Color{36,61,82}:PANEL);
    rect(s,292,143,14,14,CYAN);
    if(addressLen==0) text(s,324,136,"ENTER URL OR SEARCH",3,MUTED);
    else text(s,324,136,address,3,WHITE);
    button(s,1610,118,110,54,4,"BOOKMARKS"); button(s,1734,118,134,54,5,"MENU");

    rect(s,52,194,1816,48,Color{18,27,41});
    const char* quick[]={"HOME","NEWS","VIDEO","GAMES","SEARCH","HELP"};
    for(int i=0;i<6;i++){int x=72+i*300;text(s,x,211,quick[i],3,i==0?CYAN:MUTED);}

    rect(s,52,274,1816,260,PANEL); rect(s,52,274,8,260,CYAN);
    text(s,104,320,"WELCOME TO ORBIS BROWSER",5,WHITE);
    text(s,104,374,"A SIMPLE HOME SCREEN FOR YOUR PS4",3,MUTED);
    text(s,104,406,addressSubmitted?"ADDRESS SAVED - WEB ENGINE NOT CONNECTED":"WEB ENGINE IS NOT CONNECTED YET",3,MUTED);
    button(s,104,446,210,52,6,"GET STARTED"); button(s,330,446,170,52,7,"SETTINGS");

    rect(s,52,568,1816,3,EDGE); text(s,52,602,"FAVORITES",4,WHITE);
    const char* cards[]={"SEARCH","VIDEO","NEWS","GAMES","TOOLS"};
    for(int i=0;i<5;i++){
        int x=52+i*366; button(s,x,646,340,210,8+i,cards[i]);
        rect(s,x+22,694,52,52,Color{38,83,112});
        text(s,x+92,692,"OPEN",3,WHITE);
        text(s,x+92,722,"FAVORITE",2,MUTED);
        rect(s,x+22,778,290,5,EDGE);
    }
    rect(s,0,1018,1920,62,Color{17,25,39});
    rect(s,52,1044,12,12,padReady?Color{70,205,135}:Color{220,160,65});
    text(s,80,1038,padReady?"CONTROLLER READY":"CONTROLLER NOT READY",2,MUTED);
    text(s,620,1038,"FOCUS",2,MUTED);
    for(int i=0;i<13;i++){
        rect(s,710+i*62,1038,42,18,selected==i?CYAN:EDGE);
        if(activated==i) rect(s,710+i*62,1060,42,4,WHITE);
    }
}

static const char* keyRows[4]={"1234567890","QWERTYUIOP","ASDFGHJKL ","ZXCVBNM.-/"};
static void drawKeyboard(Scene2D& s){
    rect(s,120,260,1680,650,Color{12,20,32});
    rect(s,120,260,1680,5,CYAN);
    text(s,160,292,"ON SCREEN KEYBOARD",4,WHITE);
    text(s,160,340,"SELECT A KEY WITH D PAD THEN PRESS X",2,MUTED);
    for(int row=0;row<4;row++) for(int col=0;col<10;col++){
        int id=row*10+col, x=160+col*158, y=390+row*86;
        bool active=(keyFocus==id);
        rect(s,x,y,140,64,active?Color{30,91,126}:PANEL2);
        rect(s,x,y,140,active?5:2,active?CYAN:EDGE);
        char label[2]={keyRows[row][col],0};
        if(keyRows[row][col]==' ') label[0]='_';
        text(s,x+58,y+22,label,3,WHITE);
    }
    const char* actions[5]={uppercase?"SHIFT:UPPER":"SHIFT:LOWER","BACKSPACE","SPACE","CLEAR","GO"};
    for(int i=0;i<5;i++){
        int id=40+i,x=150+i*330,y=760;
        bool active=(keyFocus==id);
        rect(s,x,y,300,72,active?Color{30,91,126}:PANEL2);
        rect(s,x,y,300,active?5:2,active?CYAN:EDGE);
        text(s,x+12,y+25,actions[i],2,WHITE);
    }
    text(s,160,862,"O: CLOSE KEYBOARD",2,MUTED);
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
                if(keyboardOpen){
                    if(pressed & ORBIS_PAD_BUTTON_RIGHT) keyFocus=(keyFocus+1)%45;
                    if(pressed & ORBIS_PAD_BUTTON_LEFT) keyFocus=(keyFocus+44)%45;
                    if(pressed & ORBIS_PAD_BUTTON_DOWN) keyFocus=(keyFocus<40)?((keyFocus+10<40)?keyFocus+10:40+(keyFocus%5)):keyFocus;
                    if(pressed & ORBIS_PAD_BUTTON_UP) keyFocus=(keyFocus>=40)?(30+(keyFocus-40)*2):((keyFocus>=10)?keyFocus-10:keyFocus+30);
                    if(pressed & ORBIS_PAD_BUTTON_CROSS){
                        if(keyFocus<40){
                            char ch=keyRows[keyFocus/10][keyFocus%10];
                            if(ch!=' ' && addressLen<62){if(ch>='A'&&ch<='Z'&&!uppercase) ch=char(ch-'A'+'a');address[addressLen++]=ch;address[addressLen]=0;}
                        }else if(keyFocus==40){uppercase=!uppercase;}
                        else if(keyFocus==41 && addressLen>0){address[--addressLen]=0;}
                        else if(keyFocus==42 && addressLen<62){address[addressLen++]=' ';address[addressLen]=0;}
                        else if(keyFocus==43){addressLen=0;address[0]=0;}
                        else if(keyFocus==44){addressSubmitted=(addressLen>0);keyboardOpen=false;selected=3;}
                    }
                    if(pressed & ORBIS_PAD_BUTTON_CIRCLE) keyboardOpen=false;
                }else{
                    if(pressed & ORBIS_PAD_BUTTON_RIGHT) selected=(selected+1)%13;
                    if(pressed & ORBIS_PAD_BUTTON_LEFT) selected=(selected+12)%13;
                    if(pressed & ORBIS_PAD_BUTTON_DOWN) selected=(selected+5)%13;
                    if(pressed & ORBIS_PAD_BUTTON_UP) selected=(selected+8)%13;
                    if(pressed & ORBIS_PAD_BUTTON_CROSS){
                        activated=selected;
                        if(selected==3){keyboardOpen=true;keyFocus=0;}
                    }
                    if(pressed & ORBIS_PAD_BUTTON_CIRCLE){selected=3;activated=-1;}
                }
                previous=now;
            }
        }
        drawHome(scene,padReady);
        if(keyboardOpen) drawKeyboard(scene);
        scene.SubmitFlip(frame); scene.FrameWait(frame); scene.FrameBufferSwap(); ++frame;
        sceKernelUsleep(16000);
    }
}
