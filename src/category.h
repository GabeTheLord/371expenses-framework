// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: <2217465>
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------
// A Category contains one or more Expense Items, each with
// their own identifier ('ident').
// -----------------------------------------------------

#ifndef CATEGORY_H
#define CATEGORY_H

#include <string>
#include <list>
#include "item.h"

class Category {
    private:

    std::string categoryIdent;
    std::list<Item> * items;

    public:

    Category(const std::string _categoryIdent);
    ~Category() = default;

    unsigned int size() const;
    std::string getIdent() const;
    Item getItem(std::string itemIdent) const;
    double const getSum();

    void setIdent(const std::string _categoryIdent);
    Item& newItem(std::string _id, std::string _description, double _amount, Date _date);
    bool addItem(const Item _item);
    bool deleteItem (const std::string itemIdent);

    friend bool operator==(const Category &lhs, const Category &rhs);

    std::string str() const;

    void clean();

};

#endif // CATEGORY_H
