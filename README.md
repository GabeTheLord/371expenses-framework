# Overview

|<h5 style="color:rgb(255,0,0);">Note:</h5>|
|-|
| This is a second repository for public use, some files that were provided by the university (i.e. original spec) have been removed. The only exception's are the test files, database and build files provided by **Thomas Reitmaier** at [Swansea University](https://www.swansea.ac.uk/) |

## Summary

Project created during Advanced Object Orientated coursework. It was designed to simulate working at a company with both an existing team and code base, and following a pre-defined specification and 'Behaviour Driven Development' with test suites.

This is an implementation of a simple C++ program to record and query expenses.

The program allow's for the creation or ingest (from a database, in the form of a `.json` file) of data in the form of:

| Data Type | Bref Description |
|-|-|
| Catagory | The contaniner for items |
| Item | Contains most of the actionable data, this includes (ammount, tags, date and description)  |


```
Expenses
|---Catagory A
|   |___Item 1
|       |---Tag i
|       |---Tag ii
|       |---Date
|       |___Description
|
|---Catagory B
|   |---Item 2
|       |---[As above...]
|   |___Item 3
|       |---[As above...]
```

The data can then have actions preformed upon them for manipulation of values, or to query the data objects individually and collectively to get general (id, name, tags, amount...) or summarised (total expenses for a given set of items) output.

### Libraries

| Name | Use |
|-|-|
| [Catch2](https://github.com/catchorg/Catch2) | Unit testing framework |
| [CXXOpt](https://github.com/jarro2783/cxxopts) | Used to parse program arguments |
| [JSON for Modern C++](https://github.com/nlohmann/json) | Used for reading the json database into the program and to write the program data back to the json file/database |

## Features

| Argument | Expected behaviour summary |
|-|-|
| ‑‑db `value` | set name of used database. |
| ‑‑action `value` | Allows for one of five actions, (`create, json, update, delete, sum`) to be preformed on the various data category's |
| ‑‑category `value` | specifies the category on witch an action will be preformed where `value` is the category name. |
| ‑‑item `value` | specifies the item to preform an action on, the category of the item must also be specified. The `value` is the item identifier. |
| ‑‑tag `value` | Apply an action to a tag object, the item and category has to be specified. The `value` is the tag identifier |
| ‑‑date `value` | Apply an action to a date, the category and item need to be specified. The `value` needs to be specified in the form `YYYY-MM-DD` or be left empty for current date |
| ‑‑amount/ ‑‑description | Allows for an amount or description to be applied to an item, during the `create` or `update` actions. Category and item must be specified. |

**NOTE: Use the `-h` flag to get a more in-depth description of the arguments.**

## Known Issues:

- `Date()` when calls in the file 371expenses causes a segmentation fault - Reason Unknown. All other constructors work error may relate to `<ctime>` lib  used to get current date and time.

- `addItem()` currently does not merge tags.

- Unknown if the `--action` delete is failing on auto grader, but local runs of the command yield expected results.

- `--action` update  feature not implemented

## ToDo:

- Change the code comment names.