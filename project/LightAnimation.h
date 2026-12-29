//
// Created by pol0511 on 12/29/26.
//

#ifndef PROJECT_LIGHTANIMATION_H
#define PROJECT_LIGHTANIMATION_H
#include "Animation.h"
#include "Light.h"


class LightAnimation : public Animation {
private:
    Light* light;
    glm::vec3 speed;
public:
    LightAnimation(Light* light, glm::vec3 speed);
    void update(float time) override;

};


#endif //PROJECT_LIGHTANIMATION_H
