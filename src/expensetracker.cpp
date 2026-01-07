// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: <2217465>
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------
#include "expensetracker.h"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <sstream>
#include "lib_json.hpp"




// ## Name: getMonth()
//
// Basic constructor for the ExpenseTracker object.
// Creates memory for the Category object list.
ExpenseTracker::ExpenseTracker() {
    this->data = new std::list<Category>();
    //std::cout << "list create:  " << data << std::endl;
};


// ## Name: getMonth()
//
// Default destructor for the ExpenseTracker object.
// runs the memory clean for all remaining objects
// then removes the memory resurved for the list.
ExpenseTracker::~ExpenseTracker() {
    std::list<Category>& temp = *data;
    for(auto it = temp.begin(); it != temp.end(); it++) {
        it->clean();
    }
    delete this->data;
}



// ## Name: getMonth()
//
// Function to get the number of Category objects stored,
// in the ExpenseTracker object.
// returns `unsigned in` num object.
unsigned int ExpenseTracker::size() const {
    std::list<Category>& temp = *data;
    //std::cout << "list size:  " << data << std::endl;
    return temp.size();
}



// ## Name: getMonth()
//
// Function to create a new Category object in the ExpenseTracker object.
// takes:
// - `std::string` category identifyer
//
// returns:
// if exist: the `Category&` object that allredy present.
// else:
// - adds new Category to the ExpenseTracker list.
// - returns `Category&` of the new object. 
Category& ExpenseTracker::newCategory(const std::string categoryIdent){
    std::list<Category>& temp = *this->data;
    for (auto cat = temp.begin(); cat != temp.end(); cat++){
        if (cat->getIdent() == categoryIdent) {
            Category& ref = *cat;
            return ref;
        }
    }
    Category *newCat = new Category(categoryIdent);
    Category& ref = *newCat;
    temp.push_back(*newCat);
    return ref;

    throw std::runtime_error("new catagory failed to add.");
};



// ## Name: getMonth()
//
// Function to add an existing Category object to the ExpenseTracker list.
// takes:
// - `Category` category
//
// returns:
// if exists:
// - merges the two Category objects
// - returns `false`
//
// else:
// - adds category to ExpenseTracker list
// - returns `true`
bool ExpenseTracker::addCategory(const Category category) {
    std::list<Category>& temp = *this->data;
    for (auto cat = temp.begin(); cat != temp.end(); cat++){
        if (cat->getIdent() == category.getIdent()) {
            nlohmann::json j;
            try
            {
                j = nlohmann::json().parse(category.str());
            }
            catch(const std::exception& e)
            {
                throw std::runtime_error("add catagory failed to add.");
            }
            
            auto merge = j.begin();;
            for (unsigned int i = 0; i < j.size(); i++) {
                cat->addItem(category.getItem(merge.key()));
                merge++;
            }
            return false;
        }
    }
    temp.push_back(category);
    return true;

    
};



// ## Name: getMonth()
//
// Function to get a Category from the ExpenseTracker list.
// takes:
// - `std::string` of the Category identifyer.
//
// #### returns:
// exists: the `Category` object
// else `throw std::out_of_range`
Category ExpenseTracker::getCategory(const std::string categoryIdent) {
    std::list<Category>& temp = *data;
    for (auto cat = temp.begin(); cat != temp.end(); cat++){
        if (cat->getIdent() == categoryIdent) {
            //std::cout << cat->getIdent() << "  " << cat->size() << std::endl;
            
            return *cat;
        }
    }
    throw std::out_of_range("no such category exists");
};


// ## Name: getMonth()
//
// Function to delete a Category from the ExpenseTracker list,
// and cleans the category memory.
// takes:
// - `std::string` category identifyer
//
// returns `true` if sucsesful.
// else `throw std::out_of_range` 
bool ExpenseTracker::deleteCategory(const std::string categoryIdent) {
    std::list<Category>& temp = *data;
    for (auto cat = temp.begin(); cat != temp.end(); cat++){
        if (cat->getIdent() == categoryIdent) {
            temp.remove(*cat);
            cat->clean();
            return true;
        }
    }
    throw std::out_of_range("no such category exists");
};


// ## Name: getMonth()
//
// Function to get the combind value of all the category's in ExpenseTracker.
// returns:
// - combined `Category.getSum()` for all items in the list
// - or `0` if the list is empty
double ExpenseTracker::getSum() const {
    double value = 0;
    std::list<Category>& temp = *data;
    for (auto cat = temp.begin(); cat != temp.end(); cat++){
        value = value + cat->getSum();
    }
    return value;
};



// ## Name: getMonth()
//
// Function to load in the json data from a file, and parse it into,
// objects used in the program. 
//
// Done using the provided library for de-sirialising.
// The code should treat objects with the same data as diffrent object,
// witch will be merged when the latter objects are added to the respective,
// lists.
//
// #### Takes:
// - `std::string` file path/file name
//
// returns:
// - `throw std::runtime_error` if file not found.
// - returns the ExpenseTracker object containing all data/objects
//   that was containd inside the json file.
void ExpenseTracker::load(const std::string dbName) {
    
    nlohmann::json j;
    std::fstream file;
    file.clear();

    file.open(dbName);
    if (file.fail()) {
        throw std::runtime_error("file cannot be found.");
    }

    std::stringstream ss("");
    ss.clear();

    std::string test;
    while (getline(file, test)){
        ss << test;
    }


    j = nlohmann::json().parse(ss.str());

    for (auto it = j.begin(); it != j.end(); it++){

        Category& cat = newCategory(it.key());

        for (auto i = it.value().begin(); i != it.value().end(); i++) {

            auto iData = i.value().begin();
            double amount = std::stod(iData.value().dump());
            iData++;

            std::string dataString = iData.value().dump();

            dataString.erase(0,1);
            dataString.erase(dataString.size() -1);

            Date date = Date(dataString);
            iData++;

            std::string des = iData.value().dump();
            des.erase(0,1);
            des.erase(des.size() -1);
            iData++;
            
            Item& item = cat.newItem(i.key(), des, amount, date);

            int numTags = iData.value().size();
            auto tag = iData.value().begin();
            for (int i = 0; i < numTags; i++) {
                std::string _tag = tag.value().dump();
                _tag.erase(0,1);
                _tag.erase( _tag.size() -1);
                item.addTag(_tag);

                tag++;
            }

            
        }

        
        
    }



};



// ## Name: getMonth()
//
// Function to take the data containd in the ExpenseTracker object.
// and serialise it into Json before outputing it to a json file.
//
// My function relies on a combination of sierialisation from the 
// provided lib, and string formating.
//
// This function uses the lib parser to ensure that the outputed json
// is of the correct format before it is saved to the file.
//
// takes:
// - `std::string` file path/ file name
//
// returns:
// - `throw std::runtime_error` if file not found
// - outputs serialised json data.
void ExpenseTracker::save(const std::string filePath) {
    //std::list<Category>& temp = *this->data;
    nlohmann::json j;
    j = nlohmann::json().parse(this->str());
    
    //std::cout << "size: " <<j.dump() << std::endl;

    std::fstream file;
    file.clear();

    file.open(filePath, std::ofstream::out | std::ofstream::trunc);
    if (file.fail()) {
        throw std::runtime_error("file cannot be found.");
    }
    
    file << j.dump();
};



// ## Name: getMonth()
//
// Function to show equivelence between two ExpenseTracker objects.
// based on the data they contain.
// takes:
// - `ExpenseTracker &lhs`
// - `ExpenseTracker &rhs`
//
// returns:
// - `true` if eqivelent
// - else `false`
bool operator==(const ExpenseTracker &lhs, const ExpenseTracker &rhs) {
    if (*lhs.data == *rhs.data) {
        return true;
    }else {
        return false;
    }
    
};



// ## Name: getMonth()
//
// Function used to output the json string of the ExpenseTracker object.
// since this is also used in the serialisation, it uses a json object 
// to aid in the string construction.
//
// returns:
// - `std::string` json representation of ExpenseTracker object.
std::string ExpenseTracker::str() const {
    std::list<Category>& temp = *data;
    std::stringstream ss;
    ss << "{";

    auto cat = temp.begin();
    for (unsigned int i = 0; i < temp.size(); i++) {
        if (i == temp.size() - 1) {
            ss << "\"" << cat->getIdent() << "\"" << ":" << cat->str();
        }else {
            ss << "\"" << cat->getIdent() << "\"" << ":" << cat->str() << ",";
        }
        cat++;
    }
    ss << "}";
    nlohmann::json j;

    j = nlohmann::json().parse(ss.str());
    return j.dump();
}