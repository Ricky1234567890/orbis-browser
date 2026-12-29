#include "controller.h"

bool Controller::Init(int userID) {
    if(scePadInit()!=0) return false;
    if(userID<0) {
        OrbisUserServiceInitializeParams params;
        params.priority=ORBIS_KERNEL_PRIO_FIFO_LOWEST;
        sceUserServiceInitialize(&params);
        if(sceUserServiceGetInitialUser(&userID)!=0) return false;
    }
    padHandle=scePadOpen(userID,ORBIS_PAD_PORT_TYPE_STANDARD,0,nullptr);
    return padHandle>=0;
}

void Controller::Poll() {
    if(padHandle<0) return;
    data={};
    if(scePadReadState(padHandle,&data)!=0 || !data.connected) {
        previousButtons=0;
        pressedButtons=0;
        return;
    }
    pressedButtons=data.buttons & ~previousButtons;
    previousButtons=data.buttons;
}
bool Controller::DpadUpPressed() const {return (pressedButtons&ORBIS_PAD_BUTTON_UP)!=0;}
bool Controller::DpadDownPressed() const {return (pressedButtons&ORBIS_PAD_BUTTON_DOWN)!=0;}
bool Controller::XPressed() const {return (pressedButtons&ORBIS_PAD_BUTTON_CROSS)!=0;}
bool Controller::CirclePressed() const {return (pressedButtons&ORBIS_PAD_BUTTON_CIRCLE)!=0;}
bool Controller::StartPressed() const {return (pressedButtons&ORBIS_PAD_BUTTON_OPTIONS)!=0;}
