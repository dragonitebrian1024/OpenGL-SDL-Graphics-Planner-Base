#ifndef POSITION_HPP
#define POSITION_HPP
inline float ConvertXPositiontoOpenGLPos(float PosX) {
    return (PosX / 1000.0f) - 1.0f;
}

inline float ConvertYPositiontoOpenGLPos(float PosY) {
    return (PosY / 1000.0f) - 1.0f;
}

inline float ConvertOpenGLPosXtoXPosition(float PosX){
    return (PosX + 1) * 1000;
}
inline float ConvertOpenGLPosYtoYPosition(float PosY){
    return (PosY + 1) * 1000;
}
#endif