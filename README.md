# 🚖 Ride-Hailing System (C Implementation)

A complete ride-hailing simulation system developed in C, supporting driver-passenger management, real-time ride booking, fare calculation, and analytics.

This project demonstrates two different data structure implementations for the same problem:

- 🔹 B+ Tree based system (efficient indexing)
- 🔹 Linked List based system (sequential storage)

---

## 📌 Features

- Driver & Passenger Management (Add, Delete, Update)
- Real-time Ride Booking System
- Nearest Vehicle Allocation using Euclidean Distance (within 5 km)
- Dynamic Fare Calculation:
  - Cab → ₹10/km  
  - Bike → ₹5/km  
- Ride Completion & Status Tracking
- Persistent Storage using File I/O
- Analytics:
  - Top 3 Drivers (by earnings)
  - Most Frequent Driver–Passenger Pair
  - Available Vehicles
  - Booking History
  - Range Search (Passenger IDs)

---

## 🧠 Implementations

### 🔹 1. B+ Tree Implementation
- File: `main(2).c`
- Efficient indexing using B+ Tree (Order = 4)
- Time Complexity:  
  - Search → O(log n)  
  - Insert/Delete → O(log n)
- Suitable for large-scale data

---

### 🔹 2. Linked List Implementation
- File: `main(3).c`
- Sequential data storage using linked lists
- Simpler but less efficient for large datasets
- Time Complexity:  
  - Search → O(n)

---

## 📂 Data Storage

Data is persisted using files:

- `drivers.txt` → Driver records :contentReference[oaicite:0]{index=0}  
- `passengers.txt` → Passenger records :contentReference[oaicite:1]{index=1}  
- `bookings.txt` → Booking history :contentReference[oaicite:2]{index=2}  

---
