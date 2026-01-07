// -----------------------------------------------------
// CSC371 Advanced Object Oriented Programming (2024/25)
// Department of Computer Science, Swansea University
//
// Author: <2217465>
//
// Canvas: https://canvas.swansea.ac.uk/courses/52781
// -----------------------------------------------------

#include "371expenses.h"
#include "lib_cxxopts.hpp"
#include "date.h"

// ## Name: getMonth()
//
//
//
// ## Example:
int App::run(int argc, char *argv[]) {
  
    
  auto options = App::cxxoptsSetup();

    auto args = options.parse(argc, argv);

    // Print the help usage if requested
    if (args.count("help")) {
      std::cout << options.help() << '\n';
      return 0;
    }

    // Open the database and construct the ExpenseTracker
    const std::string db = args["db"].as<std::string>();

    ExpenseTracker etObj{};
    // Only uncomment this once you have implemented the load function!
    etObj.load(db);
    unsigned int baseArgs = 1;

    if (args.count("db") > 0)
    {
      baseArgs = baseArgs + 1;
    }

    // try parsing arguments and exit if there is an exception
    const Action a = parseActionArgument(args);
    switch (a)
    {
    case Action::CREATE:
      if (args.arguments().size() <= baseArgs)
      {
        std::cerr << "Error: missing category, item, amount, description argument(s).";
        return 1;
      }
      else
      {
        std::string catName = args["category"].as<std::string>();
        Category newCat = Category(catName);
        // std::cout << catName;
        etObj.addCategory(newCat);

        if (args.count("item") > 0)
        {

          std::string itemName = args["item"].as<std::string>();

          std::string itemDescription = "";

          double amount = 0;
          std::string date;
          // Date itemDate = Date();

          // std::cout << itemDate.str() << "\n";
          if (args.count("description") > 0)
          {
            itemDescription = args["description"].as<std::string>();
          }
          else
          {
            itemDescription = "";
          }

          if (args.count("amount") > 0)
          {
            amount = stod(args["amount"].as<std::string>());
          }

          if (args.count("date") > 0)
          {
            date = args["date"].as<std::string>();
          }
          else
          {
            date = "2025-04-27";
          }

          Item newItem = Item{itemName, itemDescription, amount, Date(date)};

          if (args.count("tag") > 0)
          {
            newItem.addTag(args["tag"].as<std::string>());
          }

          etObj.getCategory(catName).addItem(newItem);
        }
      }
      etObj.save(db);

      break;
    case Action::JSON:
      
      if (args.arguments().size() <= baseArgs)
      {
        std::cout << getJSON(etObj);
      }
      else
      {
        if (args.count("category") > 0)
        {
          std::string catName = args["category"].as<std::string>();

          try
          {
            etObj.getCategory(catName);
            
          }
          catch(const std::exception& e)
          {
            std::cerr << "Error: invalid category argument(s).";
            return 1;
          }
          

          if (args.count("item") > 0)
          {
            try
            {
              std::cout << getJSON(etObj, catName, args["item"].as<std::string>());
            }
            catch (const std::exception &e)
            {
              std::cerr << "Error: invalid item argument(s).";
              return 1;
            }
          }
          else
          {
            std::cout << getJSON(etObj, catName);
          }
        }
        else
        {
          std::cerr << "Error: missing category argument(s).";
          return 1;
        }
      }

      break;
    case Action::UPDATE:
      throw std::runtime_error("update not implemented");
      break;
    case Action::DELETE:
    

      if (args.arguments().size() <= baseArgs)
      {
        throw std::runtime_error("missing category, item, amount, description argument(s).");
      }
      else
      {
        std::string catName = args["category"].as<std::string>();


        if (args.count("item") > 0)
        {

          std::string itemName = args["item"].as<std::string>();

          if (args.count("tag") > 0)
          {
            etObj.getCategory(catName).getItem(itemName).deleteTag(args["tag"].as<std::string>());
          }
          else
          {
            etObj.getCategory(catName).deleteItem(itemName);
          }
        }
        else
        {
          etObj.deleteCategory(catName);
        }
      }
      etObj.save(db);


      break;
    case Action::SUM:
      
      if (args.count("category") > 0) {
        std::string catName = args["category"].as<std::string>();
        try
        {
          Category cat = etObj.getCategory(catName);
        }
        catch(const std::exception& e)
        {
          std::cerr << "Error: invalid category argument(s).";
          return 1;
        }
        if (args.count("item") > 0) {
          try
          {
            std::cout << etObj.getCategory(catName).getItem(args["item"].as<std::string>()).getAmount();
          }
          catch(const std::exception& e)
          {
            std::cerr << "Error: invalid item argument(s).";
            return 1;
          }
          
        }else {

          try
          {
            std::cout << etObj.getCategory(catName).getSum();
          }
          catch (const std::exception &e)
          {
            std::cerr << "Error: invalid category argument(s).";
          }
        }
        
      }else {
        std::cout << etObj.getSum();
      }
      
      break;
    default:
      throw std::runtime_error("unknown action");
    }

    return 0;
}



// Create a cxxopts instance. You do not need to modify this function.
//
// Example:
//  auto options = App::cxxoptsSetup();
//  auto args = options.parse(argc, argv);
cxxopts::Options App::cxxoptsSetup() {
  cxxopts::Options cxxopts("371expenses", "Student ID: " + STUDENT_NUMBER + "\n");

  cxxopts.add_options()(
      "db", "Filename of the 371expenses database",
      cxxopts::value<std::string>()->default_value("database.json"))(

      "action",
      "Action to take, can be: 'create', 'json', 'update', 'delete', 'sum'.",
      cxxopts::value<std::string>())(

      "category",
      "Apply action (create, json, update, delete, sum) to a category. If you "
      "want to add a category, set the action argument to 'create' and the "
      "category argument to your chosen category identifier.",
      cxxopts::value<std::string>())(

      "description",
      "Apply action (create, update) to an expense description. If you want to "
      "add an expense item, set the action argument to 'create', the category "
      "argument to your chosen category identifier and the description "
      "argument to the expense description and the amount argument to the "
      "expense amount, and the id argument to the unique expense id.",
      cxxopts::value<std::string>())(

      "amount",
      "Apply action (create, update) to an expense amount. If you want to add "
      "an expense item, set the action argument to 'create', the category "
      "argument to your chosen category identifier and the description "
      "argument to the expense description and the amount argument to the "
      "expense amount, and the id argument to the unique expense id.",
      cxxopts::value<std::string>())(

      "item",
      "Apply action (create, update, json, delete) to an expense item "
      "identified by its id. If you want to update an expense item, set the "
      "action argument to 'update', the id argument to the expense identifier, "
      "the description argument to the updated expense description, and the "
      "amount argument to the updated expense amount.",
      cxxopts::value<std::string>())(

      "date",
      "When creating or updating an expense item, set the date flag to change "
      "the expense item's date to the one specified as an argument (e.g. "
      "'2024-11-23'). If the date argument is ommitted set the expense date "
      "to today's date when creating an expense item, and leave the date "
      "unchanged if omitted when updating an expense item.",
      cxxopts::value<std::string>())(

      "tag",
      "Apply action (create or delete) to a tag.  If you want to add a tag, "
      "set the action argument to 'create', the category argument to your "
      "chosen category identifier, the item argument to your chosen item "
      "identifier, and the tag argument to a single tag 'tag' or comma "
      "seperated list of tags: 'tag1,tag2'). The action update/sum/json are "
      "unsupported here.",
      cxxopts::value<std::string>())(

      "h,help", "Print usage.");

  return cxxopts;
}


// ## Name: getMonth()
//
// Function to parse the line arguments of `--action` into there assosiated
// enum types to be used later.
// returns `enum` of the action type.
App::Action App::parseActionArgument(cxxopts::ParseResult &args) {
  std::string input = args["action"].as<std::string>();


  if (input == "sum") {
    return Action::SUM;
  }else if (input == "create")
  {
    return Action::CREATE;
  }else if (input == "delete")
  {
    return Action::DELETE;
  }else if (input == "json")
  {
    return Action::JSON;
  }else if (input == "update")
  {
    return Action::UPDATE;
  }else {
    throw std::invalid_argument("action");

  }
  
  
}


// ## Name: getMonth()
//
// Function to get all of the Json represented by an ExpenseTracker object.
// returns `std::string` of ExpenseTracker in json
std::string App::getJSON(ExpenseTracker &etObj) {
  return etObj.str();
  // Only uncomment this once you have implemented the functions used!
  // return etObj.str();
}


// ## Name: getMonth()
//
// Function to get all of the Json represented by a Category object.
// returns `std::string` of Category in json
std::string App::getJSON(ExpenseTracker &etObj, const std::string &c) {

  // Only uncomment this once you have implemented the functions used!
  auto cObj = etObj.getCategory(c);
  return cObj.str();
}


// ## Name: getMonth()
//
// Function to get all of the Json represented by a Item object.
// returns `std::string` of Item in json
std::string App::getJSON(ExpenseTracker &etObj, 
                         const std::string &c,
                         const std::string &id) {

  // Only uncomment this once you have implemented the functions used!
  auto iObj = etObj.getCategory(c).getItem(id);
  return iObj.str();
}




