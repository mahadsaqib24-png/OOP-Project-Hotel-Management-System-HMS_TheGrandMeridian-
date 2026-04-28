#ifndef SERVICES_H
#define SERVICES_H

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "colours.h"

using namespace std;

const double GST_RATE = 0.15;   // 15 % GST
const double VIP_DISC = 0.10;   // 10 % VIP discount

// ============================================================
//  CLASS DECLARATIONS
// ============================================================

class Service;        // abstract base
class RoomService;    // extends Service
class Laundry;        // extends Service
class Spa;            // extends Service
class Transport;      // extends Service

class Reservation;
class Bill;
class Review;

// ============================================================
//  ABSTRACT BASE CLASS: Service
// ============================================================
class Service {
protected:
    string svcID;
    string guestID;
    string status;    // "Pending" | "In Progress" | "Completed" | "Cancelled"
    string date;
    string svcType;   // type tag used for file I/O polymorphic reload
    double cost;

public:
    Service();
    Service(const string& id, const string& gid,
            const string& dt, const string& t);
    virtual ~Service();

    string getID()      const;
    string getGuestID() const;
    string getStatus()  const;
    string getDate()    const;
    string getType()    const;
    double getCost()    const;

    void setStatus(const string& s);

    virtual double calculateCost() const = 0;
    virtual void displayInfo()   const = 0;

    virtual void saveToFile (ofstream& f) const;
    bool loadFromFile(ifstream& f);
    virtual void loadExtras  (ifstream& f);
};

// ============================================================
//  RoomService  (extends Service)
// ============================================================
class RoomService : public Service {
private:
    string description;

public:
    RoomService();
    RoomService(const string& id, const string& gid,
                const string& dt, const string& desc);

    string getDescription() const;

    double calculateCost() const override;
    void   displayInfo()   const override;
    void   saveToFile (ofstream& f) const override;
    void   loadExtras (ifstream& f)       override;
};

// ============================================================
//  Laundry  (extends Service)
// ============================================================
class Laundry : public Service {
private:
    int  itemCount;
    bool express;

public:
    Laundry();
    Laundry(const string& id, const string& gid,
            const string& dt, int items, bool exp);

    int  getItemCount() const;
    bool isExpress()    const;

    double calculateCost() const override;
    void   displayInfo()   const override;
    void   saveToFile (ofstream& f) const override;
    void   loadExtras (ifstream& f)       override;
};


// ============================================================
//  Spa  (extends Service)
// ============================================================
class Spa : public Service {
private:
    string package;    // "Basic" | "Premium" | "Deluxe"
    int    duration;   // minutes

public:
    Spa();
    Spa(const string& id, const string& gid,
        const string& dt, const string& pkg, int dur);

    string getPackage()  const;
    int    getDuration() const;

    double calculateCost() const override;
    void   displayInfo()   const override;
    void   saveToFile (ofstream& f) const override;
    void   loadExtras (ifstream& f)       override;
};


// ============================================================
//  Transport  (extends Service)
// ============================================================
class Transport : public Service {
private:
    string destination;
    string vehicle;      // "Sedan" | "SUV" | "Van"
    double distanceKM;   // declared in this order to match ctor init list

public:
    Transport();
    Transport(const string& id, const string& gid,
              const string& dt, const string& dest,
              const string& veh, double dist);

    string getDestination() const;
    string getVehicle()     const;
    double getDistance()    const;

    double calculateCost() const override;
    void   displayInfo()   const override;
    void   saveToFile (ofstream& f) const override;
    void   loadExtras (ifstream& f)       override;
};


// ============================================================
//  Reservation
// ============================================================
class Reservation {
private:
    string resID;
    string guestID;
    string checkIn;
    string checkOut;
    string status;    // "Booked" | "Checked-In" | "Checked-Out" | "Cancelled"
    int    roomNo;
    int    nights;

public:
    Reservation();
    Reservation(const string& rid, const string& gid,
                int rn, const string& ci,
                const string& co, int n);

    string getID()       const;
    string getGuestID()  const;
    string getCheckIn()  const;
    string getCheckOut() const;
    string getStatus()   const;
    int    getRoomNo()   const;
    int    getNights()   const;

    void setStatus  (const string& s);
    void setCheckIn (const string& d);
    void setCheckOut(const string& d);

    void displayInfo()            const;
    void saveToFile (ofstream& f) const;
    bool loadFromFile(ifstream& f);
};


// ============================================================
//  Bill
// ============================================================
class Bill {
private:
    string billID;
    string guestID;
    string resID;
    double roomCharges;
    double serviceCharges;
    double taxRate;
    double discountRate;
    bool   paid;

public:
    Bill();
    Bill(const string& bid, const string& gid,
         const string& rid, double rc);

    string getBillID()         const;
    string getGuestID()        const;
    string getResID()          const;
    double getRoomCharges()    const;
    double getServiceCharges() const;
    bool   isPaid()            const;

    void addServiceCharge(double a);
    void applyDiscount   (double r);
    void setTaxRate      (double r);
    void markPaid        ();

    double getSubtotal() const;
    double getDiscount() const;
    double getTax()      const;
    double getTotal()    const;

    void displayBill()            const;
    void saveToFile (ofstream& f) const;
    bool loadFromFile(ifstream& f);
};

// ============================================================
//  Review
// ============================================================
class Review {
private:
    string revID;
    string guestID;
    string guestName;
    string date;
    string comment;
    int roomNo;
    int rating;    

public:
    Review();
    Review(const string& rid, const string& gid,
           const string& gname, int rn, int rat,
           const string& cmt, const string& dt);

    string getID()        const;
    string getGuestID()   const;
    string getGuestName() const;
    string getDate()      const;
    string getComment()   const;
    int    getRoomNo()    const;
    int    getRating()    const;

    void displayReview()          const;
    void saveToFile(ofstream& f)  const;
    bool loadFromFile(ifstream& f);
};

// ============================================================
//  DEFINITIONS Services
// ============================================================

inline Service::Service() : svcID(""), guestID(""), status("Pending"), date(""), svcType(""), cost(0.0) {}
inline Service::Service(const string& id, const string& gid, const string& dt, const string& t) 
: svcID(id), guestID(gid), status("Pending"), date(dt), svcType(t), cost(0.0) {}
inline Service::~Service() {}
inline string Service::getID()      const { return svcID;   }
inline string Service::getGuestID() const { return guestID; }
inline string Service::getStatus()  const { return status;  }
inline string Service::getDate()    const { return date;    }
inline string Service::getType()    const { return svcType; }
inline double Service::getCost()    const { return cost;    }
inline void   Service::setStatus(const string& s) { status = s; }

inline void Service::saveToFile(ofstream& f) const {
    f << svcType  << "\n"
      << svcID    << "\n"
      << guestID  << "\n"
      << status   << "\n"
      << date     << "\n"
      << fixed << setprecision(2) << cost << "\n";
}

inline bool Service::loadFromFile(ifstream& f) {
    if (!getline(f, svcID))   return false;
    if (!getline(f, guestID)) return false;
    if (!getline(f, status))  return false;
    if (!getline(f, date))    return false;
    string line;
    if (!getline(f, line)) return false;
    try { cost = stod(line); } catch (...) { cost = 0.0; }
    loadExtras(f);
    return true;
}

inline void Service::loadExtras(ifstream& /*f*/) {}

// ============================================================
//  DEFINITIONS RoomService
// ============================================================

inline RoomService::RoomService() {
    svcType     = "RoomService";
    cost        = 50.0;
}
inline RoomService::RoomService(const string& id, const string& gid, const string& dt, const string& desc)
    : Service(id, gid, dt, "RoomService"), description(desc) { cost = calculateCost(); }

inline string RoomService::getDescription() const { return description; }
inline double RoomService::calculateCost()  const { return 50.0;        }

inline void RoomService::displayInfo() const {
    cout << BOLD_CYAN  << "  ID       : " << RESET << svcID       << "\n"
         << BOLD_CYAN  << "  Type     : " << RESET << "Room Service\n"
         << BOLD_CYAN  << "  Order    : " << RESET << description  << "\n"
         << BOLD_CYAN  << "  Cost     : " << RESET
         << "$" << fixed << setprecision(2) << cost << "\n"
         << BOLD_CYAN  << "  Date     : " << RESET << date         << "\n"
         << BOLD_CYAN  << "  Status   : " << RESET << status       << "\n";
}
inline void RoomService::saveToFile(ofstream& f) const {
    Service::saveToFile(f);
    f << description << "\n";
}
inline void RoomService::loadExtras(ifstream& f) {
    getline(f, description);
}

// ============================================================
//  DEFINITIONS Laundry
// ============================================================

inline Laundry::Laundry() : itemCount(0), express(false) { svcType = "Laundry"; }

inline Laundry::Laundry(const string& id, const string& gid, const string& dt, int items, bool exp)
    : Service(id, gid, dt, "Laundry"), itemCount(items), express(exp) { cost = calculateCost(); }

inline int  Laundry::getItemCount() const { return itemCount; }
inline bool Laundry::isExpress()    const { return express;   }
inline double Laundry::calculateCost() const { return itemCount * (express ? 10.0 : 5.0); }

inline void Laundry::displayInfo() const {
    cout << BOLD_CYAN  << "  ID       : " << RESET << svcID  << "\n"
         << BOLD_CYAN  << "  Type     : " << RESET
         << "Laundry " << (express ? "(Express)" : "(Standard)") << "\n"
         << BOLD_CYAN  << "  Items    : " << RESET << itemCount  << "\n"
         << BOLD_CYAN  << "  Cost     : " << RESET
         << "$" << fixed << setprecision(2) << cost << "\n"
         << BOLD_CYAN  << "  Date     : " << RESET << date    << "\n"
         << BOLD_CYAN  << "  Status   : " << RESET << status  << "\n";
}
inline void Laundry::saveToFile(ofstream& f) const {
    Service::saveToFile(f);
    f << itemCount << "\n"
      << (express ? 1 : 0) << "\n";
}
inline void Laundry::loadExtras(ifstream& f) {
    string line;
    getline(f, line); try { itemCount = stoi(line); } catch (...) {}
    getline(f, line); express = (line == "1");
    cost = calculateCost();
}

// ============================================================
//  DEFINITIONS Spa
// ============================================================

inline Spa::Spa() : package("Basic"), duration(45) { svcType = "Spa"; }

inline Spa::Spa(const string& id, const string& gid, const string& dt, const string& pkg, int dur)
    : Service(id, gid, dt, "Spa"), package(pkg), duration(dur) { cost = calculateCost(); }

inline string Spa::getPackage()  const { return package;  }
inline int    Spa::getDuration() const { return duration; }
inline double Spa::calculateCost() const {
    if (package == "Basic")   return 60.0;
    if (package == "Premium") return 120.0;
    return 200.0;   // Deluxe
}

inline void Spa::displayInfo() const {
    cout << BOLD_CYAN  << "  ID       : " << RESET << svcID    << "\n"
         << BOLD_CYAN  << "  Type     : " << RESET
         << "Spa - " << package << "\n"
         << BOLD_CYAN  << "  Duration : " << RESET << duration << " min\n"
         << BOLD_CYAN  << "  Cost     : " << RESET
         << "$" << fixed << setprecision(2) << cost << "\n"
         << BOLD_CYAN  << "  Date     : " << RESET << date     << "\n"
         << BOLD_CYAN  << "  Status   : " << RESET << status   << "\n";
}
inline void Spa::saveToFile(ofstream& f) const {
    Service::saveToFile(f);
    f << package  << "\n"
      << duration << "\n";
}
inline void Spa::loadExtras(ifstream& f) {
    string line;
    getline(f, package);
    getline(f, line); try { duration = stoi(line); } catch (...) {}
    cost = calculateCost();
}

// ============================================================
//  DEFINITIONS Transport
// ============================================================

inline Transport::Transport() : vehicle("Sedan"), distanceKM(0.0) { svcType = "Transport"; }

inline Transport::Transport(const string& id, const string& gid, const string& dt, const string& dest, const string& veh, double dist)
    : Service(id, gid, dt, "Transport"), destination(dest), vehicle(veh), distanceKM(dist) { cost = calculateCost(); }

inline string Transport::getDestination() const { return destination; }
inline string Transport::getVehicle()     const { return vehicle;     }
inline double Transport::getDistance()    const { return distanceKM;  }
inline double Transport::calculateCost()  const {
    double rate = (vehicle == "Sedan") ? 1.50
                : (vehicle == "SUV")   ? 2.00
                :                        2.50;   // Van
    return distanceKM * rate;
}

inline void Transport::displayInfo() const {
    cout << BOLD_CYAN  << "  ID          : " << RESET << svcID       << "\n"
         << BOLD_CYAN  << "  Type        : " << RESET
         << "Transport - " << vehicle << "\n"
         << BOLD_CYAN  << "  Destination : " << RESET << destination << "\n"
         << BOLD_CYAN  << "  Distance    : " << RESET << distanceKM  << " km\n"
         << BOLD_CYAN  << "  Cost        : " << RESET
         << "$" << fixed << setprecision(2) << cost << "\n"
         << BOLD_CYAN  << "  Date        : " << RESET << date        << "\n"
         << BOLD_CYAN  << "  Status      : " << RESET << status      << "\n";
}
inline void Transport::saveToFile(ofstream& f) const {
    Service::saveToFile(f);
    f << destination << "\n"
      << vehicle     << "\n"
      << distanceKM  << "\n";
}
inline void Transport::loadExtras(ifstream& f) {
    string line;
    getline(f, destination);
    getline(f, vehicle);
    getline(f, line); try { distanceKM = stod(line); } catch (...) {}
    cost = calculateCost();
}

// ============================================================
//  DEFINITIONS Reservation
// ============================================================

inline Reservation::Reservation() : resID(""), guestID(""), checkIn(""), checkOut(""), status("Booked"), roomNo(0), nights(0) {}

inline Reservation::Reservation(const string& rid, const string& gid, int rn, const string& ci, const string& co, int n)
    : resID(rid), guestID(gid), checkIn(ci), checkOut(co), status("Booked"), roomNo(rn), nights(n) {}

inline string Reservation::getID()       const { return resID;    }
inline string Reservation::getGuestID()  const { return guestID;  }
inline string Reservation::getCheckIn()  const { return checkIn;  }
inline string Reservation::getCheckOut() const { return checkOut; }
inline string Reservation::getStatus()   const { return status;   }
inline int    Reservation::getRoomNo()   const { return roomNo;   }
inline int    Reservation::getNights()   const { return nights;   }

inline void Reservation::setStatus  (const string& s) { status   = s; }
inline void Reservation::setCheckIn (const string& d) { checkIn  = d; }
inline void Reservation::setCheckOut(const string& d) { checkOut = d; }

inline void Reservation::displayInfo() const {
    cout << BOLD_YELLOW  << "  Res. ID   : " << RESET << resID    << "\n"
         << BOLD_YELLOW  << "  Guest ID  : " << RESET << guestID  << "\n"
         << BOLD_YELLOW  << "  Room No   : " << RESET << roomNo   << "\n"
         << BOLD_YELLOW  << "  Check-In  : " << RESET << checkIn  << "\n"
         << BOLD_YELLOW  << "  Check-Out : " << RESET << checkOut << "\n"
         << BOLD_YELLOW  << "  Nights    : " << RESET << nights   << "\n"
         << BOLD_YELLOW  << "  Status    : " << RESET;
    if      (status == "Booked")      cout << BOLD_BLUE   << status << RESET;
    else if (status == "Checked-In")  cout << BOLD_GREEN  << status << RESET;
    else if (status == "Checked-Out") cout << DIM         << status << RESET;
    else                              cout << BOLD_RED    << status << RESET;
    cout << "\n";
}

inline void Reservation::saveToFile(ofstream& f) const {
    f << resID    << "\n"
      << guestID  << "\n"
      << roomNo   << "\n"
      << checkIn  << "\n"
      << checkOut << "\n"
      << nights   << "\n"
      << status   << "\n";
}
inline bool Reservation::loadFromFile(ifstream& f) {
    string line;
    if (!getline(f, resID))    return false;
    if (!getline(f, guestID))  return false;
    if (!getline(f, line))     return false;
    try { roomNo = stoi(line); } catch (...) { return false; }
    if (!getline(f, checkIn))  return false;
    if (!getline(f, checkOut)) return false;
    if (!getline(f, line))     return false;
    try { nights = stoi(line); } catch (...) { return false; }
    if (!getline(f, status))   return false;
    return true;
}

// ============================================================
//  DEFINITIONS Bill
// ============================================================

inline Bill::Bill() : billID(""), guestID(""), resID(""), roomCharges(0.0), serviceCharges(0.0), taxRate(GST_RATE), discountRate(0.0), paid(false) {}

inline Bill::Bill(const string& bid, const string& gid, const string& rid, double rc) 
: billID(bid), guestID(gid), resID(rid), roomCharges(rc), serviceCharges(0.0), taxRate(GST_RATE), discountRate(0.0), paid(false) {}

inline string Bill::getBillID()         const { return billID;         }
inline string Bill::getGuestID()        const { return guestID;        }
inline string Bill::getResID()          const { return resID;          }
inline double Bill::getRoomCharges()    const { return roomCharges;    }
inline double Bill::getServiceCharges() const { return serviceCharges; }
inline bool   Bill::isPaid()            const { return paid;           }

inline void Bill::addServiceCharge(double a)  { serviceCharges += a;   }
inline void Bill::applyDiscount   (double r)  { discountRate = r;      }
inline void Bill::setTaxRate      (double r)  { taxRate = r;           }
inline void Bill::markPaid        ()          { paid = true;           }

inline double Bill::getSubtotal() const { return roomCharges + serviceCharges;                 }
inline double Bill::getDiscount() const { return getSubtotal() * discountRate;                 }
inline double Bill::getTax()      const { return (getSubtotal() - getDiscount()) * taxRate;    }
inline double Bill::getTotal()    const { return getSubtotal() - getDiscount() + getTax();     }

inline void Bill::displayBill() const {
    const int W = 56;
    cout << "\n" << BOLD_YELLOW << string(W,'=') << RESET << "\n";
    string header = "  BILL #" + billID;
    cout << BOLD_WHITE << header << RESET << "\n";
    cout << BOLD_YELLOW << string(W,'-') << RESET << "\n";
    cout << fixed << setprecision(2);
    cout << BOLD_WHITE << "  Guest          : " << RESET << guestID   << "\n"
         << BOLD_WHITE << "  Reservation    : " << RESET << resID     << "\n";
    cout << BOLD_YELLOW << string(W,'-') << RESET << "\n";
    cout << "  Room Charges     : " << BOLD_WHITE << "$" << roomCharges    << RESET << "\n"
         << "  Service Charges  : " << BOLD_WHITE << "$" << serviceCharges << RESET << "\n";
    cout << BOLD_YELLOW << string(W,'-') << RESET << "\n";
    cout << "  Subtotal         : $" << getSubtotal() << "\n";
    if (discountRate > 0.0)
        cout << BOLD_GREEN << "  Discount ("
             << (int)(discountRate * 100) << "%)    : -$"
             << getDiscount() << RESET << "\n";
    cout << "  GST (" << (int)(taxRate * 100)
         << "%)           : +$" << getTax()   << "\n";
    cout << BOLD_YELLOW << string(W,'-') << RESET << "\n";
    cout << BOLD_WHITE << "  TOTAL DUE        : $" << getTotal() << RESET << "\n"
         << "  Status           : "
         << (paid ? BOLD_GREEN "PAID" RESET : BOLD_RED "UNPAID" RESET) << "\n";
    cout << BOLD_YELLOW << string(W,'=') << RESET << "\n";
}

// Format: billID, guestID, resID, roomCharges, serviceCharges, taxRate, discountRate, paid
inline void Bill::saveToFile(ofstream& f) const {
    f << billID         << "\n"
      << guestID        << "\n"
      << resID          << "\n"
      << fixed << setprecision(2)
      << roomCharges    << "\n"
      << serviceCharges << "\n"
      << taxRate        << "\n"
      << discountRate   << "\n"
      << (paid ? 1 : 0) << "\n";
}
inline bool Bill::loadFromFile(ifstream& f) {
    string line;
    if (!getline(f, billID))  return false;
    if (!getline(f, guestID)) return false;
    if (!getline(f, resID))   return false;
    if (!getline(f, line)) return false;
    try { roomCharges    = stod(line); } catch (...) {}
    if (!getline(f, line)) return false;
    try { serviceCharges = stod(line); } catch (...) {}
    if (!getline(f, line)) return false;
    try { taxRate        = stod(line); } catch (...) {}
    if (!getline(f, line)) return false;
    try { discountRate   = stod(line); } catch (...) {}
    if (!getline(f, line)) return false;
    paid = (line == "1");
    return true;
}

// ============================================================
//  DEFINITIONS Review
// ============================================================

inline Review::Review() : revID(""), guestID(""), guestName(""), date(""), comment(""), roomNo(0), rating(0) {}

inline Review::Review(const string& rid, const string& gid, const string& gname, int rn, int rat, const string& cmt, const string& dt)
: revID(rid), guestID(gid), guestName(gname), date(dt), comment(cmt), roomNo(rn), rating(rat) {}

inline string Review::getID()        const { return revID;     }
inline string Review::getGuestID()   const { return guestID;   }
inline string Review::getGuestName() const { return guestName; }
inline string Review::getDate()      const { return date;      }
inline string Review::getComment()   const { return comment;   }
inline int    Review::getRoomNo()    const { return roomNo;    }
inline int    Review::getRating()    const { return rating;    }

inline void Review::displayReview() const {
    printDivider();
    cout << BOLD_YELLOW << "  Room " << roomNo
         << " | By " << guestName
         << " | " << date << RESET << "\n"
         << "  Rating  : " << BOLD_YELLOW;
    for (int i = 0; i < rating;   i++) cout << "\xe2\x98\x85";   // UTF-8 filled star
    for (int i = rating; i < 5;   i++) cout << "\xe2\x98\x86";   // UTF-8 empty star
    cout << RESET << " (" << rating << "/5)\n"
         << "  Comment : " << comment << "\n";
}

inline void Review::saveToFile(ofstream& f) const {
    f << revID     << "\n"
      << guestID   << "\n"
      << guestName << "\n"
      << roomNo    << "\n"
      << rating    << "\n"
      << date      << "\n"
      << comment   << "\n";
}
inline bool Review::loadFromFile(ifstream& f) {
    string line;
    if (!getline(f, revID))     return false;
    if (!getline(f, guestID))   return false;
    if (!getline(f, guestName)) return false;
    if (!getline(f, line)) return false;
    try { roomNo = stoi(line); } catch (...) {}
    if (!getline(f, line)) return false;
    try { rating = stoi(line); } catch (...) {}
    if (!getline(f, date))    return false;
    if (!getline(f, comment)) return false;
    return true;
}

#endif