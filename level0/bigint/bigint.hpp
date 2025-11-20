#pragma once

#include <iostream>
#include <sstream>
#include <algorithm>
#include <string>

class bigint 
{
	private:
		std::string value;
	public:
		bigint();
		bigint(const bigint& obj);
		bigint& operator=(const bigint& obj);
		bigint(unsigned int number);
		bigint(const std::string &str);
		~bigint();

		const std::string get_value() const;

		
		bigint& operator++();
		bigint operator++(int);
		
		bigint& operator>>=(int k);
		bigint& operator<<=(int k);
		bigint& operator>>=(const bigint& obj);
		bigint& operator<<=(const bigint& obj);

		bigint& operator+=(const bigint& obj);
		
};

bigint operator<<(const bigint& a, int k);
bigint operator>>(const bigint& a, int k);
bigint operator<<(const bigint& a, const bigint& b);
bigint operator>>(const bigint& a, const bigint& b);

int compare(std::string a, std::string b);


bool	operator<=(const bigint& a, const bigint& b);
bool	operator>=(const bigint& a, const bigint& b);
bool	operator==(const bigint& a, const bigint& b);
bool	operator!=(const bigint& a, const bigint& b);
bool	operator>(const bigint& a, const bigint& b);
bool	operator<(const bigint& a, const bigint& b);

bigint operator+(const bigint& a, const bigint& b);
std::ostream& operator<<(std::ostream& oss, const bigint& v);