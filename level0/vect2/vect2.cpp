#include "vect2.hpp"

vect2::vect2():x(0), y(0){}

vect2::vect2(int a, int b): x(a), y(b) {}

vect2::vect2(const vect2& obj)
{
    *this = obj;
}

vect2& vect2::operator=(const vect2& obj)
{
    if (this != &obj)
    {
        this->x = obj.x;
        this->y = obj.y;
    }
    return *this;
}


int& vect2::operator[](int index)
{
    if (index == 0)
        return this->x;
    return this->y;
}

int vect2::operator[](int index) const
{
    if (index == 0)
        return this->x;
    return this->y;
}

vect2& vect2::operator++()
{
    ++x;
    ++y;
    return *this;
}

vect2& vect2::operator--()
{
    --x;
    --y;
    return *this;
}

vect2 vect2::operator++(int)
{
    vect2 temp(*this);
    ++(*this);
    return temp;
}

vect2 vect2::operator--(int)
{
    vect2 temp(*this);
    --(*this);
    return temp;
}

vect2& vect2::operator+=(const vect2& obj)
{
    this->x += obj.x;
    this->y += obj.y;
    return *this;
}

vect2& vect2::operator-=(const vect2& obj)
{
    this->x -= obj.x;
    this->y -= obj.y;
    return *this;
}

vect2& vect2::operator*=(int num)
{
    this->x *= num;
    this->y *= num;
    return *this;
}
 
vect2 vect2::operator*(int num) const
{
    return vect2(x * num, y * num);
}

// vect2& vect2::operator+(const vect2& obj)
// {
//     this->x += obj.x;
//     std::cout << "x ===> " << x << std::endl;
//     this->y += obj.y;
//     std::cout << "y ===> " << y << std::endl;
//     return *this;
// }

vect2& vect2::operator-(const vect2& obj)
{
    this->x -= obj.x;
    this->y -= obj.y;
    return *this;
}

vect2& vect2::operator*(const vect2& obj)
{
    this->x *= obj.x;
    this->y *= obj.y;
    return *this;
}

vect2 vect2::operator+(const vect2& obj) const
{
    return vect2(x + obj.x, y + obj.y);
}

vect2 vect2::operator-()
{
    return vect2(-x, -y);
}

bool vect2::operator==(const vect2& obj)
{
    return ((x == obj.x && y == obj.y));
}

bool vect2::operator!=(const vect2& obj)
{
    return (!(*this == obj));
}

vect2 operator*(int num, const vect2& obj)
{
    vect2 temp(obj);
    temp *= num;
    return temp;
}

std::ostream& operator<<(std::ostream& oss, const vect2& vec)
{
    oss << '{' << vec[0] << ", " << vec[1] << '}';
    return oss;
}