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

bool Controller::pressed(uint32_t mask) {
    if(padHandle<0) return false;
    data={};
    if(scePadReadState(padHandle,&data)!=0 || !data.connected) return false;
    return (data.buttons & mask)!=0;
}
bool Controller::DpadUpPressed(){return pressed(ORBIS_PAD_BUTTON_UP);}
bool Controller::DpadDownPressed(){return pressed(ORBIS_PAD_BUTTON_DOWN);}
bool Controller::XPressed(){return pressed(ORBIS_PAD_BUTTON_CROSS);}
bool Controller::CirclePressed(){return pressed(ORBIS_PAD_BUTTON_CIRCLE);}
bool Controller::StartPressed(){return pressed(ORBIS_PAD_BUTTON_OPTIONS);}
