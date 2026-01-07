// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: <2217465>
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------

#include "item.h"
#include "lib_json.hpp"
#include <string>
#include <iostream>
#include <sstream>


// ## Name: Item()
//
// Function that takes 4 paramiters and constructs a Item object:
// - `std::string _id`
// - `std::string _description`
// - `double _amount`
// - `Date _date`
// The object also resurves memory for the tag list
// returns a `Date` object.
//
// ### Example:
Item::Item(std::string _id, std::string _description, double _amount, Date _date) : id(_id), description(_description), amount(_amount), date(_date){
    tags = new std::list<std::string>();

};


// ## Name: getMonth()
//
// Function to clean resurved memory data.
void Item::clean() {
    delete this->tags;
}


// ## Name: getMonth()
//
// Function to get the Ident for the item object.
// returns object `id`.
std::string Item::getIdent() const {
    return this->id;
};


// ## Name: getMonth()
//
// Function to get the Description for the item object.
// returns object `Description`.
std::string Item::getDescription() const {
 return this->description;
};


// ## Name: getMonth()
//
// Function to set the Description for the item object.
// changes object `Description`.
void Item::setDescription(const std::string _description) {
    this->description = _description;
};


// ## Name: getMonth()
//
// Function to add a tag to the Item object
// takes the tag as:
// - `std::string tag`
// returns `true` if added.
// returns `false` if the tag already existed.
bool Item::addTag(const std::string tag) {
    std::list<std::string>& temp = *tags;

    if (containsTag(tag)){
        return false;
    }
    temp.push_back(tag);

    return true;
};


// ## Name: getMonth()
//
// Function removes a tage from the Item object
// takes a tag to remove as:
// - `std::string tag`
// returns `true` if removed
// throws `std::out_of_range` otherwise.
bool Item::deleteTag(const std::string tag) {
    std::list<std::string>& temp = *tags;

    if (containsTag(tag)){
        temp.remove(tag); // may carry risk if trigerd on incorect value.
        return true;
    }

    throw std::out_of_range("the tag does not exist");
}


// ## Name: getMonth()
//
// Function gets the number of tag's assosiated with
// the Item object, and returns them as a `int`.
unsigned int Item::numTags() const {
    std::list<std::string>& temp = *tags;
    return temp.size();
}



// ## Name: getMonth()
//
// Function to find if a Item object contains a tag.
// Tag given as:
// - `std::string tag`
// returns `true` if tag exists.
// returns `false` if tag does not exists.
bool Item::containsTag(const std::string tag) const {
    std::list<std::string>& temp = *tags;
    for (auto lisTag = temp.begin() ; lisTag != temp.end(); lisTag++) {
        if (tag == *lisTag){
            return true;
        }
    }
    return false;
};


// ## Name: getMonth()
//
// Function the get the Item variable amount.
double Item::getAmount() const {
    return this->amount;
};


// ## Name: getMonth()
//
// Function to change Item variable amount.
void Item::setAmount(const double _amount) {
    this->amount = _amount;
}


// ## Name: getMonth()
//
// Function to get the `Date` Object of the Item.
Date Item::getDate() const {
    return this->date;
};


// ## Name: getMonth()
//
// Function to set the Date of the Item object.
// Takes a `Date` object.
void Item::setDate(const Date _date) {
    this->date = _date;
};


// ## Name: getMonth()
//
// Function to compaire two Item objects.
// takes two Item objects:
// - `Item &lhs`
// - `Item &rhs`
// returns `true` if:
// - same identifyer
// - same date
// - same description
// - same tag(s)
// return `false` oterwise.
bool operator==(const Item &lhs, const Item &rhs)
{

    if (lhs.id != rhs.id) {
        return false;
    }else if (lhs.description != rhs.description) {
        return false;
    }else if (!(lhs.date == rhs.date)) {
        return false;
    }else if (lhs.amount != rhs.amount) {
        return false;
    }else if (*lhs.tags != *rhs.tags) {
        return false;
    }else {
        return true;
    }
};



// ## Name: getMonth()
//
// Function to convert an Item object to a Json string
// I'm using this to re-serialise the object data
// I am using the provided json lib for most of the base components.
// 
// returns `json std::string`
std::string Item::str() const {
    std::list<std::string>& temp = *tags;
    nlohmann::json j;
    j = {{"amount", this->getAmount()},{"date", this->getDate().str()},
        {"description", this->getDescription()}, {"tags", temp}};
    return j.dump();
}