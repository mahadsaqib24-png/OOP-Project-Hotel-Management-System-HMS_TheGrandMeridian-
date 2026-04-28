#ifndef ENTITIES_H
#define ENTITIES_H

#include <iostream>
#include <fstream>
#include <string>
#include "colours.h"

using namespace std;

const int INIT_CAP = 8;

// ============================================================
//  CLASS DECLARATIONS
// ============================================================

class Person;
class Guest;
class Admin;

// ============================================================
//  ABSTRACT BASE CLASS: Person
// ============================================================
class Person {
protected:
    string name;
    string id;
    string password;

public:
    Person();
    Person(const string& n, const string& i, const string& p);
    virtual ~Person();

    string getName()     const;
    string getID()       const;

    void setName    (const string& n);
    void setPassword(const string& p);

    bool verifyPassword(const string& p) const;

    virtual void   displayInfo() const = 0;
    virtual string getRole()     const = 0;
};

// ============================================================
//  Guest  (extends Person)
// ============================================================
class Guest : public Person {
private:
    bool isVIP;
    string* resIDs;
    string* svcIDs;
    string* billIDs;

    int resCnt,  resMax;
    int svcCnt,  svcMax;
    int billCnt, billMax;

    void growRes();
    void growSvc();
    void growBill();

public:
    Guest();
    Guest(const string& n, const string& i,
          const string& p, bool vip = false);
    Guest(const Guest& o);
    Guest& operator=(const Guest& o);
    ~Guest();

    bool   getIsVIP()        const;
    int    getResCnt()       const;
    int    getSvcCnt()       const;
    int    getBillCnt()      const;
    string getResID (int i)  const;
    string getSvcID (int i)  const;
    string getBillID(int i)  const;

    void setVIP(bool v);

    void addResID   (const string& rid);
    void removeResID(const string& rid);
    void addSvcID   (const string& sid);
    void addBillID  (const string& bid);

    void   displayInfo() const override;
    string getRole()     const override;

    void saveToFile  (ofstream& f) const;
    bool loadFromFile(ifstream& f);
};

// ============================================================
//  Admin  (extends Person)
// ============================================================
class Admin : public Person {
private:
    string level;

public:
    Admin();
    Admin(const string& n, const string& i, const string& p, const string& lvl = "Staff");

    string getLevel()              const;
    void   setLevel(const string& l);

    void   displayInfo() const override;
    string getRole()     const override;

    void saveToFile  (ofstream& f) const;
    bool loadFromFile(ifstream& f);
};

// ============================================================
//  DEFINITIONS Person
// ============================================================

inline Person::Person() : name(""), id(""), password("") {}
inline Person::Person(const string& n, const string& i, const string& p) : name(n), id(i), password(p) {}
inline Person::~Person() {}

inline string Person::getName()     const { return name; }
inline string Person::getID()       const { return id; }
inline void   Person::setName    (const string& n) { name = n; }
inline void   Person::setPassword(const string& p) { password = p; }
inline bool   Person::verifyPassword(const string& p) const { return password == p; }

// ============================================================
//  DEFINITIONS Guest
// ============================================================

inline Guest::Guest()
    : Person(), isVIP(false), resIDs (new string[INIT_CAP]), 
	  svcIDs (new string[INIT_CAP]), billIDs(new string[INIT_CAP]), 
	  resCnt(0),  resMax(INIT_CAP), svcCnt(0),  svcMax(INIT_CAP), 
	  billCnt(0), billMax(INIT_CAP) {}

inline Guest::Guest(const string& n, const string& i, const string& p, bool vip)
    : Person(n, i, p), isVIP(vip),
      resIDs (new string[INIT_CAP]),
      svcIDs (new string[INIT_CAP]),
      billIDs(new string[INIT_CAP]),
      resCnt(0),  resMax(INIT_CAP),
      svcCnt(0),  svcMax(INIT_CAP),
      billCnt(0), billMax(INIT_CAP) {}

inline Guest::Guest(const Guest& o)
    : Person(o.name, o.id, o.password), isVIP(o.isVIP),
      resIDs (new string[o.resMax]),
      svcIDs (new string[o.svcMax]),
      billIDs(new string[o.billMax]),
      resCnt(o.resCnt),  resMax(o.resMax),
      svcCnt(o.svcCnt),  svcMax(o.svcMax),
      billCnt(o.billCnt), billMax(o.billMax) {
    for (int i = 0; i < resCnt;  i++) resIDs[i]  = o.resIDs[i];
    for (int i = 0; i < svcCnt;  i++) svcIDs[i]  = o.svcIDs[i];
    for (int i = 0; i < billCnt; i++) billIDs[i] = o.billIDs[i];
}

inline Guest& Guest::operator=(const Guest& o) {
    if (this == &o) return *this;
    delete[] resIDs;
    delete[] svcIDs;
    delete[] billIDs;
    name = o.name; id = o.id; password = o.password;
    isVIP   = o.isVIP;
    resMax  = o.resMax;  resCnt  = o.resCnt;
    svcMax  = o.svcMax;  svcCnt  = o.svcCnt;
    billMax = o.billMax; billCnt = o.billCnt;
    resIDs  = new string[resMax];
    svcIDs  = new string[svcMax];
    billIDs = new string[billMax];
    for (int i = 0; i < resCnt;  i++) resIDs[i]  = o.resIDs[i];
    for (int i = 0; i < svcCnt;  i++) svcIDs[i]  = o.svcIDs[i];
    for (int i = 0; i < billCnt; i++) billIDs[i] = o.billIDs[i];
    return *this;
}

inline Guest::~Guest() {
    delete[] resIDs;
    delete[] svcIDs;
    delete[] billIDs;
}

inline void Guest::growRes() {
    resMax *= 2;
    string* tmp = new string[resMax];
    for (int i = 0; i < resCnt; i++) tmp[i] = resIDs[i];
    delete[] resIDs;
    resIDs = tmp;
}
inline void Guest::growSvc() {
    svcMax *= 2;
    string* tmp = new string[svcMax];
    for (int i = 0; i < svcCnt; i++) tmp[i] = svcIDs[i];
    delete[] svcIDs;
    svcIDs = tmp;
}
inline void Guest::growBill() {
    billMax *= 2;
    string* tmp = new string[billMax];
    for (int i = 0; i < billCnt; i++) tmp[i] = billIDs[i];
    delete[] billIDs;
    billIDs = tmp;
}

inline bool   Guest::getIsVIP()        const { return isVIP;      }
inline int    Guest::getResCnt()       const { return resCnt;     }
inline int    Guest::getSvcCnt()       const { return svcCnt;     }
inline int    Guest::getBillCnt()      const { return billCnt;    }
inline string Guest::getResID (int i)  const { return resIDs[i];  }
inline string Guest::getSvcID (int i)  const { return svcIDs[i];  }
inline string Guest::getBillID(int i)  const { return billIDs[i]; }
inline void   Guest::setVIP(bool v)          { isVIP = v;         }

inline void Guest::addResID(const string& rid) {
    if (resCnt == resMax) growRes();
    resIDs[resCnt++] = rid;
}
inline void Guest::removeResID(const string& rid) {
    for (int i = 0; i < resCnt; i++) {
        if (resIDs[i] == rid) {
            for (int j = i; j < resCnt - 1; j++)
                resIDs[j] = resIDs[j + 1];
            resCnt--;
            return;
        }
    }
}
inline void Guest::addSvcID(const string& sid) {
    if (svcCnt == svcMax) growSvc();
    svcIDs[svcCnt++] = sid;
}
inline void Guest::addBillID(const string& bid) {
    if (billCnt == billMax) growBill();
    billIDs[billCnt++] = bid;
}

inline string Guest::getRole() const { return "Guest"; }

inline void Guest::displayInfo() const {
    cout << BOLD_CYAN  << "  Name   : " << RESET << name  << "\n"
         << BOLD_CYAN  << "  ID     : " << RESET << id    << "\n"
         << BOLD_CYAN  << "  Status : " << RESET
         << (isVIP ? BOLD_YELLOW "VIP Guest" RESET
                   : "Regular Guest") << "\n"
         << BOLD_CYAN  << "  Reservations : " << RESET << resCnt  << "\n"
         << BOLD_CYAN  << "  Services     : " << RESET << svcCnt  << "\n"
         << BOLD_CYAN  << "  Bills        : " << RESET << billCnt << "\n";
}

inline void Guest::saveToFile(ofstream& f) const {
    f << name     << "\n"
      << id       << "\n"
      << password << "\n"
      << (isVIP ? 1 : 0) << "\n"
      << resCnt   << "\n";
    for (int i = 0; i < resCnt;  i++) f << resIDs[i]  << "\n";
    f << svcCnt   << "\n";
    for (int i = 0; i < svcCnt;  i++) f << svcIDs[i]  << "\n";
    f << billCnt  << "\n";
    for (int i = 0; i < billCnt; i++) f << billIDs[i] << "\n";
}

inline bool Guest::loadFromFile(ifstream& f) {
    string line;
    if (!getline(f, name))     return false;
    if (!getline(f, id))       return false;
    if (!getline(f, password)) return false;
    if (!getline(f, line))     return false;
    isVIP = (line == "1");

    if (!getline(f, line)) return false;
    int rc = 0;
    try { rc = stoi(line); } catch (...) { return false; }
    for (int i = 0; i < rc; i++) {
        string rid;
        if (!getline(f, rid)) return false;
        addResID(rid);
    }
    if (!getline(f, line)) return false;
    int sc = 0;
    try { sc = stoi(line); } catch (...) { return false; }
    for (int i = 0; i < sc; i++) {
        string sid;
        if (!getline(f, sid)) return false;
        addSvcID(sid);
    }
    if (!getline(f, line)) return false;
    int bc = 0;
    try { bc = stoi(line); } catch (...) { return false; }
    for (int i = 0; i < bc; i++) {
        string bid;
        if (!getline(f, bid)) return false;
        addBillID(bid);
    }
    return true;
}

// ============================================================
//  DEFINITIONS Admin
// ============================================================

inline Admin::Admin() : Person(), level("Staff") {}
inline Admin::Admin(const string& n, const string& i, const string& p, const string& lvl) : Person(n, i, p), level(lvl) {}

inline string Admin::getLevel() const { return level; }
inline void   Admin::setLevel(const string& l) { level = l;    }
inline string Admin::getRole() const { return "Admin"; }

inline void Admin::displayInfo() const {
    cout << BOLD_MAGENTA << "  Name  : " << RESET << name  << "\n"
         << BOLD_MAGENTA << "  ID    : " << RESET << id    << "\n"
         << BOLD_MAGENTA << "  Level : " << RESET << level << "\n";
}

inline void Admin::saveToFile(ofstream& f) const {
    f << name     << "\n"
      << id       << "\n"
      << password << "\n"
      << level    << "\n";
}

inline bool Admin::loadFromFile(ifstream& f) {
    if (!getline(f, name))     return false;
    if (!getline(f, id))       return false;
    if (!getline(f, password)) return false;
    if (!getline(f, level))    return false;
    return true;
}

#endif
