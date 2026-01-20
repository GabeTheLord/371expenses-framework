# Overview

|<h5 style="color:rgb(255,0,0);">Note:</h5>|
|-|
| This is a second repository for public use, some files that were provided by the university (i.e. original spec) have been removed. The only exception's are the test files, database and build files provided by **Thomas Reitmaier** at [Swansea University](https://www.swansea.ac.uk/) |

## Summary

Project created during Advanced Object Orientated coursework. It was designed to simulate working at a company with both an existing team and code base, and following a pre-defined specification and 'Behaviour Driven Development' with test suites.

This is an implementation of a simple C++ program to record an query expenses.

### Libraries

| Name | Use |
|-|-|
| [Catch2](https://github.com/catchorg/Catch2) | ... |
| [CXXOpt](https://github.com/jarro2783/cxxopts) | .. |
| [JSON for Modern C++](https://github.com/nlohmann/json) | .. |

## Features

| Argument | Expected behaviour summary |
|-|-|
| ‑‑db value | ... |
| ‑‑action value | ... |
| ‑‑category value | ... |
| ‑‑item value | ... |
| ‑‑tag value | ... |
| ‑‑date value | ... |
| ‑‑amount/ ‑‑description | ... |

## Known Issues:

- `Date()` when calls in the file 371expenses causes a segmentation fault - Reason Unknown. All other constructors work error may relate to `<ctime>` lib  used to get current date and time.

- `addItem()` currently does not merge tags.

- Unknown if the `--action` delete is failing on auto grader, but local runs of the command yield expected results.

- `--action` update  feature not implemented

## ToDo:

- Add features description to the relevant section on read me.

- Add library use description to read me.