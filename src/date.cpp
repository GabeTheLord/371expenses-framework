// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: <2217465>
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------

#include "date.h"
#include <string>
#include <sstream>
#include <ctime>
#include <iostream>



// ## Name: Date()
//
// The default constructor for the Date class
// creates the date object with the current date.
//
// Not working in some instances.
//
// returns: A default `Date` class.
//
// ### Example:
// Date examp = Date(); 
Date::Date(){
    time_t now;
    time(&now);
    Date date;
    
    
    this->year = localtime(&now)->tm_year;
    this->month = localtime(&now)->tm_mon;
    this->day = localtime(&now)->tm_mday;
};

// ## Name: Date()
//
// Overloaded Date constructor, creates a object with the provided input data.
// This class takes individual varibles:
// - unsigned int _year
// - unsigned int _month
// - unsigned int _day
//
// And will validate the input data before returning the Date object.
// return: `Date` instance
//
// ### Example:
// Date examp = Date(2222, 2, 10);
Date::Date(unsigned int _year, unsigned int _month, unsigned int _day) : year(_year), month(_month), day(_day) {  
    if (!validDate(_year, _month, _day)){
        throw std::out_of_range("date out of range");
    }
 };


// ## Name: Date()
//
// Date constroctor that returnes a Date object based on the
// Input string:
// - `std::string` _date
//
// The string must be of format YYYY-MM-DD, and be a valid date.
// return: `Date` object.
//
// ### Example:
// Date examp = Date("2025-04-27");
Date::Date(std::string _date){

    std::stringstream ss;
    ss.clear();
    
    // validate the string uses correct punctuation
    if (_date[4] != '-' || _date[7] != '-'){
        throw std::invalid_argument("date format incorrect use [ - ]");
    }
    // validate that the format is consistant with YYYY-MM-DD
    if (_date.length() != 10){
        throw std::invalid_argument("date format incorect length incorrect");
    }
    

    ss << _date[0] << _date[1] << _date[2] << _date[3];
    unsigned int _year = std::stoi(ss.str());
    ss.clear();
    ss.str("");

    ss << _date[5] << _date[6];
    unsigned int _month = std::stoi(ss.str());
    ss.clear();
    ss.str("");
    
    ss << _date[8] << _date[9];
    unsigned int _day = std::stoi(ss.str());
    ss.clear();
    ss.str("");

    if (!validDate(_year, _month, _day)){
        throw std::out_of_range("date out of range");
    }
    
    this->setDate(_year, _month, _day);
};


// ## Name: str()
//
// The to_string function of this class, will render the data
// of this object into the form: YYYY-MM-DD
// returns:
// - `std::string` date as YYYY-MM-DD
//
// ### Example:
// Date examp = Date("2025-04-27");
// examp.str();
std::string Date::str() const {
    std::stringstream ss;
    ss << this->year << "-" << this->month << "-" << this->day;
    
    return ss.str(); 
}


// ## Name: setDate()
//
// function to change all data variables of a Date object.
// - _day
// - _month
// - _year
// this function will validate the date before cahnging the object variables.
//
// ### Example:
// Date examp = Date("2025-04-27");
// examp.setDate(1,1,1)
void Date::setDate(unsigned int _year, unsigned int _month, unsigned int _day) {
    if (!validDate(_year, _month, _day)){
        throw std::out_of_range("date out of range");
    }

    this->year = _year;
    this->month = _month;
    this->day = _day;
};


// ## Name: getYear()
//
// Function to get the variable
// - `unsigned in` year
// from the Date object
//
// ### Example:
// Date examp = Date("2025-04-27");
// examp.getYear();
unsigned int Date::getYear() const {
    return this->year;
}


// ## Name: getMonth()
//
// Function to get the variable
// - `unsigned int` month
// from the Date object
//
// ### Example:
// Date examp = Date("2025-04-27");
// examp.getMonth();
unsigned int Date::getMonth() const {
    return this->month;
};


// ## Name: getDay()
//
// Function to get the variable
// - `unsigned int` day
// from the Date object
//
// ### Example:
// Date examp = Date("2025-04-27");
// examp.getDay();
unsigned int Date::getDay() const {
    return this->day;
};


// ## Name: ==
//
// Function using `==` to ensure all member variables,
// - `year`
// - `month`
// - `day`
// are equal.
// `return true` if so
// else `return false`
//
// ### Example:
// Date examp1 = Date("2025-04-27");
// Date examp2 = Date("2025-04-27");
// if(examp1 == examp2){
// ...
//}
bool operator==(Date const &rhs, Date const &lhs)
{
    
    if (rhs.getYear() != lhs.getYear()) {
        return false;
    }else if (rhs.getMonth() != lhs.getMonth())
    {
        return false;
    }else if (rhs.getDay() != lhs.getDay())
    {
        return false;
    }else {
        return true;
    }
    
    // throw std::uncaught_exception();
    
}



// ## Name: <
//
// This function shows that the date provided first is,
// chronologically before the second date provided
// it takes two variables as refrences:
// - `&lhs`
// - `&rhs`
// and returns `true` if the first date if beffore the second
// otherwise return `false`.
//
// __WARNING__: this function will return `false` if the dates are equal.
//
// ### Example:
// Date examp1 = Date("2025-04-27");
// Date examp2 = Date("2025-04-27");
// if(examp1 < examp2){
// ...
//}
bool operator<(Date const &rhs, Date const &lhs)
{
    if (rhs.getYear() == lhs.getYear()){
        if (rhs.getMonth() == lhs.getMonth()) {
            return (rhs.getDay() < lhs.getDay());
        }else {
            return (rhs.getMonth() < lhs.getMonth());
        }
        
    }else{
        return (rhs.getYear() < lhs.getYear());
    }

    
}


/** 
 * --------------------------
 * Custome methods
 * --------------------------
 */

// ## Name: validDate()
//
// This function is used to validate that the date is valid
// if the date is valid will return `true`.
// else will return `false`.
bool Date::validDate(const unsigned int _year, const unsigned int _month, const unsigned int _day) const
{
    if (_month < 1 || _month > 12) {
        return false;
    }

    // need to implement a better day fail counter
    if (_day < 0 || _day > 31) {
        return false;
    }

    return true;
};