# Event-Management-Ticketing-System

A user-friendly program built in **C**, designed to help event organizers easily create and manage events (concerts, conferences, or seminars), track ticket sales, and generate customer invoices.

Created by **Nazmul Karim Abir**

---

## 📌 Overview

This is a console-based Event Management & Ticketing System that supports two types of users — **Managers** and **Regular Users** — each with their own dashboard and permissions. Managers can create and manage events, sell tickets, and view business analytics, while regular users can browse events, book tickets, and manage their own bookings.

All data (users, events, and bookings) is saved to local text files, so information persists between sessions.

---

## ✨ Features

### 🎫 For Managers
- Create, edit, and delete events
- Set VIP, Regular, and Student ticket tiers with individual pricing and seat limits
- Apply discount codes to specific events
- Sell tickets / add bookings on behalf of customers
- View, edit, and delete any booking in the system
- Search bookings by ID, customer name, or event
- Search and sort events (by date, name, category, or price)
- Generate detailed revenue reports with per-event breakdowns
- Edit their own profile (username/password)

### 🙋 For Users
- Browse all available events
- Search events by ID, name, venue, date, or category
- Sort events by date, name, category, or ticket price
- Book tickets (VIP, Regular, or Student tiers)
- Apply valid discount codes at checkout
- View, edit, and cancel their own bookings
- Generate and save ticket receipts as text files
- Edit their own profile (username/password)
- Register a new account

### 🔐 Authentication
- Separate login flows for Managers and Users
- New user registration with duplicate-username protection
- Input validation on all menu choices and numeric fields

### 💾 Data Persistence
- Users, events, and bookings are automatically saved to and loaded from local files:
  - `user_credentials.txt`
  - `event_database.txt`
  - `event_bookings.txt`
- A default manager account is created automatically on first run if no user file exists

---

## 🛠️ Built With

- **Language:** C
- **Libraries used:** `stdio.h`, `string.h`, `stdlib.h`, `ctype.h`, `time.h`
- Console color formatting via ANSI escape codes
- Data structures: `struct` for `User`, `Event`, and `Booking`
- Sorting powered by `qsort()` with custom comparator functions

---

## 🚀 Getting Started

### Prerequisites
- A C compiler (`gcc` or `clang`)

### Compile & Run

```bash
gcc Event_Management_and_Ticketing_System.c -o EventSystem
./EventSystem
```

### First-Time Login

On first launch, no accounts exist yet except a default manager account:

```
Manager ID: Abir
Password:   Abir7
```

New users can register their own account directly from the login menu.

---

## 📂 Project Structure

```
Event_Management_and_Ticketing_System.c   # Main source code
user_credentials.txt                      # Auto-generated: stores user accounts
event_database.txt                        # Auto-generated: stores event data
event_bookings.txt                        # Auto-generated: stores booking data
```

---

## 📋 Sample Manager Menu

```
 (1)  Create a New Event
 (2)  View All Events
 (3)  Edit Events Details
 (4)  Delete an Event
 (5)  Search for Events
 (6)  Sort Events
 (7)  Sell Tickets (Add Booking)
 (8)  View All Bookings
 (9)  Edit Existing Booking
 (10) Delete Booking
 (11) Search Bookings
 (12) Generate Revenue Report
 (13) Edit My Profile (Username/Password)
 (14) Logout from Dashboard
```

---

## 🧑‍💻 Author

**Nazmul Karim Abir**
Student, Electrical and Computer Engineering (ECE), North South University
📧 nazmulkarimabir2004@gmail.com

---

## 📄 License

This project is open for educational and personal use. Feel free to fork and build upon it.
