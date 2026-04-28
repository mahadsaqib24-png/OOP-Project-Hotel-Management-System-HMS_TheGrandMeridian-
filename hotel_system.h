#ifndef HOTEL_SYSTEM_H
#define HOTEL_SYSTEM_H

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdlib>    // system()
#include "entities.h"
#include "rooms.h"
#include "services.h"
#include "colours.h"

using namespace std;

const string DATA_DIR = "data/";

// ============================================================
//  FORWARD DECLARATIONS
// ============================================================

class HotelSystem;

// ============================================================
//  GLOBAL UTILITY DECLARATIONS  (used by both main files)
// ============================================================

// Input helpers
int    readInt   (const string& prompt, int lo, int hi);
string readStr   (const string& prompt);
double readDouble(const string& prompt);
bool   readYesNo (const string& prompt);
void   clearBuf  ();
void   pressEnter();
// Parse trailing number from IDs like "RES-0042" -> 42
int extractNum(const string& id);

// ============================================================
//  HotelSystem CLASS DECLARATION
// ============================================================
class HotelSystem {
private:
    Room**       rooms;
    Guest*       guests;
    Admin*       admins;
    Reservation* reservations;
    Bill*        bills;
    Service**    services;
    Review*      reviews;

    int roomCnt,  roomMax;
    int guestCnt, guestMax;
    int adminCnt, adminMax;
    int resCnt,   resMax;
    int billCnt,  billMax;
    int svcCnt,   svcMax;
    int revCnt,   revMax;

    int resCounter;
    int billCounter;
    int svcCounter;
    int revCounter;

    string genResID();
    string genBillID();
    string genSvcID();
    string genRevID();

    int findRoom (int rn)             const;
    int findGuest(const string& id)   const;
    int findAdmin(const string& id)   const;
    int findRes  (const string& id)   const;
    int findBill (const string& id)   const;
    int findSvc  (const string& id)   const;

    void growRooms();
    void growGuests();
    void growAdmins();
    void growRes();
    void growBills();
    void growSvcs();
    void growRevs();

    void ensureDataDir() const;
    void initDefaults();

    void saveRooms()        const;
    void saveGuests()       const;
    void saveAdmins()       const;
    void saveReservations() const;
    void saveBills()        const;
    void saveServices()     const;
    void saveReviews()      const;

    void loadRooms();
    void loadGuests();
    void loadAdmins();
    void loadReservations();
    void loadBills();
    void loadServices();
    void loadReviews();

public:
    HotelSystem();
    ~HotelSystem();

    int getRoomCnt()  const;
    int getGuestCnt() const;
    int getAdminCnt() const;
    int getResCnt()   const;
    int getSvcCnt()   const;
    int getBillCnt()  const;
    int getRevCnt()   const;

    void saveAll();
    void loadAll();

    Guest* loginGuest  (const string& id, const string& pwd);
    Admin* loginAdmin  (const string& id, const string& pwd);
    bool   registerGuest(const string& name,
                         const string& id, const string& pwd);
    bool   guestExists (const string& id) const;
    bool   adminExists (const string& id) const;

    //  GUEST OPERATIONS
    void browseRooms   (bool availOnly = true)         const;
    void browseByType  (const string& type)            const;
    void viewRoom      (int rn)                        const;

    bool makeReservation   (const string& gid, int rn, const string& ci, const string& co, int nights);
    bool cancelReservation (const string& gid, const string& rid);
    void viewGuestRes      (const string& gid) const;

    bool requestRoomService(const string& gid, const string& dt, const string& desc);
    bool requestLaundry    (const string& gid, const string& dt, int items, bool express);
    bool requestSpa        (const string& gid, const string& dt, const string& pkg, int dur);
    bool requestTransport  (const string& gid, const string& dt, const string& dest, const string& veh, double dist);

    void viewGuestServices (const string& gid) const;
    void viewGuestBills    (const string& gid) const;
    bool guestCheckOut     (const string& gid, const string& rid);
    bool submitReview      (const string& gid, int rn, int rating, const string& cmt, const string& dt);
    void viewRoomReviews   (int rn) const;
    void viewGuestProfile  (const string& gid) const;
    bool changeGuestPwd    (const string& gid, const string& oldPwd, const string& newPwd);

    //  ADMIN OPERATIONS
    bool addRoom         (Room* r);
    bool removeRoom      (int rn);
    bool updateRoomPrice (int rn, double p);
    bool setRoomAvail    (int rn, bool avail);
    void viewAllRooms    () const;
    void viewRoomsByAvail(bool avail) const;

    void viewAllRes      () const;
    bool checkInGuest    (const string& rid);
    bool adminCheckOut   (const string& rid);
    bool adminCancelRes  (const string& rid);

    void viewAllGuests   ()  const;
    void searchGuest     (const string& id) const;
    bool setVIPStatus    (const string& gid, bool vip);
    bool removeGuest     (const string& gid);

    void viewAllServices    () const;
    void viewPendingServices() const;
    bool updateSvcStatus    (const string& sid, const string& newStatus);

    void viewAllBills    () const;
    void viewUnpaidBills () const;
    bool markBillPaid    (const string& bid);
    bool applyBillDiscount(const string& bid, double rate);

    void viewAllReviews  () const;
    void viewReviewsByRoom(int rn) const;

    bool addAdmin        (const string& name, const string& id, const string& pwd, const string& level = "Staff");
    void viewAllAdmins   () const;
    bool changeAdminPwd  (const string& aid, const string& oldPwd, const string& newPwd);

    void reportOccupancy() const;
    void reportRevenue()   const;
    void reportGuests()    const;
    void reportServices()  const;
    void reportFull()      const;
};

// ============================================================
//  DEFINITIONS Global Utility Functions
// ============================================================

inline void clearBuf() {
    cin.clear();
    cin.ignore(1000000, '\n');
}

inline void pressEnter() {
    cout << "\n" << DIM << "  Press Enter to continue..." << RESET;
    cin.ignore(1000000, '\n');
}

inline int readInt(const string& prompt, int lo, int hi) {
    int v;
    while (true) {
        cout << BOLD_CYAN << prompt << RESET;
        if (cin >> v && v >= lo && v <= hi) { clearBuf(); return v; }
        clearBuf();
        printError("Enter a number " + to_string(lo) + " - " + to_string(hi) + ".");
    }
}

inline string readStr(const string& prompt) {
    string v;
    while (true) {
        cout << BOLD_CYAN << prompt << RESET;
        getline(cin, v);
        if (!v.empty()) return v;
        printError("Cannot be empty.");
    }
}

inline double readDouble(const string& prompt) {
    double v;
    while (true) {
        cout << BOLD_CYAN << prompt << RESET;
        if (cin >> v && v >= 0.0) { clearBuf(); return v; }
        clearBuf();
        printError("Enter a valid positive number.");
    }
}

inline bool readYesNo(const string& prompt) {
    char c;
    cout << BOLD_CYAN << prompt << " (y/n): " << RESET;
    cin >> c; clearBuf();
    return (c == 'y' || c == 'Y');
}

inline int extractNum(const string& id) {
    size_t p = id.rfind('-');
    if (p == string::npos) return 0;
    try { return stoi(id.substr(p + 1)); } catch (...) { return 0; }
}

// ============================================================
//  DEFINITIONS HotelSystem Constructor / Destructor
// ============================================================

inline HotelSystem::HotelSystem()
    : rooms (new Room*      [INIT_CAP]), guests (new Guest      [INIT_CAP]), admins (new Admin      [INIT_CAP]),
      reservations(new Reservation[INIT_CAP]), bills (new Bill       [INIT_CAP]), services (new Service*   [INIT_CAP]),
      reviews (new Review     [INIT_CAP]), roomCnt (0), roomMax (INIT_CAP), guestCnt(0), guestMax(INIT_CAP),
      adminCnt(0), adminMax(INIT_CAP), resCnt  (0), resMax  (INIT_CAP), billCnt (0), billMax (INIT_CAP),
      svcCnt  (0), svcMax  (INIT_CAP), revCnt  (0), revMax  (INIT_CAP), resCounter(0), billCounter(0),
      svcCounter(0), revCounter(0) {}

inline HotelSystem::~HotelSystem() {
    for (int i = 0; i < roomCnt; i++) delete rooms[i];
    delete[] rooms;
    delete[] guests;
    delete[] admins;
    delete[] reservations;
    delete[] bills;
    for (int i = 0; i < svcCnt;  i++) delete services[i];
    delete[] services;
    delete[] reviews;
}

inline int HotelSystem::getRoomCnt()  const { return roomCnt;  }
inline int HotelSystem::getGuestCnt() const { return guestCnt; }
inline int HotelSystem::getAdminCnt() const { return adminCnt; }
inline int HotelSystem::getResCnt()   const { return resCnt;   }
inline int HotelSystem::getSvcCnt()   const { return svcCnt;   }
inline int HotelSystem::getBillCnt()  const { return billCnt;  }
inline int HotelSystem::getRevCnt()   const { return revCnt;   }

inline string HotelSystem::genResID() {
    resCounter++;
    string s = to_string(resCounter);
    return "RES-" + string(4 - s.size(), '0') + s;
}
inline string HotelSystem::genBillID() {
    billCounter++;
    string s = to_string(billCounter);
    return "BILL-" + string(4 - s.size(), '0') + s;
}
inline string HotelSystem::genSvcID() {
    svcCounter++;
    string s = to_string(svcCounter);
    return "SVC-" + string(4 - s.size(), '0') + s;
}
inline string HotelSystem::genRevID() {
    revCounter++;
    string s = to_string(revCounter);
    return "REV-" + string(4 - s.size(), '0') + s;
}

inline int HotelSystem::findRoom (int rn) const {
    for (int i = 0; i < roomCnt;  i++) if (rooms[i]->getRoomNo() == rn) return i;
    return -1;
}
inline int HotelSystem::findGuest(const string& id) const {
    for (int i = 0; i < guestCnt; i++) if (guests[i].getID() == id) return i;
    return -1;
}
inline int HotelSystem::findAdmin(const string& id) const {
    for (int i = 0; i < adminCnt; i++) if (admins[i].getID() == id) return i;
    return -1;
}
inline int HotelSystem::findRes(const string& id) const {
    for (int i = 0; i < resCnt;   i++) if (reservations[i].getID() == id) return i;
    return -1;
}
inline int HotelSystem::findBill(const string& id) const {
    for (int i = 0; i < billCnt;  i++) if (bills[i].getBillID() == id) return i;
    return -1;
}
inline int HotelSystem::findSvc(const string& id) const {
    for (int i = 0; i < svcCnt;   i++) if (services[i]->getID() == id) return i;
    return -1;
}

inline void HotelSystem::growRooms() {
    roomMax *= 2;
    Room** t = new Room*[roomMax];
    for (int i = 0; i < roomCnt; i++) t[i] = rooms[i];
    delete[] rooms; rooms = t;
}
inline void HotelSystem::growGuests() {
    guestMax *= 2;
    Guest* t = new Guest[guestMax];
    for (int i = 0; i < guestCnt; i++) t[i] = guests[i];
    delete[] guests; guests = t;
}
inline void HotelSystem::growAdmins() {
    adminMax *= 2;
    Admin* t = new Admin[adminMax];
    for (int i = 0; i < adminCnt; i++) t[i] = admins[i];
    delete[] admins; admins = t;
}
inline void HotelSystem::growRes() {
    resMax *= 2;
    Reservation* t = new Reservation[resMax];
    for (int i = 0; i < resCnt; i++) t[i] = reservations[i];
    delete[] reservations; reservations = t;
}
inline void HotelSystem::growBills() {
    billMax *= 2;
    Bill* t = new Bill[billMax];
    for (int i = 0; i < billCnt; i++) t[i] = bills[i];
    delete[] bills; bills = t;
}
inline void HotelSystem::growSvcs() {
    svcMax *= 2;
    Service** t = new Service*[svcMax];
    for (int i = 0; i < svcCnt; i++) t[i] = services[i];
    delete[] services; services = t;
}
inline void HotelSystem::growRevs() {
    revMax *= 2;
    Review* t = new Review[revMax];
    for (int i = 0; i < revCnt; i++) t[i] = reviews[i];
    delete[] reviews; reviews = t;
}

inline void HotelSystem::ensureDataDir() const {
#ifdef _WIN32
    system("if not exist data mkdir data >nul 2>&1");
#else
    system("mkdir -p data 2>/dev/null");
#endif
}

inline void HotelSystem::initDefaults() {
    addRoom(new StandardRoom(101, 1));
    addRoom(new StandardRoom(102, 1));
    addRoom(new DeluxeRoom  (201, 2, true));
    addRoom(new DeluxeRoom  (202, 2, false));
    addRoom(new Suite       (301, 3, true, true));
    addRoom(new Penthouse   (401, 4, true, true));
    addAdmin("System Admin", "A001", "admin123", "Super");
    printInfo("Default data seeded.");
    printInfo("Admin  ->  ID: A001  |  Password: admin123");
}

inline Guest* HotelSystem::loginGuest(const string& id, const string& pwd) {
    int i = findGuest(id);
    if (i >= 0 && guests[i].verifyPassword(pwd)) return &guests[i];
    return nullptr;
}
inline Admin* HotelSystem::loginAdmin(const string& id, const string& pwd) {
    int i = findAdmin(id);
    if (i >= 0 && admins[i].verifyPassword(pwd)) return &admins[i];
    return nullptr;
}
inline bool HotelSystem::registerGuest(const string& n, const string& id, const string& pwd) {
    if (guestExists(id)) return false;
    if (guestCnt == guestMax) growGuests();
    guests[guestCnt++] = Guest(n, id, pwd);
    return true;
}
inline bool HotelSystem::guestExists(const string& id) const { return findGuest(id) >= 0; }
inline bool HotelSystem::adminExists(const string& id) const { return findAdmin(id) >= 0; }

// ============================================================
//  DEFINITIONS File I/O 
// ============================================================

inline void HotelSystem::saveAll() {
    ensureDataDir();
    savingAnimation(10);
    saveRooms(); saveGuests(); saveAdmins();
    saveReservations(); saveBills(); saveServices(); saveReviews();
}

inline void HotelSystem::loadAll() {
    loadingAnimation(10);
    loadRooms(); loadGuests(); loadAdmins();
    loadReservations(); loadBills(); loadServices(); loadReviews();
    if (roomCnt == 0 && adminCnt == 0) initDefaults();
}

inline void HotelSystem::saveRooms() const {
    ofstream f(DATA_DIR + "rooms.txt");
    if (!f.is_open()) { printError("Cannot open rooms.txt"); return; }
    f << roomCnt << "\n";
    for (int i = 0; i < roomCnt; i++) rooms[i]->saveToFile(f);
}
inline void HotelSystem::saveGuests() const {
    ofstream f(DATA_DIR + "guests.txt");
    if (!f.is_open()) { printError("Cannot open guests.txt"); return; }
    f << guestCnt << "\n";
    for (int i = 0; i < guestCnt; i++) guests[i].saveToFile(f);
}
inline void HotelSystem::saveAdmins() const {
    ofstream f(DATA_DIR + "admins.txt");
    if (!f.is_open()) { printError("Cannot open admins.txt"); return; }
    f << adminCnt << "\n";
    for (int i = 0; i < adminCnt; i++) admins[i].saveToFile(f);
}
inline void HotelSystem::saveReservations() const {
    ofstream f(DATA_DIR + "reservations.txt");
    if (!f.is_open()) { printError("Cannot open reservations.txt"); return; }
    f << resCnt << "\n";
    for (int i = 0; i < resCnt; i++) reservations[i].saveToFile(f);
}
inline void HotelSystem::saveBills() const {
    ofstream f(DATA_DIR + "bills.txt");
    if (!f.is_open()) { printError("Cannot open bills.txt"); return; }
    f << billCnt << "\n";
    for (int i = 0; i < billCnt; i++) bills[i].saveToFile(f);
}
inline void HotelSystem::saveServices() const {
    ofstream f(DATA_DIR + "services.txt");
    if (!f.is_open()) { printError("Cannot open services.txt"); return; }
    f << svcCnt << "\n";
    for (int i = 0; i < svcCnt; i++) services[i]->saveToFile(f);
}
inline void HotelSystem::saveReviews() const {
    ofstream f(DATA_DIR + "reviews.txt");
    if (!f.is_open()) { printError("Cannot open reviews.txt"); return; }
    f << revCnt << "\n";
    for (int i = 0; i < revCnt; i++) reviews[i].saveToFile(f);
}

inline void HotelSystem::loadRooms() {
    ifstream f(DATA_DIR + "rooms.txt");
    if (!f.is_open()) return;
    string line;
    if (!getline(f, line)) return;
    int cnt = 0; try { cnt = stoi(line); } catch (...) { return; }
    for (int i = 0; i < cnt; i++) {
        string type;
        if (!getline(f, type)) break;
        Room* r = nullptr;
        if      (type == "Standard")  r = new StandardRoom();
        else if (type == "Deluxe")    r = new DeluxeRoom();
        else if (type == "Suite")     r = new Suite();
        else if (type == "Penthouse") r = new Penthouse();
        else break;
        r->loadFields(f);
        if (roomCnt == roomMax) growRooms();
        rooms[roomCnt++] = r;
    }
}
inline void HotelSystem::loadGuests() {
    ifstream f(DATA_DIR + "guests.txt");
    if (!f.is_open()) return;
    string line;
    if (!getline(f, line)) return;
    int cnt = 0; try { cnt = stoi(line); } catch (...) { return; }
    for (int i = 0; i < cnt; i++) {
        Guest g;
        if (!g.loadFromFile(f)) break;
        if (guestCnt == guestMax) growGuests();
        guests[guestCnt++] = g;
    }
}
inline void HotelSystem::loadAdmins() {
    ifstream f(DATA_DIR + "admins.txt");
    if (!f.is_open()) return;
    string line;
    if (!getline(f, line)) return;
    int cnt = 0; try { cnt = stoi(line); } catch (...) { return; }
    for (int i = 0; i < cnt; i++) {
        Admin a;
        if (!a.loadFromFile(f)) break;
        if (adminCnt == adminMax) growAdmins();
        admins[adminCnt++] = a;
    }
}
inline void HotelSystem::loadReservations() {
    ifstream f(DATA_DIR + "reservations.txt");
    if (!f.is_open()) return;
    string line;
    if (!getline(f, line)) return;
    int cnt = 0; try { cnt = stoi(line); } catch (...) { return; }
    for (int i = 0; i < cnt; i++) {
        Reservation r;
        if (!r.loadFromFile(f)) break;
        if (resCnt == resMax) growRes();
        reservations[resCnt++] = r;
        int n = extractNum(r.getID()); if (n > resCounter) resCounter = n;
    }
}
inline void HotelSystem::loadBills() {
    ifstream f(DATA_DIR + "bills.txt");
    if (!f.is_open()) return;
    string line;
    if (!getline(f, line)) return;
    int cnt = 0; try { cnt = stoi(line); } catch (...) { return; }
    for (int i = 0; i < cnt; i++) {
        Bill b;
        if (!b.loadFromFile(f)) break;
        if (billCnt == billMax) growBills();
        bills[billCnt++] = b;
        int n = extractNum(b.getBillID()); if (n > billCounter) billCounter = n;
    }
}
inline void HotelSystem::loadServices() {
    ifstream f(DATA_DIR + "services.txt");
    if (!f.is_open()) return;
    string line;
    if (!getline(f, line)) return;
    int cnt = 0; try { cnt = stoi(line); } catch (...) { return; }
    for (int i = 0; i < cnt; i++) {
        string type;
        if (!getline(f, type)) break;
        Service* s = nullptr;
        if      (type == "RoomService") s = new RoomService();
        else if (type == "Laundry")     s = new Laundry();
        else if (type == "Spa")         s = new Spa();
        else if (type == "Transport")   s = new Transport();
        else break;
        if (!s->loadFromFile(f)) { delete s; break; }
        if (svcCnt == svcMax) growSvcs();
        services[svcCnt++] = s;
        int n = extractNum(s->getID()); if (n > svcCounter) svcCounter = n;
    }
}
inline void HotelSystem::loadReviews() {
    ifstream f(DATA_DIR + "reviews.txt");
    if (!f.is_open()) return;
    string line;
    if (!getline(f, line)) return;
    int cnt = 0; try { cnt = stoi(line); } catch (...) { return; }
    for (int i = 0; i < cnt; i++) {
        Review r;
        if (!r.loadFromFile(f)) break;
        if (revCnt == revMax) growRevs();
        reviews[revCnt++] = r;
        int n = extractNum(r.getID()); if (n > revCounter) revCounter = n;
    }
}

// ============================================================
//  DEFINITIONS Guest Operations
// ============================================================

inline void HotelSystem::browseRooms(bool availOnly) const {
    bool found = false;
    for (int i = 0; i < roomCnt; i++) {
        if (availOnly && !rooms[i]->isAvailable()) continue;
        rooms[i]->displayInfo();
        found = true;
    }
    if (!found) printWarn("No rooms found.");
}
inline void HotelSystem::browseByType(const string& type) const {
    bool found = false;
    for (int i = 0; i < roomCnt; i++) {
        if (rooms[i]->getType() != type) continue;
        if (!rooms[i]->isAvailable())    continue;
        rooms[i]->displayInfo();
        found = true;
    }
    if (!found) printWarn("No " + type + " rooms currently available.");
}
inline void HotelSystem::viewRoom(int rn) const {
    int i = findRoom(rn);
    if (i < 0) { printError("Room " + to_string(rn) + " not found."); return; }
    rooms[i]->displayInfo();
}

inline bool HotelSystem::makeReservation(const string& gid, int rn, const string& ci, const string& co, int nights) {
    int ri = findRoom(rn);
    int gi = findGuest(gid);
    if (ri < 0 || gi < 0)          return false;
    if (!rooms[ri]->isAvailable())  return false;

    string rid  = genResID();
    string bid  = genBillID();
    double cost = rooms[ri]->calculateCost(nights);
    double disc = guests[gi].getIsVIP() ? VIP_DISC : 0.0;

    if (resCnt == resMax) growRes();
    reservations[resCnt++] = Reservation(rid, gid, rn, ci, co, nights);

    if (billCnt == billMax) growBills();
    Bill b(bid, gid, rid, cost);
    b.setTaxRate(GST_RATE);
    if (disc > 0.0) b.applyDiscount(disc);
    bills[billCnt++] = b;

    rooms[ri]->setAvailable(false);
    guests[gi].addResID(rid);
    guests[gi].addBillID(bid);
    return true;
}

inline bool HotelSystem::cancelReservation(const string& gid, const string& rid) {
    int ri = findRes(rid);
    int gi = findGuest(gid);
    if (ri < 0 || gi < 0) return false;
    if (reservations[ri].getGuestID() != gid) return false;
    if (reservations[ri].getStatus() == "Checked-In" || reservations[ri].getStatus() == "Checked-Out") return false;

    reservations[ri].setStatus("Cancelled");
    int roomIdx = findRoom(reservations[ri].getRoomNo());
    if (roomIdx >= 0) rooms[roomIdx]->setAvailable(true);
    guests[gi].removeResID(rid);
    return true;
}

inline void HotelSystem::viewGuestRes(const string& gid) const {
    bool found = false;
    for (int i = 0; i < resCnt; i++) {
        if (reservations[i].getGuestID() != gid) continue;
        printDivider();
        reservations[i].displayInfo();
        found = true;
    }
    if (!found) printWarn("No reservations found.");
}

inline bool HotelSystem::requestRoomService(const string& gid, const string& dt, const string& desc) {
    int gi = findGuest(gid); if (gi < 0) return false;
    string sid = genSvcID();
    if (svcCnt == svcMax) growSvcs();
    services[svcCnt++] = new RoomService(sid, gid, dt, desc);
    guests[gi].addSvcID(sid);
    for (int i = 0; i < billCnt; i++)
        if (bills[i].getGuestID() == gid && !bills[i].isPaid())
            bills[i].addServiceCharge(50.0);
    return true;
}
inline bool HotelSystem::requestLaundry(const string& gid, const string& dt, int items, bool express) {
    int gi = findGuest(gid); if (gi < 0) return false;
    string sid  = genSvcID();
    double cost = items * (express ? 10.0 : 5.0);
    if (svcCnt == svcMax) growSvcs();
    services[svcCnt++] = new Laundry(sid, gid, dt, items, express);
    guests[gi].addSvcID(sid);
    for (int i = 0; i < billCnt; i++)
        if (bills[i].getGuestID() == gid && !bills[i].isPaid())
            bills[i].addServiceCharge(cost);
    return true;
}
inline bool HotelSystem::requestSpa(const string& gid, const string& dt, const string& pkg, int dur) {
    int gi = findGuest(gid); if (gi < 0) return false;
    string sid  = genSvcID();
    double cost = (pkg == "Basic") ? 60.0 : (pkg == "Premium") ? 120.0 : 200.0;
    if (svcCnt == svcMax) growSvcs();
    services[svcCnt++] = new Spa(sid, gid, dt, pkg, dur);
    guests[gi].addSvcID(sid);
    for (int i = 0; i < billCnt; i++)
        if (bills[i].getGuestID() == gid && !bills[i].isPaid())
            bills[i].addServiceCharge(cost);
    return true;
}
inline bool HotelSystem::requestTransport(const string& gid, const string& dt, const string& dest, const string& veh, double dist) {
    int gi = findGuest(gid); if (gi < 0) return false;
    string sid  = genSvcID();
    double rate = (veh == "Sedan") ? 1.50 : (veh == "SUV") ? 2.00 : 2.50;
    double cost = dist * rate;
    if (svcCnt == svcMax) growSvcs();
    services[svcCnt++] = new Transport(sid, gid, dt, dest, veh, dist);
    guests[gi].addSvcID(sid);
    for (int i = 0; i < billCnt; i++)
        if (bills[i].getGuestID() == gid && !bills[i].isPaid())
            bills[i].addServiceCharge(cost);
    return true;
}

inline void HotelSystem::viewGuestServices(const string& gid) const {
    bool found = false;
    for (int i = 0; i < svcCnt; i++) {
        if (services[i]->getGuestID() != gid) continue;
        printDivider();
        services[i]->displayInfo();
        found = true;
    }
    if (!found) printWarn("No service requests found.");
}
inline void HotelSystem::viewGuestBills(const string& gid) const {
    bool found = false;
    for (int i = 0; i < billCnt; i++) {
        if (bills[i].getGuestID() != gid) continue;
        bills[i].displayBill();
        found = true;
    }
    if (!found) printWarn("No bills found.");
}

inline bool HotelSystem::guestCheckOut(const string& gid, const string& rid) {
    int ri = findRes(rid); if (ri < 0) return false;
    if (reservations[ri].getGuestID() != gid)         return false;
    if (reservations[ri].getStatus() != "Checked-In") return false;
    reservations[ri].setStatus("Checked-Out");
    int roomIdx = findRoom(reservations[ri].getRoomNo());
    if (roomIdx >= 0) rooms[roomIdx]->setAvailable(true);
    return true;
}

inline bool HotelSystem::submitReview(const string& gid, int rn, int rating, const string& cmt, const string& dt) {
    int gi = findGuest(gid); if (gi < 0) return false;
    string rid = genRevID();
    if (revCnt == revMax) growRevs();
    reviews[revCnt++] = Review(rid, gid, guests[gi].getName(), rn, rating, cmt, dt);
    return true;
}
inline void HotelSystem::viewRoomReviews(int rn) const {
    bool found = false;
    for (int i = 0; i < revCnt; i++) {
        if (reviews[i].getRoomNo() != rn) continue;
        reviews[i].displayReview();
        found = true;
    }
    if (!found) printWarn("No reviews for Room " + to_string(rn) + ".");
}
inline void HotelSystem::viewGuestProfile(const string& gid) const {
    int i = findGuest(gid);
    if (i < 0) { printError("Guest not found."); return; }
    guests[i].displayInfo();
}
inline bool HotelSystem::changeGuestPwd(const string& gid, const string& old, const string& nw) {
    int i = findGuest(gid); if (i < 0) return false;
    if (!guests[i].verifyPassword(old)) return false;
    guests[i].setPassword(nw);
    return true;
}

// ============================================================
//  DEFINITIONS Admin Operations
// ============================================================

inline bool HotelSystem::addRoom(Room* r) {
    if (findRoom(r->getRoomNo()) >= 0) return false;
    if (roomCnt == roomMax) growRooms();
    rooms[roomCnt++] = r;
    return true;
}
inline bool HotelSystem::removeRoom(int rn) {
    int i = findRoom(rn); if (i < 0) return false;
    if (!rooms[i]->isAvailable())     return false;
    delete rooms[i];
    for (int j = i; j < roomCnt - 1; j++) rooms[j] = rooms[j + 1];
    roomCnt--;
    return true;
}
inline bool HotelSystem::updateRoomPrice(int rn, double p) {
    int i = findRoom(rn); if (i < 0) return false;
    rooms[i]->setPrice(p); return true;
}
inline bool HotelSystem::setRoomAvail(int rn, bool avail) {
    int i = findRoom(rn); if (i < 0) return false;
    rooms[i]->setAvailable(avail); return true;
}
inline void HotelSystem::viewAllRooms() const {
    if (roomCnt == 0) { printWarn("No rooms in system."); return; }
    for (int i = 0; i < roomCnt; i++) rooms[i]->displayInfo();
}
inline void HotelSystem::viewRoomsByAvail(bool avail) const {
    bool found = false;
    for (int i = 0; i < roomCnt; i++) {
        if (rooms[i]->isAvailable() != avail) continue;
        rooms[i]->displayInfo(); found = true;
    }
    if (!found) printWarn("None.");
}

inline void HotelSystem::viewAllRes() const {
    if (resCnt == 0) { printWarn("No reservations."); return; }
    for (int i = 0; i < resCnt; i++) { printDivider(); reservations[i].displayInfo(); }
}
inline bool HotelSystem::checkInGuest(const string& rid) {
    int i = findRes(rid); if (i < 0) return false;
    if (reservations[i].getStatus() != "Booked") return false;
    reservations[i].setStatus("Checked-In");
    return true;
}
inline bool HotelSystem::adminCheckOut(const string& rid) {
    int i = findRes(rid); if (i < 0) return false;
    if (reservations[i].getStatus() != "Checked-In") return false;
    reservations[i].setStatus("Checked-Out");
    int roomIdx = findRoom(reservations[i].getRoomNo());
    if (roomIdx >= 0) rooms[roomIdx]->setAvailable(true);
    return true;
}
inline bool HotelSystem::adminCancelRes(const string& rid) {
    int i = findRes(rid); if (i < 0) return false;
    if (reservations[i].getStatus() == "Checked-Out") return false;
    reservations[i].setStatus("Cancelled");
    int roomIdx = findRoom(reservations[i].getRoomNo());
    if (roomIdx >= 0) rooms[roomIdx]->setAvailable(true);
    return true;
}

inline void HotelSystem::viewAllGuests() const {
    if (guestCnt == 0) { printWarn("No guests registered."); return; }
    for (int i = 0; i < guestCnt; i++) { printDivider(); guests[i].displayInfo(); }
}
inline void HotelSystem::searchGuest(const string& id) const {
    int i = findGuest(id);
    if (i < 0) { printError("Guest '" + id + "' not found."); return; }
    guests[i].displayInfo();
}
inline bool HotelSystem::setVIPStatus(const string& gid, bool vip) {
    int i = findGuest(gid); if (i < 0) return false;
    guests[i].setVIP(vip);
    for (int j = 0; j < billCnt; j++)
        if (bills[j].getGuestID() == gid && !bills[j].isPaid())
            bills[j].applyDiscount(vip ? VIP_DISC : 0.0);
    return true;
}
inline bool HotelSystem::removeGuest(const string& gid) {
    int i = findGuest(gid); if (i < 0) return false;
    for (int j = 0; j < resCnt; j++)
        if (reservations[j].getGuestID() == gid &&
            reservations[j].getStatus()  == "Checked-In") return false;
    for (int j = i; j < guestCnt - 1; j++) guests[j] = guests[j + 1];
    guestCnt--;
    return true;
}

inline void HotelSystem::viewAllServices() const {
    if (svcCnt == 0) { printWarn("No services."); return; }
    for (int i = 0; i < svcCnt; i++) { printDivider(); services[i]->displayInfo(); }
}
inline void HotelSystem::viewPendingServices() const {
    bool found = false;
    for (int i = 0; i < svcCnt; i++) {
        if (services[i]->getStatus() != "Pending") continue;
        printDivider(); services[i]->displayInfo(); found = true;
    }
    if (!found) printWarn("No pending services.");
}
inline bool HotelSystem::updateSvcStatus(const string& sid, const string& newStatus) {
    int i = findSvc(sid); if (i < 0) return false;
    services[i]->setStatus(newStatus); return true;
}

inline void HotelSystem::viewAllBills() const {
    if (billCnt == 0) { printWarn("No bills."); return; }
    for (int i = 0; i < billCnt; i++) bills[i].displayBill();
}
inline void HotelSystem::viewUnpaidBills() const {
    bool found = false;
    for (int i = 0; i < billCnt; i++) {
        if (bills[i].isPaid()) continue;
        bills[i].displayBill(); found = true;
    }
    if (!found) printWarn("No unpaid bills.");
}
inline bool HotelSystem::markBillPaid(const string& bid) {
    int i = findBill(bid); if (i < 0) return false;
    if (bills[i].isPaid()) return false;
    bills[i].markPaid(); return true;
}
inline bool HotelSystem::applyBillDiscount(const string& bid, double rate) {
    int i = findBill(bid); if (i < 0) return false;
    bills[i].applyDiscount(rate); return true;
}

inline void HotelSystem::viewAllReviews() const {
    if (revCnt == 0) { printWarn("No reviews."); return; }
    for (int i = 0; i < revCnt; i++) reviews[i].displayReview();
}
inline void HotelSystem::viewReviewsByRoom(int rn) const { viewRoomReviews(rn); }

inline bool HotelSystem::addAdmin(const string& n, const string& id, const string& pwd, const string& level) {
    if (adminExists(id)) return false;
    if (adminCnt == adminMax) growAdmins();
    admins[adminCnt++] = Admin(n, id, pwd, level);
    return true;
}
inline void HotelSystem::viewAllAdmins() const {
    if (adminCnt == 0) { printWarn("No admins."); return; }
    for (int i = 0; i < adminCnt; i++) { printDivider(); admins[i].displayInfo(); }
}
inline bool HotelSystem::changeAdminPwd(const string& aid, const string& old, const string& nw) {
    int i = findAdmin(aid); if (i < 0) return false;
    if (!admins[i].verifyPassword(old)) return false;
    admins[i].setPassword(nw); return true;
}

inline void HotelSystem::reportOccupancy() const {
    int avail = 0, occ = 0;
    for (int i = 0; i < roomCnt; i++)
        rooms[i]->isAvailable() ? avail++ : occ++;
    cout << BOLD_WHITE << "  Total Rooms  : " << RESET << roomCnt << "\n"
         << BOLD_GREEN << "  Available    : " << RESET << avail   << "\n"
         << BOLD_RED   << "  Occupied     : " << RESET << occ     << "\n";
    if (roomCnt > 0)
        cout << BOLD_YELLOW << "  Occupancy    : " << RESET
             << fixed << setprecision(1)
             << (occ * 100.0 / roomCnt) << "%\n";
}
inline void HotelSystem::reportRevenue() const {
    double paid = 0.0, pending = 0.0;
    for (int i = 0; i < billCnt; i++)
        bills[i].isPaid() ? paid += bills[i].getTotal()
                          : pending += bills[i].getTotal();
    cout << fixed << setprecision(2);
    cout << BOLD_GREEN  << "  Revenue Collected : " << RESET << "$" << paid    << "\n"
         << BOLD_YELLOW << "  Pending Revenue   : " << RESET << "$" << pending << "\n"
         << BOLD_WHITE  << "  Total Billed      : " << RESET << "$" << (paid + pending) << "\n";
}
inline void HotelSystem::reportGuests() const {
    int vip = 0, reg = 0;
    for (int i = 0; i < guestCnt; i++)
        guests[i].getIsVIP() ? vip++ : reg++;
    cout << BOLD_WHITE  << "  Total Guests : " << RESET << guestCnt << "\n"
         << BOLD_YELLOW << "  VIP          : " << RESET << vip      << "\n"
         << BOLD_WHITE  << "  Regular      : " << RESET << reg      << "\n";
}
inline void HotelSystem::reportServices() const {
    int rs=0, la=0, sp=0, tr=0;
    double total = 0.0;
    for (int i = 0; i < svcCnt; i++) {
        string t = services[i]->getType();
        total += services[i]->getCost();
        if      (t == "RoomService") rs++;
        else if (t == "Laundry")     la++;
        else if (t == "Spa")         sp++;
        else if (t == "Transport")   tr++;
    }
    cout << "  Room Service : " << rs     << "\n"
         << "  Laundry      : " << la     << "\n"
         << "  Spa          : " << sp     << "\n"
         << "  Transport    : " << tr     << "\n"
         << "  Total Svcs   : " << svcCnt << "\n"
         << fixed << setprecision(2)
         << BOLD_GREEN << "  Total Revenue: " << RESET << "$" << total << "\n";
}
inline void HotelSystem::reportFull() const {
    printSectionHeader("Occupancy");   reportOccupancy();
    printSectionHeader("Revenue");     reportRevenue();
    printSectionHeader("Guests");      reportGuests();
    printSectionHeader("Services");    reportServices();
}

#endif
