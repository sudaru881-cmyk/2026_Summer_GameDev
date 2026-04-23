#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include "../Application.h"
#include "ShotPlay.h"

ShotPlay::ShotPlay(const VECTOR& startPos, const VECTOR& direction)
    : dir_(VNorm(direction))
{
    pos_ = startPos;
    pos_.y += 120.0f;

    // 少し前に出す
    pos_ = VAdd(pos_, VScale(dir_, 20.0f));
}

ShotPlay::~ShotPlay()
{
}

void ShotPlay::Init()
{
    
}

void ShotPlay::Update()
{
    if (!isActive_) return;

    pos_ = VAdd(pos_, VScale(dir_, speed_));

    lifeTime_ += 1.0f / FRAMELATE; // 毎フレーム時間加算

    if (lifeTime_ >= maxLifeTime_) {
        isActive_ = false;
    }
}

void ShotPlay::Draw() const
{
    if (isActive_) {
        DrawSphere3D(pos_, 5.0f, 8, GetColor(0, 255, 255), GetColor(0, 255, 255), TRUE);
    }
}

bool ShotPlay::IsActive() const
{
    return isActive_;
}

void ShotPlay::OnHit()
{
    isActive_ = false;
}

VECTOR ShotPlay::GetPosition() const
{
    return pos_;
}

float ShotPlay::GetRadius() const
{
    return 5.0f;
}

ShotPlay* ShotPlay::TryCreateShot(const VECTOR& playerPos)
{
    if (GetMouseInput() & MOUSE_INPUT_LEFT) {

        VECTOR camPos = GetCameraPosition();
        VECTOR camTarget = GetCameraTarget();

        // カメラ方向ベクトル
        VECTOR camDir = VNorm(VSub(camTarget, camPos));

        return new ShotPlay(playerPos, camDir);
    }
    return nullptr;
}

