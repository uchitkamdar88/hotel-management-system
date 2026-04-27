# 🏨 Premier Hotel Management System v2.0

> A modular, file-based Hotel Management System built in C with
> authentication, booking logic, and persistent storage.

------------------------------------------------------------------------

## 📌 Overview

This project is an advanced console-based Hotel Management System
developed in C.\
It simulates real-world hotel operations such as room management,
customer handling, booking, and secure login.

The system uses binary file storage for data persistence and follows a
modular architecture for scalability and maintainability.

------------------------------------------------------------------------

## ✨ Features

### 🔐 Authentication System

-   Secure login system
-   Auto-generated admin account on first run
-   Multiple staff account registration

### 🛏️ Room Management

-   Add new rooms
-   View room status (Available / Occupied)
-   Prevent duplicate room IDs

### 👤 Customer Management

-   Register new customers
-   Unique customer ID validation

### 📅 Booking System

-   Book rooms with validation
-   Check room availability before booking
-   Prevent duplicate booking IDs

### 🚪 Checkout System

-   Process checkout
-   Automatically update room availability

### 💾 Data Persistence

All data is stored using binary files: - rooms.dat - customers.dat -
bookings.dat - users.dat

------------------------------------------------------------------------

## 🗂️ Project Structure

hotel_management/ │ ├── main.c ├── room.c ├── room.h ├── customer.c ├──
customer.h ├── booking.c ├── booking.h ├── auth.c ├── auth.h │ └── data/
├── rooms.dat ├── customers.dat ├── bookings.dat └── users.dat

------------------------------------------------------------------------

## ⚙️ Compilation & Execution

### 🔧 Compile

gcc main.c room.c customer.c booking.c auth.c -o hotel

### ▶️ Run

./hotel (Linux / Mac) hotel.exe (Windows)

------------------------------------------------------------------------

## 🔑 Default Login Credentials

Username: admin\
Password: admin123

------------------------------------------------------------------------

## ⚠️ Important Notes

-   Ensure the data/ folder exists before running
-   All .dat files are generated automatically
-   Enter valid input types where required

------------------------------------------------------------------------

## 🚀 Future Improvements

-   Date validation (prevent overlapping bookings)
-   Billing system (calculate total stay cost)
-   Password encryption
-   Search and filter functionality
-   GUI-based version

------------------------------------------------------------------------

## 🎯 Project Highlights

-   Modular code structure\
-   File handling with persistent storage\
-   Authentication system\
-   Booking & room management logic

------------------------------------------------------------------------

## 📚 Technologies Used

-   C Programming Language\
-   Standard Libraries: stdio.h, stdlib.h, string.h

------------------------------------------------------------------------

## 👨‍💻 Author

Uchit Kamdar
