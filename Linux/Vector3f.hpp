#ifndef VECTOR3F_HPP
#define VECTOR3F_HPP

class Vector3f {

public:
    Vector3f();
    Vector3f(float x, float y, float z);
    ~Vector3f();

    void setX(float newX);
    void setY(float newY);
    void setZ(float newZ);

    float getX();
    float getY();
    float getZ();

private:
    float x;
    float y;
    float z;
};

#endif