// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: <2217465>
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------

#include "category.h"
#include "item.h"
#include <list>
#include <iostream>
#include <sstream>
#include <string>
#include "lib_json.hpp"



// ## Name: getMonth()
//
// Constructor for the Catagory class, takes:
// - `std::string _categoryIdent`
// saves memory for the Item list
// returns Category object;
Category::Category(const std::string _categoryIdent) : categoryIdent(_categoryIdent) {
    items = new std::list<Item>();
    
};


// ## Name: getMonth()
//
// Function used to clean the Object memory data when no longer,
// in use.
void Category::clean() {
    std::list<Item>& temp = *items;
    for(auto it = temp.begin(); it != temp.end(); it++) {
        it->clean();
    }
    delete this->items;
}


// ## Name: getMonth()
//
// Function to get the number of Item objects
// stored in the category object.
// returns `unsigned int` of size.
unsigned int Category::size() const {
    std::list<Item>& temp = *items;
    return temp.size();
}


// ## Name: getMonth()
//
// Function to get the object Identifyer
// return `std::string` identifyer.
std::string Category::getIdent() const {
    return this->categoryIdent;
};


// ## Name: getMonth()
//
// Function to set the category Identifyer.
// - Takes `std::string` identifyer.
void Category::setIdent(const std::string _categoryIdent) {
    this->categoryIdent = _categoryIdent;
}



// ## Name: getMonth()
//
// Function to create a new Item object as part of the Category Object.
// If an Item with the same Identifyer allready exits:
//      The existing object is overwritten
//          - description
//          - amount
//          - date
// If the Item object does not exist that a new Item is created,
// and pused into the Category's Item list.
//
// Function returns `Item&` item refrence.
Item& Category::newItem(std::string _id, std::string _description, double _amount, Date _date) {
    std::list<Item>& temp = *this->items;

    for (auto item = temp.begin(); item != temp.end(); item++)
    {
        Item& itemRef = *item;
        if (itemRef.getIdent() == _id)
        {
            item->setDescription(_description);
            item->setAmount(_amount);
            item->setDate(_date);
            return itemRef;
        }
    }

    Item *i = new Item(_id, _description, _amount, _date);
    Item& ref = *i;

    
    temp.push_back(*i);
    return ref;

    throw std::runtime_error("failed to add item to catagory");
    

};


// ## Name: getMonth()
//
// Function to add a Item to the Category object.
// if an existing tag has the same identifyer.
//  - the tags should be merged <- non funtional
//  - description should be overwritten by the item being added
//  - amount should be overwritten by the item being added
//  - date overwritten by the item being added
//  - false should be returned.
// else the Item object should be added to the Item list.
bool Category::addItem(const Item _item) {
    std::list<Item>& temp = *this->items;
    for (auto item = temp.begin() ; item != temp.end(); item++) {
        if (item->getIdent() == _item.getIdent()){
            item->setDescription(_item.getDescription());
            item->setAmount(_item.getAmount());
            item->setDate(_item.getDate());
            return false;
        }
    }
    temp.push_back(_item);

    return true;
}


// ## Name: getMonth()
//
// Function to get an Item based on its Identifyer.
// - takes `std::string` identifyer
// returns `Item` object if it exists.
// else `thows std::out_of_range`
Item Category::getItem(const std::string itemIdent) const {
    std::list<Item>& temp = *items;
    for (auto item = temp.begin() ; item != temp.end(); item++) {
        if (item->getIdent() == itemIdent){
            return *item;
        }
    }
    throw std::out_of_range("invalid item argument(s).");
}


// ## Name: getMonth()
//
// Function to get the total of all values,
// of the Items in a Category sumed.
// will return `0` if no items exist.
double const Category::getSum() {
    std::list<Item>& temp = *items;
    double sum = 0;
    for (auto item = temp.begin() ; item != temp.end(); item++) {
        sum = sum + item->getAmount();
    }
    return sum;
};



// ## Name: getMonth()
//
// Function to remove an item from a category list.
// takes a `std::string` as an argument.
// if the item exist:
// - remove the item object from the list.
// - clean the Item for memory management
// - return `true`
//
// Else `throw std::out_of_range`
bool Category::deleteItem(const std::string itemIdent) {
    std::list<Item>& temp = *items;
    for (auto item = temp.begin() ; item != temp.end(); item++) {
        if (item->getIdent() == itemIdent){
            temp.remove(*item);
            item->clean(); //memory management
            return true;
        }
    }
    throw std::out_of_range("no such item exists.");
}


// ## Name: getMonth()
//
// Function to determin if two category Objects are equivelent.
// takes:
// - `Category &lhs`
// - `Category &rhs`
//
// returns `true` if:
// - the Identifyer is the same
// - and the item lists are the same
//
// else returns `false`. 
bool operator==(const Category &lhs, const Category &rhs) {
    
    if (lhs.getIdent() != rhs.getIdent()){
        return false;
    }else if (*lhs.items != *rhs.items){
        return false;
    }else {
        return true;
    }
}


// ## Name: getMonth()
//
// Function to get the json representation of,
// the Category object and all its items.
// returns `std::string` object representation
//
// This is done in a format commpatable with json
// to be serialised fully later.
std::string Category::str() const {
    std::list<Item>& temp = *items;
    std::stringstream ss("");

    ss << "{";
    if (temp.empty()) {
        ss << "}";
    }else {
        auto item = temp.begin();
        for (unsigned int i = 0; i < temp.size(); i++) {
            if (i == (temp.size() -1)) {
                ss << "\"" << item->getIdent() << "\"" << ":" << item->str() << "}";
            }else {
                ss << "\"" << item->getIdent() << "\"" << ":" << item->str() << ",";
            }
            item++;
        }
    }
    return ss.str();
}
