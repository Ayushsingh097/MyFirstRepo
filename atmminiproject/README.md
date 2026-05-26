# atmminiproject

This is a simple ATM mini project implemented in C++ using procedural programming and namespaces. It supports two types of users: `admin` and `common`.

## Features
- Admin login and management
- Common user login with balance inquiry, deposit, withdraw, and PIN change
- File-based user persistence using `data/users.txt`
- Modular design with separate source files

## Files
- `main.cpp` - program entry point
- `atm.h` / `atm.cpp` - ATM workflow and menus
- `data.h` / `data.cpp` - file handling and user persistence
- `user.h` - user data structure
- `data/users.txt` - sample user data store
- `Makefile` - build rules

## Build and run
1. Open terminal inside `atmminiproject`
2. Run `make`
3. Run `./atm`

## Default users
- Admin: account `9001`, PIN `9999`
- Common: account `1001`, PIN `1234`
- Common: account `1002`, PIN `4321`
