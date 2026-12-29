#ifndef ORBIS_BROWSER_CONTROLLER_H
#define ORBIS_BROWSER_CONTROLLER_H
#include <orbis/Pad.h>
#include <orbis/UserService.h>
class Controller {
    int padHandle;
    OrbisPadData data;
    uint32_t previousButtons;
    uint32_t pressedButtons;
public:
    Controller():padHandle(-1),previousButtons(0),pressedButtons(0) {}
    bool Init(int userID);
    void Poll();
    bool DpadUpPressed() const;
    bool DpadDownPressed() const;
    bool XPressed() const;
    bool CirclePressed() const;
    bool StartPressed() const;
};
#endif
