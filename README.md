# Overview


|<h5 style="color:rgb(255,0,0);">Note:</h5>|
|-|
| This is a second repository for public use, some files that were provided by the university (i.e. original spec) have been removed. The only exception are the test files and build files provided by **Thomas Reitmaier** at [Swansea University]() |


## Summary

Project created during Advanced Object Orintated coursework. Program is a expense tracker that uses an external library to read in a Json file as a database and prform actions on that data mainly generating expense reports. <-- (need to review with original spec document) 

## Features

- ... <-- (need to review with original spec document) 

## Known Issues:

- Date() when calles in the file 371expenses causes a segmentation falult - Reason Unknown.
    all other constructors work error may relate to <ctime> used to get current date and time.

- addItem() currently does not murge tags.

- Unknown if the --action delete is failing on auto grader, but local runs of the command yield expected results.

- update not implemented

## ToDo:

- Add featuers to the relevent section on read me.