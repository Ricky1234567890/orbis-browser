#ifndef ORBIS_BROWSER_CONTROLLER_H
#define ORBIS_BROWSER_CONTROLLER_H
#include <orbis/Pad.h>
#include <orbis/UserService.h>
class Controller {
    int padHandle;
    OrbisPadData data;
    bool pressed(uint32_t mask);
public:
    Controller():padHandle(-1) {}
    bool Init(int userID);
    bool DpadUpPressed();
    bool DpadDownPressed();
    bool XPressed();
    bool CirclePressed();
    bool StartPressed();
};
#endif
