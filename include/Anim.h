#pragma once

#include <map>

#include "img.h"

class AnimManager
{
private:
    std::map<std::string, Animation*> animList;
    Animation* currentAnim;
    bool isPlaying;
    bool repeat;
    float currentFrame;

public:
    AnimManager();
    ~AnimManager();

    bool Playing();
    int GetFrame();

    void AddAnim(std::string newName, SpriteSheet* sheet);
    void PlayAnim(std::string animName, bool isRepeated);
    void StopAnim();

    int GetCurrentFrameTileID();
};