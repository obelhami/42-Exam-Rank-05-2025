#include "big.hpp"

bigint::bigint()
{
    value = "0";
}

bigint::bigint(unsigned int v)
{
    std::ostringstream ss;
    ss << v;
    value = ss.str();
}

void trim(std::string& value)
{
    size_t pos = value.find_first_not_of('0');
    if(pos == std::string::npos)
        value = "0";
    else
        value = value.substr(pos);
    
}

void check_digits(std::string& value)
{
    if(value.empty())
    {
        value = "0";
    }

    size_t i = 0;
    while(i < value.size())
    {
        if(!std::isdigit(static_cast<unsigned char>(value[i])))
        {
            value = "0";
            return;
        }
        i++;
    }
    
}

bigint::bigint(const std::string& v) : value(v)
{
    trim(value);
    check_digits(value);
}
bigint::bigint(const bigint& other)
{
    *this = other;
}
bigint& bigint::operator=(const bigint& other)
{
    if(this != &other)
    {
        value = other.value;
    }
    return *this;
}
bigint::~bigint(){}


const std::string bigint::get_value() const
{
    return value;
}

bigint& bigint::operator>>=(int k)
{
    *this = *this >> k;
    return *this;
}

bigint& bigint::operator<<=(int k)
{
    *this = *this << k;
    return *this;
}

bigint& bigint::operator<<=(const bigint& k)
{
    int shift_amount = 0;
    const std::string& str = k.get_value();

    for (size_t i = 0; i < str.size(); i++)
    {
        shift_amount = shift_amount * 10 + (str[i] - '0');
    }
    *this = *this << shift_amount;
    return *this;
}

bigint& bigint::operator>>=(const bigint& k)
{
     int shift_amount = 0;
    const std::string& str = k.get_value();

    for (size_t i = 0; i < str.size(); i++)
    {
        shift_amount = shift_amount * 10 + (str[i] - '0');
    }
    *this = *this >> shift_amount;
    return *this;
}

bigint& bigint::operator+=(const bigint& other)
{
    *this = *this + other;
    return *this;
}

bigint bigint::operator++(int)
{
    bigint copy  = *this;
    *this = *this + bigint(1);
    return copy;
}

bigint& bigint::operator++()
{
    *this = *this + bigint(1);
    return *this;
}

bigint  operator+(const bigint& a, const bigint& b)
{
    const std::string& s1 = a.get_value();
    const std::string& s2 = b.get_value();
    std::string result;

    int carry = 0;
    int i = (int)s1.size() - 1;
    int j = (int)s2.size() - 1;

    while(i >= 0 || j >= 0 || carry > 0)
    {
        int digitA = 0;
        if(i >= 0)
            digitA = s1[i] - '0';

        int digitB = 0;
        if(j >= 0)
            digitB = s2[j] - '0';

        int sum = digitA + digitB + carry;
        int outcome = sum % 10;
        carry = sum / 10;

        result.push_back(char('0' + outcome));
        i--;
        j--;
    }
    std::reverse(result.begin(), result.end());
    return bigint(result);
}

bigint  operator>>(const bigint& a,  int k)
{
    std::string result = a.get_value();

    if( k <= 0)
        return a;

    int size = result.size();

    if(k >= size)
        return bigint("0");

    result.erase(size - k);
    return bigint(result);

}
bigint  operator<<(const bigint& a,  int k)
{
     std::string result = a.get_value();

    if( k <= 0)
        return a;


    if (result == "0")
        return a;

    result.append(k, '0');
    return bigint(result);
}
bigint  operator<<(const bigint& a, const bigint& b)
{
    const std::string& str = b.get_value();
    int shift_amount = 0;

    for(size_t i = 0; i < str.size(); i++)
    {
        shift_amount = shift_amount * 10 + (str[i] - '0');
    }
    return (a << shift_amount);

}

bigint  operator>>(const bigint& a, const bigint& b)
{
    const std::string& str = b.get_value();
    int shift_amount = 0;

    for(size_t i = 0; i < str.size(); i++)
    {
        shift_amount = shift_amount * 10 + (str[i] - '0');
    }
    return (a >> shift_amount);
}



int compare(const std::string& a, const std::string& b)
{
    if(a.size() < b.size())
        return -1;

    if(a.size() > b.size())
        return 1;

    if(a == b)
        return 0;

    if(a < b)
        return -1;
    if(a > b)
        return 1;

    return 0;
    
}

bool operator==(const bigint &a, const bigint &b)
{
    if(compare(a.get_value(), b.get_value()) == 0)
        return true;
    else
        return false;
}

bool operator!=(const bigint &a, const bigint &b)
{
    if(compare(a.get_value(), b.get_value()) != 0)
        return true;
    else
        return false;
}
bool operator<(const bigint &a, const bigint &b)
{
    if(compare(a.get_value(), b.get_value()) == -1)
        return true;
    else
        return false;
}
bool operator<=(const bigint &a, const bigint &b)
{
    if(compare(a.get_value(), b.get_value()) <= 0)
        return true;
    else
        return false;
}
bool operator>(const bigint &a, const bigint &b)
{
    if(compare(a.get_value(), b.get_value()) == 1)
        return true;
    else
        return false;
}
bool operator>=(const bigint &a, const bigint &b)
{
    if(compare(a.get_value(), b.get_value()) >= 0)
        return true;
    else
        return false;
}

std::ostream& operator<<(std::ostream& out, const bigint& obj)
{
    out << obj.get_value();
    return out;
}