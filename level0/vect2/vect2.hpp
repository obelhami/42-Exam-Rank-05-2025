#pragma once 

#include <iostream>

class vect2
{
    private:
        int x;
        int y;
    public:
        vect2();
        vect2(int a, int x);
        vect2(const vect2& obj);
        vect2& operator=(const vect2& obj);

        int& operator[](int index);
        int operator[](int index) const;

        vect2& operator++();
        vect2& operator--();
        vect2 operator++(int);
        vect2 operator--(int);

        vect2& operator+=(const vect2& obj);
        vect2& operator-=(const vect2& obj);
        vect2& operator*=(int num);

        vect2 operator*(int num) const;

        // vect2& operator+(const vect2& obj);
        vect2& operator-(const vect2& obj);
        vect2& operator*(const vect2& obj);
        
        vect2 operator+(const vect2& obj) const;

        vect2 operator-();

        bool operator==(const vect2& obj);
        bool operator!=(const vect2& obj);

};
vect2 operator*(int num, const vect2&  obj);
std::ostream& operator<<(std::ostream& oss, const vect2& vec);
