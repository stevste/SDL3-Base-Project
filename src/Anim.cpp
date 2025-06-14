#include "Anim.h"

AnimManager::AnimManager()
{
    isPlaying = false;
    repeat = false;
    currentAnim = NULL;
    currentFrame = 0;
}

AnimManager::~AnimManager()
{

}

bool AnimManager::Playing()
{
    return isPlaying;
}

int AnimManager::GetFrame()
{
    return currentFrame;
}

void AnimManager::AddAnim(std::string newName, SpriteSheet* sheet)
{
    if (animList.find(newName) == animList.end())
    {
        animList[newName] = sheet->GetAnimByName(newName);
    }
    else
    {
        std::cout << "L'animation " << newName << " existe deja" << std::endl;
    }
}

void AnimManager::PlayAnim(std::string animName, bool isRepeated)
{
    if (isPlaying)
    {
        StopAnim();
    }

    isPlaying = true;
    repeat = isRepeated;
    currentAnim = animList[animName];
    currentFrame = 0;
}

void AnimManager::StopAnim()
{
    isPlaying = false;
    repeat = false;
    currentFrame = 0;
}

int AnimManager::GetCurrentFrameTileID()
{
    int id = 0;
    if (isPlaying)
    {
        id = currentAnim->startID + ((int)currentFrame)*(currentAnim->scale.x);
        currentFrame += currentAnim->speed;

        if (currentFrame >= currentAnim->lenght)
        {
            if (repeat)
            {
                currentFrame = (int)currentFrame % currentAnim->lenght;
                currentFrame += currentAnim->repeatFrame;
            }
            else
            {
                StopAnim();
            }
        }
    }

    return id;
}