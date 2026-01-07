// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: <2217465>
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------
// The root object that holds all data for 371expenses. This
// class contains Categories, which in turn hold Expense Items,
// which have a description, amount, and date
// -----------------------------------------------------

#ifndef EXPENSETRACKER_H
#define EXPENSETRACKER_H

#include <list>
#include <string>
#include "category.h"

class ExpenseTracker {
    private:

    std::list<Category> * data;

    public:

    ExpenseTracker();
    ~ExpenseTracker();

    unsigned int size() const;
    Category getCategory(const std::string categoryIdent);
    double getSum() const;


    Category& newCategory(const std::string categoryIdent);
    bool addCategory(const Category category);
    bool deleteCategory(const std::string categoryIdent);

    void load(const std::string dbName);
    void save(const std::string filePath);

    friend bool operator==(const ExpenseTracker &lhs, const ExpenseTracker &rhs);

    std::string str() const;


};

#endif // EXPENSETRACKER_H
