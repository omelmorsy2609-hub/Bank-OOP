# 🏦 Bank Project

This is a banking application developed mainly for learning and practicing C++ and OOP concepts. It simulates a bank management system, including client accounts, automatic logs for login and transactions and a currency exchange system. 

This application allows you to:
1. List, add, delete, update and find your clients profiles.
2. Deposit and withdraw from clients accounts.
3. Make transfers between clients accounts. The system automatically records the transfer amount, sender, receiver, the user who made the transaction and the exact date and time of the transfer into a file called `TransferLog.txt`.
4. Manage users: list, add, delete, update and find users of the system. Each time a user login to the system, his username, password and the exact date and time of the login are stored automatically in a file called `LoginRegister.txt`.
5. Exchange from a currency to another. The rates of all currencies are stored in a file called `currencies.txt`.

---

### 🧠 Some technical highlights:
* To ensure high organization, every separate screen and menu is isolated into its own dedicated `.h` header file. 
* Some used libraries are created by me like `clsString` and `clsUtil`. 
* All passwords written in a file are encrypted before being written and decrypted while loading again to the program.
* Every user has permissions represented and stored as a single number using the binary data structure to save memory and increase the speed of the execution. The number `-1` represents full access to all system features. If a user tries to access a feature without having its permission, a message appears `"Access denied"`.

---

### 🛠️ How to run the program:
Download the folder, open the folder in your favorite IDE, and click run.
