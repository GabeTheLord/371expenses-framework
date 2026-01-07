// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: <2217465>
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------
// An Item class contains multiple 'tags' (e.g., a tag might be 'home' and
// another tag could be 'uni'). An Item also has a description (e.g. 'Costa
// Coffee'), a double amount (e.g. 2.55), and date associated with it. 
// -----------------------------------------------------

#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <list>
#include "date.h"

class Item {
    private:

    std::string id; // constant maybe
    std::string description;
    double amount;
    Date date;
    std::list<std::string> * tags;

    public:

    Item(std::string _id, std::string _description, double _amount, Date _date);
    //Item();
    ~Item() = default;

    void clean(); 

    std::string getIdent() const;
    std::string getDescription() const;
    double getAmount() const;
    Date getDate() const;
    
    void setDescription(const std::string _description);
    void setAmount(const double _amount);
    void setDate(const Date _date);

    bool addTag(const std::string tag);
    bool deleteTag(const std::string tag);
    unsigned int numTags() const; // may not be const
    bool containsTag(const std::string tag) const; // recheck const


    friend bool operator==(const Item &lhs, const Item &rhs);

    std::string str() const;
    

};

#endif // ITEM_H
