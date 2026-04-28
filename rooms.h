#ifndef ROOMS_H
#define ROOMS_H

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "colours.h"

using namespace std;

// ============================================================
//  CLASS DECLARATIONS
// ============================================================

class Room;           // abstract base
class StandardRoom;   // extends Room
class DeluxeRoom;     // extends Room
class Suite;          // extends Room
class Penthouse;      // extends Room

// ============================================================
//  ABSTRACT BASE CLASS: Room
// ============================================================
class Room {
protected:
    int    roomNo;
    int    floor;
    double price;
    bool   available;
    string type;       // "Standard" | "Deluxe" | "Suite" | "Penthouse"

public:
    Room();
    Room(int rn, int fl, double p, const string& t);
    virtual ~Room();

    int    getRoomNo()   const;
    int    getFloor()    const;
    double getPrice()    const;
    bool   isAvailable() const;
    string getType()     const;

    void setAvailable(bool a);
    void setPrice    (double p);

    virtual double calculateCost (int nights) const = 0;
    virtual void   displayInfo   ()           const = 0;
    virtual string getAmenities  ()           const = 0;

    virtual void saveToFile (ofstream& f) const;  // writes type + common fields
    void         loadFields (ifstream& f);         // reads common fields, then loadExtras
    virtual void loadExtras (ifstream& f);         // subclass overrides to read extra fields
};

// ============================================================
//  StandardRoom  (extends Room)
// ============================================================
class StandardRoom : public Room {
public:
    StandardRoom();
    StandardRoom(int rn, int fl);

    double calculateCost (int nights) const override;
    void   displayInfo   ()           const override;
    string getAmenities  ()           const override;
    void   saveToFile    (ofstream& f) const override;
};

// ============================================================
//  DeluxeRoom  (extends Room)
// ============================================================
class DeluxeRoom : public Room {
private:
    bool cityView;

public:
    DeluxeRoom();
    DeluxeRoom(int rn, int fl, bool cv = true);
    
    bool   hasCityView() const;
    double calculateCost (int nights) const override;
    void   displayInfo   ()           const override;
    string getAmenities  ()           const override;
    void   saveToFile    (ofstream& f) const override;
    void   loadExtras    (ifstream& f)       override;
};

// ============================================================
//  Suite  (extends Room)
// ============================================================
class Suite : public Room {
private:
    bool jacuzzi;
    bool livingRoom;

public:
    Suite();
    Suite(int rn, int fl, bool jac = true, bool liv = true);

    bool hasJacuzzi()    const;
    bool hasLivingRoom() const;
    double calculateCost (int nights) const override;
    void   displayInfo   ()           const override;
    string getAmenities  ()           const override;
    void   saveToFile    (ofstream& f) const override;
    void   loadExtras    (ifstream& f)       override;
};

// ============================================================
//  Penthouse  (extends Room)
// ============================================================
class Penthouse : public Room {
private:
    bool pool;
    bool panoramic;

public:
    Penthouse();
    Penthouse(int rn, int fl, bool p = true, bool v = true);

    bool hasPool()      const;
    bool hasPanoramic() const;
    double calculateCost (int nights) const override;
    void   displayInfo   ()           const override;
    string getAmenities  ()           const override;
    void   saveToFile    (ofstream& f) const override;
    void   loadExtras    (ifstream& f)       override;
};

// ============================================================
//  DEFINITIONS Room (base)
// ============================================================

inline Room::Room() : roomNo(0), floor(0), price(0.0), available(true), type("") {}

inline Room::Room(int rn, int fl, double p, const string& t) : roomNo(rn), floor(fl), price(p), available(true), type(t) {}

inline Room::~Room() {}

inline int    Room::getRoomNo()   const { return roomNo;    }
inline int    Room::getFloor()    const { return floor;     }
inline double Room::getPrice()    const { return price;     }
inline bool   Room::isAvailable() const { return available; }
inline string Room::getType()     const { return type;      }
inline void   Room::setAvailable(bool a)  { available = a; }
inline void   Room::setPrice    (double p){ price = p;     }

inline void Room::saveToFile(ofstream& f) const {
    f << type   << "\n"
      << roomNo << "\n"
      << floor  << "\n"
      << fixed << setprecision(2) << price << "\n"
      << (available ? 1 : 0) << "\n";
}

inline void Room::loadFields(ifstream& f) {
    string line;
    getline(f, line); try { roomNo = stoi(line); } catch (...) {}
    getline(f, line); try { floor  = stoi(line); } catch (...) {}
    getline(f, line); try { price  = stod(line); } catch (...) {}
    getline(f, line); available = (line == "1");
    loadExtras(f);
}

inline void Room::loadExtras(ifstream& /*f*/) {}


// ============================================================
//  DEFINITIONS StandardRoom
// ============================================================

inline StandardRoom::StandardRoom() {
    type  = "Standard";
    price = 80.0;
}
inline StandardRoom::StandardRoom(int rn, int fl) : Room(rn, fl, 80.0, "Standard") {}

inline double StandardRoom::calculateCost(int nights) const { return price * nights; }
inline string StandardRoom::getAmenities() const { return "WiFi, TV, A/C, Wardrobe"; }

inline void StandardRoom::displayInfo() const {
    printDivider();
    cout << BOLD_WHITE  << "  Room No   : " << RESET << roomNo << "\n"
         << BOLD_WHITE  << "  Type      : " << RESET
         << BOLD_GREEN  << "Standard"        << RESET << "\n"
         << BOLD_WHITE  << "  Floor     : "  << RESET << floor  << "\n"
         << BOLD_WHITE  << "  Price     : "  << RESET
         << "$" << fixed << setprecision(2) << price << "/night\n"
         << BOLD_WHITE  << "  Status    : "  << RESET
         << (available ? BOLD_GREEN "Available" RESET
                       : BOLD_RED   "Occupied"  RESET) << "\n"
         << BOLD_WHITE  << "  Amenities : " << RESET << getAmenities() << "\n";
}
inline void StandardRoom::saveToFile(ofstream& f) const {
    Room::saveToFile(f);
}

// ============================================================
//  DEFINITIONS DeluxeRoom
// ============================================================

inline DeluxeRoom::DeluxeRoom() : cityView(false) { type = "Deluxe"; price = 150.0; }

inline DeluxeRoom::DeluxeRoom(int rn, int fl, bool cv) : Room(rn, fl, cv ? 170.0 : 150.0, "Deluxe"), cityView(cv) {}

inline bool   DeluxeRoom::hasCityView() const { return cityView; }
inline double DeluxeRoom::calculateCost(int nights) const { return price * nights; }
inline string DeluxeRoom::getAmenities() const { return string("WiFi, TV, A/C, Minibar, Bathtub") + (cityView ? ", City View" : ""); }

inline void DeluxeRoom::displayInfo() const {
    printDivider();
    cout << BOLD_WHITE  << "  Room No   : " << RESET << roomNo << "\n"
         << BOLD_WHITE  << "  Type      : " << RESET
         << BOLD_CYAN   << "Deluxe"
         << (cityView ? " (City View)" : "") << RESET << "\n"
         << BOLD_WHITE  << "  Floor     : " << RESET << floor  << "\n"
         << BOLD_WHITE  << "  Price     : " << RESET
         << "$" << fixed << setprecision(2) << price << "/night\n"
         << BOLD_WHITE  << "  Status    : " << RESET
         << (available ? BOLD_GREEN "Available" RESET
                       : BOLD_RED   "Occupied"  RESET) << "\n"
         << BOLD_WHITE  << "  Amenities : " << RESET << getAmenities() << "\n";
}
inline void DeluxeRoom::saveToFile(ofstream& f) const {
    Room::saveToFile(f);
    f << (cityView ? 1 : 0) << "\n";
}
inline void DeluxeRoom::loadExtras(ifstream& f) {
    string line;
    getline(f, line);
    cityView = (line == "1");
}

// ============================================================
//  DEFINITIONS Suite
// ============================================================

inline Suite::Suite() : jacuzzi(true), livingRoom(true) { type = "Suite"; price = 350.0; }

inline Suite::Suite(int rn, int fl, bool jac, bool liv) : Room(rn, fl, 350.0, "Suite"), jacuzzi(jac), livingRoom(liv) {}

inline bool   Suite::hasJacuzzi()    const { return jacuzzi;     }
inline bool   Suite::hasLivingRoom() const { return livingRoom;  }
inline double Suite::calculateCost(int nights) const { return price * nights; }
inline string Suite::getAmenities() const {
    string a = "WiFi, 4K TV, A/C, Minibar, Butler";
    if (jacuzzi)    a += ", Jacuzzi";
    if (livingRoom) a += ", Living Room";
    return a;
}
inline void Suite::displayInfo() const {
    printDivider();
    cout << BOLD_WHITE   << "  Room No   : " << RESET << roomNo << "\n"
         << BOLD_WHITE   << "  Type      : " << RESET
         << BOLD_YELLOW  << "Suite"           << RESET << "\n"
         << BOLD_WHITE   << "  Floor     : "  << RESET << floor  << "\n"
         << BOLD_WHITE   << "  Price     : "  << RESET
         << "$" << fixed << setprecision(2) << price << "/night\n"
         << BOLD_WHITE   << "  Status    : "  << RESET
         << (available ? BOLD_GREEN "Available" RESET
                       : BOLD_RED   "Occupied"  RESET) << "\n"
         << BOLD_WHITE   << "  Amenities : "  << RESET << getAmenities() << "\n";
}
inline void Suite::saveToFile(ofstream& f) const {
    Room::saveToFile(f);
    f << (jacuzzi    ? 1 : 0) << "\n"
      << (livingRoom ? 1 : 0) << "\n";
}
inline void Suite::loadExtras(ifstream& f) {
    string line;
    getline(f, line); jacuzzi    = (line == "1");
    getline(f, line); livingRoom = (line == "1");
}

// ============================================================
//  DEFINITIONS Penthouse
// ============================================================

inline Penthouse::Penthouse() : pool(true), panoramic(true) { type = "Penthouse"; price = 900.0; }

inline Penthouse::Penthouse(int rn, int fl, bool p, bool v) : Room(rn, fl, 900.0, "Penthouse"), pool(p), panoramic(v) {}

inline bool   Penthouse::hasPool()      const { return pool;      }
inline bool   Penthouse::hasPanoramic() const { return panoramic; }
inline double Penthouse::calculateCost(int nights) const { return price * nights; }
inline string Penthouse::getAmenities() const {
    string a = "WiFi, 65\" 4K TV, A/C, Full Kitchen, Personal Chef";
    if (pool)      a += ", Private Pool";
    if (panoramic) a += ", Panoramic View";
    return a;
}
inline void Penthouse::displayInfo() const {
    printDivider();
    cout << BOLD_WHITE   << "  Room No   : " << RESET << roomNo << "\n"
         << BOLD_WHITE   << "  Type      : " << RESET
         << BOLD_MAGENTA << "Penthouse"       << RESET << "\n"
         << BOLD_WHITE   << "  Floor     : "  << RESET << floor  << "\n"
         << BOLD_WHITE   << "  Price     : "  << RESET
         << "$" << fixed << setprecision(2) << price << "/night\n"
         << BOLD_WHITE   << "  Status    : "  << RESET
         << (available ? BOLD_GREEN "Available" RESET
                       : BOLD_RED   "Occupied"  RESET) << "\n"
         << BOLD_WHITE   << "  Amenities : "  << RESET << getAmenities() << "\n";
}
inline void Penthouse::saveToFile(ofstream& f) const {
    Room::saveToFile(f);
    f << (pool ? 1 : 0) << "\n"
      << (panoramic ? 1 : 0) << "\n";
}
inline void Penthouse::loadExtras(ifstream& f) {
    string line;
    getline(f, line); pool      = (line == "1");
    getline(f, line); panoramic = (line == "1");
}

#endif
