// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: <2217465>
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------
// An Date class that contains the following member variables
// - year
// - month
// - day
// -----------------------------------------------------

#ifndef DATE_H
#define DATE_H

#include <string>
#include <iostream>

class Date {
    private:

    unsigned int year;
    unsigned int month;
    unsigned int day;
    
    public:

    Date();
    
    Date(unsigned int _year, unsigned int _month, unsigned int _day);
    Date(std::string _date);

    ~Date() = default;

    std::string str() const;

    void setDate(unsigned int _year, unsigned int _month, unsigned int _day);

    unsigned int getDay() const;
    unsigned int getMonth() const;
    unsigned int getYear() const;

    friend bool operator== (Date const &rhs, Date const &lhs);
    friend bool operator< (Date const &rhs, Date const &lhs);

    // custome
    bool validDate(const unsigned int _year, const unsigned int _month, const unsigned int _day) const;

};

#endif // DATE_H
