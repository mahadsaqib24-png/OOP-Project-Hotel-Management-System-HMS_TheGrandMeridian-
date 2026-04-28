# The Grand Meridian — Hotel Management System

A full-featured hotel management console application built in **C++17** as an Object-Oriented Programming lab project. The system simulates real hotel operations — room booking, guest services, billing, reviews, and admin control — across two separate portals with persistent file-based storage and a coloured terminal UI.

---

## Features

### Guest Portal
- Register and log in as a guest
- Browse available rooms, filter by type, view room details
- Make, view, and cancel reservations
- Request Room Service, Laundry, Spa, and Transport
- View itemised bills with GST and VIP discounts applied
- Check out from a reservation
- Submit and read room reviews
- Change password

### Admin Portal
- Secure login with 3-attempt lockout
- Full room management — add, remove, reprice, toggle availability
- Reservation management — check in, check out, cancel
- Guest management — view all, search, grant/revoke VIP, remove
- Service management — view pending, update status
- Billing management — mark paid, apply custom discounts
- Review management — view all or by room
- Admin account management with Super/Manager/Staff levels
- Reports — occupancy, revenue, guests, services, full report

---

## OOP Concepts Demonstrated

| Pillar | Where |
|---|---|
| **Abstraction** | `Person`, `Room`, `Service` — abstract classes with pure virtual functions |
| **Inheritance** | `Guest`/`Admin` from `Person`; 4 room types from `Room`; 4 service types from `Service` |
| **Polymorphism** | `displayInfo()`, `calculateCost()` called on base pointers with vtable dispatch |
| **Encapsulation** | All data `private`/`protected`; accessed only through getters, setters, and methods |

---

## File Structure

```
├── colours.h          ANSI colour macros, animations, UI helpers
├── entities.h         Person, Guest, Admin classes
├── rooms.h            Room + StandardRoom, DeluxeRoom, Suite, Penthouse
├── services.h         Service subclasses + Reservation, Bill, Review
├── hotel_system.h     HotelSystem master controller, all business logic, file I/O
├── guest_main.cpp     Guest portal menus and main()
├── admin_main.cpp     Admin portal menus and main()
└── data/              Auto-created on first run — 7 .txt data files
    ├── rooms.txt
    ├── guests.txt
    ├── admins.txt
    ├── reservations.txt
    ├── bills.txt
    ├── services.txt
    └── reviews.txt
```

---

## Getting Started

### Requirements
- GCC with C++17 support (TDM-GCC on Windows, g++ on Linux/Mac)
- A terminal that supports ANSI escape codes (Windows Terminal recommended on Windows)

### Compile

```bash
g++ -std=c++17 guest_main.cpp -o guest_hms
g++ -std=c++17 admin_main.cpp -o admin_hms
```

### Run

```bash
./guest_hms        # Linux / Mac
./admin_hms

guest_hms.exe      # Windows
admin_hms.exe
```

On the **first run**, the system automatically seeds 6 rooms and a default admin account.

### Default Admin Credentials

```
ID       : A001
Password : admin123
```

---

## Important: Two Separate Executables

`guest_main.cpp` and `admin_main.cpp` each contain their own `main()` and must be compiled and run as **separate programs**. They share the same `data/` folder, so any reservation or change made in the guest portal is immediately visible in the admin portal.

If using **Dev-C++**, create two separate projects — one per `.cpp` file. Do not add `.h` files to the project list.

---

## Data Persistence

All data is stored in plain text files inside the `data/` directory using `ifstream`/`ofstream` with one field per line — the approach taught in our OOP lab (Lab 10). The `data/` folder is created automatically if it does not exist.

Each entity class implements:
- `saveToFile(ofstream&)` — serialises the object to disk
- `loadFromFile(ifstream&)` — deserialises from disk, with type tags for polymorphic reload of `Room*` and `Service*` arrays

---

## Billing Formula

```
Subtotal  =  Room Charges + Service Charges
Discount  =  Subtotal × Discount Rate   (10% for VIP guests)
GST       =  (Subtotal - Discount) × 15%
Total Due =  Subtotal - Discount + GST
```

---

## Room Types & Pricing

| Type | Price/Night | Extra Features |
|---|---|---|
| Standard | $80 | WiFi, TV, A/C, Wardrobe |
| Deluxe | $150 – $170 | Minibar, Bathtub, optional City View |
| Suite | $350 | Butler, Jacuzzi, Living Room |
| Penthouse | $900 | Full Kitchen, Personal Chef, Private Pool, Panoramic View |

---

## Authors

**Mahad Saqib** — 25K-0509  
**Arsalan Ahmed** — 25K-0754  

OOP Lab Project — FAST-NUCES Karachi
