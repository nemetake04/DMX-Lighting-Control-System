#ifndef IMUManager_h
#define IMUManager_h

#include <Arduino.h>

// ジャイロデータ保存構造体
typedef struct
{
    float AcX, AcY, AcZ; // 加速度
    float GyX, GyY, GyZ; // 角速度
} IMUData;

#endif