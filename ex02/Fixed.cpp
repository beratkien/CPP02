#include "Fixed.hpp"
#include <cmath>

Fixed::Fixed() : _rawBits(0){}
Fixed::~Fixed(){}

Fixed::Fixed(const Fixed& other)
{
    *this = other;
}

Fixed& Fixed::operator=(const Fixed& other)
{
    if(this != &other)
        this->_rawBits = other.getRawBits();
    return *this;
}



int Fixed::getRawBits(void) const
{
    return this->_rawBits;
}

void Fixed::setRawBits(int const raw)
{
    this->_rawBits = raw;
}

Fixed::Fixed(const int n) 
{
    _rawBits = n << _fractionalBits;
}

Fixed::Fixed(const float n)
{
    _rawBits = (int)roundf(n * (1 << _fractionalBits));
}

float Fixed::toFloat(void) const
{
    return (float)_rawBits / (float)(1 << _fractionalBits);
}

int Fixed::toInt(void) const
{
    return _rawBits >> _fractionalBits;
}

std::ostream& operator<<(std::ostream& os, const Fixed& f)
{
    os << f.toFloat();
    return os;
}

bool Fixed::operator>(const Fixed& other) const
{
    return _rawBits > other._rawBits;
}
bool Fixed::operator<(const Fixed& other) const
{
    return _rawBits < other._rawBits;
}
bool Fixed::operator>=(const Fixed& other) const
{
    return _rawBits >= other._rawBits;
}
bool Fixed::operator<=(const Fixed& other) const
{
    return _rawBits <= other._rawBits;
}
bool Fixed::operator==(const Fixed& other) const
{
    return _rawBits == other._rawBits;
}
bool Fixed::operator!=(const Fixed& other) const
{
    return _rawBits != other._rawBits;
}

Fixed Fixed::operator+(const Fixed& other) const
{
    Fixed r;
    r.setRawBits(this->_rawBits + other._rawBits);
    return r;
}

Fixed Fixed::operator-(const Fixed& other) const
{
    Fixed r;
    r.setRawBits(this->_rawBits - other._rawBits);
    return r;
}

Fixed Fixed::operator*(const Fixed& other) const
{
    Fixed r;
    long tmp = (long)this->_rawBits * (long)other._rawBits;
    r.setRawBits((int)(tmp >> _fractionalBits));
    return r;
}

Fixed Fixed::operator/(const Fixed& other) const
{
    Fixed r;
    if(other._rawBits == 0)
    {
        r.setRawBits(0);
        return r;
    }
    long tmp = ((long)this->_rawBits << _fractionalBits);
    r.setRawBits((int)(tmp / other._rawBits));
    return r;
}

Fixed& Fixed::operator++()
{
    _rawBits++;
    return *this;
}
Fixed Fixed::operator++(int)
{
    Fixed tmp(*this);
    _rawBits++;
    return tmp;
}
Fixed& Fixed::operator--()
{
    _rawBits--;
    return *this;
}
Fixed Fixed::operator--(int)
{
    Fixed tmp(*this);
    _rawBits--;
    return tmp;
}

Fixed& Fixed::max(Fixed& a, Fixed& b)
{
    return (a > b) ? a : b;
}
const Fixed& Fixed::max(const Fixed& a, const Fixed& b)
{
    return (a > b) ? a : b;
}
Fixed& Fixed::min(Fixed& a, Fixed& b)
{
    return (a < b) ? a : b;
}
const Fixed& Fixed::min(const Fixed& a, const Fixed& b)
{
    return (a < b) ? a : b;
}


