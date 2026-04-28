#include "hotel_system.h"
#include <iostream>
using namespace std;

// ============================================================
//  FUNCTION DECLARATIONS
// ============================================================

static Admin* doAdminLogin      (HotelSystem& sys);
static void   aMenuRooms        (HotelSystem& sys);
static void   aMenuReservations (HotelSystem& sys);
static void   aMenuGuests       (HotelSystem& sys);
static void   aMenuServices     (HotelSystem& sys);
static void   aMenuBilling      (HotelSystem& sys);
static void   aMenuReviews      (HotelSystem& sys);
static void   aMenuAccounts     (HotelSystem& sys, Admin* me);
static void   aMenuReports      (HotelSystem& sys);
static void   adminMain         (HotelSystem& sys, Admin* a);

// ============================================================
//  FUNCTION DEFINITIONS
// ============================================================

static Admin* doAdminLogin(HotelSystem& sys) {
    printSectionHeader("Admin Login");
    for (int attempt = 1; attempt <= 3; attempt++) {
        string id = readStr("  Admin ID  : ");
        cout << BOLD_CYAN << "  Password  : " << RESET;
        string pwd; getline(cin, pwd);
        processingAnimation(8);
        Admin* a = sys.loginAdmin(id, pwd);
        if (a) {
            printSuccess("Welcome, " + a->getName()
                         + "  [" + a->getLevel() + "]");
            pressEnter();
            return a;
        }
        int left = 3 - attempt;
        printError("Invalid credentials."
                   + (left > 0 ? " " + to_string(left) + " attempt(s) remaining."
                               : " Access denied."));
    }
    pressEnter();
    return nullptr;
}

static void aMenuRooms(HotelSystem& sys) {
    while (true) {
        printSectionHeader("Room Management");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " View All Rooms\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " View Available Rooms\n"
             << "  " << BOLD_WHITE << "[3]" << RESET << " View Occupied Rooms\n"
             << "  " << BOLD_WHITE << "[4]" << RESET << " View Room Details\n"
             << "  " << BOLD_WHITE << "[5]" << RESET << " Add a Room\n"
             << "  " << BOLD_WHITE << "[6]" << RESET << " Remove a Room\n"
             << "  " << BOLD_WHITE << "[7]" << RESET << " Update Room Price\n"
             << "  " << BOLD_WHITE << "[8]" << RESET << " Toggle Room Availability\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 8);
        if (c == 0) return;
        loadingAnimation(5);

        switch (c) {
            case 1:
                printSectionHeader("All Rooms");
                sys.viewAllRooms();
                pressEnter();
                break;

            case 2:
                printSectionHeader("Available Rooms");
                sys.viewRoomsByAvail(true);
                pressEnter();
                break;

            case 3:
                printSectionHeader("Occupied Rooms");
                sys.viewRoomsByAvail(false);
                pressEnter();
                break;

            case 4: {
                int rn = readInt("  Room Number: ", 1, 9999);
                printSectionHeader("Room #" + to_string(rn));
                sys.viewRoom(rn);
                pressEnter();
                break;
            }

            case 5: {
                printSectionHeader("Add a Room");
                cout << "  " << BOLD_GREEN   << "[1]" << RESET << " Standard  - $80/night\n"
                     << "  " << BOLD_CYAN    << "[2]" << RESET << " Deluxe    - $150-$170/night\n"
                     << "  " << BOLD_YELLOW  << "[3]" << RESET << " Suite     - $350/night\n"
                     << "  " << BOLD_MAGENTA << "[4]" << RESET << " Penthouse - $900/night\n";
                int t  = readInt("  Type  : ", 1, 4);
                int rn = readInt("  Room #: ", 1, 9999);
                int fl = readInt("  Floor : ", 1, 99);
                Room* r = nullptr;
                if (t == 1) {
                    r = new StandardRoom(rn, fl);
                } else if (t == 2) {
                    bool cv = readYesNo("  City view upgrade?");
                    r = new DeluxeRoom(rn, fl, cv);
                } else if (t == 3) {
                    bool j = readYesNo("  Include Jacuzzi?");
                    bool l = readYesNo("  Include Living Room?");
                    r = new Suite(rn, fl, j, l);
                } else {
                    bool p = readYesNo("  Include Private Pool?");
                    bool v = readYesNo("  Include Panoramic View?");
                    r = new Penthouse(rn, fl, p, v);
                }
                processingAnimation(8);
                if (sys.addRoom(r)) {
                    printSuccess("Room " + to_string(rn) + " added to the system.");
                    sys.saveAll();
                } else {
                    printError("Room number already exists.");
                    delete r;
                }
                pressEnter();
                break;
            }

            case 6: {
                sys.viewAllRooms();
                int rn = readInt("\n  Room # to remove: ", 1, 9999);
                if (readYesNo("  Confirm permanent removal?")) {
                    processingAnimation(8);
                    if (sys.removeRoom(rn)) {
                        printSuccess("Room removed.");
                        sys.saveAll();
                    } else {
                        printError("Cannot remove - room not found or currently occupied.");
                    }
                } else { printInfo("Removal cancelled."); }
                pressEnter();
                break;
            }

            case 7: {
                int    rn = readInt("  Room # : ", 1, 9999);
                double p  = readDouble("  New price per night ($): ");
                updatingAnimation(8);
                if (sys.updateRoomPrice(rn, p)) {
                    printSuccess("Price updated.");
                    sys.saveAll();
                } else { printError("Room not found."); }
                pressEnter();
                break;
            }

            case 8: {
                int rn = readInt("  Room # : ", 1, 9999);
                cout << "  " << BOLD_GREEN << "[1]" << RESET << " Set Available\n"
                     << "  " << BOLD_RED   << "[2]" << RESET << " Set Occupied\n";
                bool avail = (readInt("  Select: ", 1, 2) == 1);
                if (sys.setRoomAvail(rn, avail)) {
                    printSuccess(string("Room set to ") + (avail ? "Available" : "Occupied") + ".");
                    sys.saveAll();
                } else { printError("Room not found."); }
                pressEnter();
                break;
            }
        }
    }
}

static void aMenuReservations(HotelSystem& sys) {
    while (true) {
        printSectionHeader("Reservation Management");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " View All Reservations\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " Check In a Guest\n"
             << "  " << BOLD_WHITE << "[3]" << RESET << " Check Out a Guest\n"
             << "  " << BOLD_WHITE << "[4]" << RESET << " Cancel a Reservation\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 4);
        if (c == 0) return;
        loadingAnimation(5);

        switch (c) {
            case 1:
                sys.viewAllRes();
                pressEnter();
                break;

            case 2: {
                sys.viewAllRes();
                string rid = readStr("\n  Reservation ID to check in: ");
                processingAnimation(8);
                if (sys.checkInGuest(rid)) {
                    printSuccess("Guest checked in.");
                    sys.saveAll();
                } else { printError("Failed - reservation must be in Booked status."); }
                pressEnter();
                break;
            }

            case 3: {
                sys.viewAllRes();
                string rid = readStr("\n  Reservation ID to check out: ");
                if (readYesNo("  Confirm check-out?")) {
                    processingAnimation(8);
                    if (sys.adminCheckOut(rid)) {
                        printSuccess("Guest checked out.");
                        sys.saveAll();
                    } else { printError("Failed - reservation must be Checked-In."); }
                } else { printInfo("Operation cancelled."); }
                pressEnter();
                break;
            }

            case 4: {
                sys.viewAllRes();
                string rid = readStr("\n  Reservation ID to cancel: ");
                if (readYesNo("  Confirm cancellation?")) {
                    processingAnimation(8);
                    if (sys.adminCancelRes(rid)) {
                        printSuccess("Reservation cancelled. Room now available.");
                        sys.saveAll();
                    } else { printError("Cannot cancel - already Checked-Out."); }
                } else { printInfo("Cancellation aborted."); }
                pressEnter();
                break;
            }
        }
    }
}

static void aMenuGuests(HotelSystem& sys) {
    while (true) {
        printSectionHeader("Guest Management");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " View All Guests\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " Search Guest by ID\n"
             << "  " << BOLD_WHITE << "[3]" << RESET << " Grant / Revoke VIP Status\n"
             << "  " << BOLD_WHITE << "[4]" << RESET << " Remove a Guest\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 4);
        if (c == 0) return;
        loadingAnimation(5);

        switch (c) {
            case 1:
                sys.viewAllGuests();
                pressEnter();
                break;

            case 2: {
                string id = readStr("  Guest ID: ");
                sys.searchGuest(id);
                pressEnter();
                break;
            }

            case 3: {
                string id = readStr("  Guest ID: ");
                cout << "  " << BOLD_YELLOW << "[1]" << RESET << " Grant VIP\n"
                     << "  " << BOLD_RED    << "[2]" << RESET << " Revoke VIP\n";
                bool vip = (readInt("  Select: ", 1, 2) == 1);
                updatingAnimation(8);
                if (sys.setVIPStatus(id, vip)) {
                    printSuccess(string("VIP status ") + (vip ? "granted" : "revoked") + ".");
                    sys.saveAll();
                } else { printError("Guest not found."); }
                pressEnter();
                break;
            }

            case 4: {
                string id = readStr("  Guest ID: ");
                if (readYesNo("  Permanently remove this guest?")) {
                    processingAnimation(8);
                    if (sys.removeGuest(id)) {
                        printSuccess("Guest removed from system.");
                        sys.saveAll();
                    } else { printError("Not found or has an active check-in."); }
                } else { printInfo("Removal cancelled."); }
                pressEnter();
                break;
            }
        }
    }
}

static void aMenuServices(HotelSystem& sys) {
    while (true) {
        printSectionHeader("Service Management");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " View All Service Requests\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " View Pending Requests\n"
             << "  " << BOLD_WHITE << "[3]" << RESET << " Update Service Status\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 3);
        if (c == 0) return;
        loadingAnimation(5);

        switch (c) {
            case 1:
                sys.viewAllServices();
                pressEnter();
                break;

            case 2:
                sys.viewPendingServices();
                pressEnter();
                break;

            case 3: {
                sys.viewAllServices();
                string sid = readStr("\n  Service ID: ");
                cout << "  " << BOLD_YELLOW  << "[1]" << RESET << " Pending\n"
                     << "  " << BOLD_CYAN    << "[2]" << RESET << " In Progress\n"
                     << "  " << BOLD_GREEN   << "[3]" << RESET << " Completed\n"
                     << "  " << BOLD_RED     << "[4]" << RESET << " Cancelled\n";
                int s = readInt("  New Status: ", 1, 4);
                const string stats[] = {"Pending","In Progress","Completed","Cancelled"};
                updatingAnimation(8);
                if (sys.updateSvcStatus(sid, stats[s-1])) {
                    printSuccess("Status updated to '" + stats[s-1] + "'.");
                    sys.saveAll();
                } else { printError("Service not found."); }
                pressEnter();
                break;
            }
        }
    }
}

static void aMenuBilling(HotelSystem& sys) {
    while (true) {
        printSectionHeader("Billing Management");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " View All Bills\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " View Unpaid Bills\n"
             << "  " << BOLD_WHITE << "[3]" << RESET << " Mark Bill as Paid\n"
             << "  " << BOLD_WHITE << "[4]" << RESET << " Apply Discount to Bill\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 4);
        if (c == 0) return;
        loadingAnimation(5);

        switch (c) {
            case 1:
                sys.viewAllBills();
                pressEnter();
                break;

            case 2:
                sys.viewUnpaidBills();
                pressEnter();
                break;

            case 3: {
                sys.viewUnpaidBills();
                string bid = readStr("\n  Bill ID: ");
                if (readYesNo("  Confirm payment received?")) {
                    processingAnimation(8);
                    if (sys.markBillPaid(bid)) {
                        printSuccess("Bill marked as PAID.");
                        sys.saveAll();
                    } else { printError("Not found or already paid."); }
                } else { printInfo("Operation cancelled."); }
                pressEnter();
                break;
            }

            case 4: {
                sys.viewAllBills();
                string bid = readStr("\n  Bill ID: ");
                cout << "  " << BOLD_WHITE << "[1]" << RESET << "  5% discount\n"
                     << "  " << BOLD_WHITE << "[2]" << RESET << " 10% discount (VIP)\n"
                     << "  " << BOLD_WHITE << "[3]" << RESET << " 15% discount\n"
                     << "  " << BOLD_WHITE << "[4]" << RESET << " Custom amount\n";
                int d = readInt("  Select: ", 1, 4);
                double rate;
                if (d == 1) rate = 0.05;
                else if (d == 2) rate = 0.10;
                else if (d == 3) rate = 0.15;
                else {
                    rate = readDouble("  Discount rate (0.0 - 1.0): ");
                    if (rate > 1.0) rate = 1.0;
                }
                updatingAnimation(8);
                if (sys.applyBillDiscount(bid, rate)) {
                    cout << fixed << setprecision(0);
                    printSuccess("Discount of " + to_string((int)(rate*100)) + "% applied.");
                    sys.saveAll();
                } else { printError("Bill not found."); }
                pressEnter();
                break;
            }
        }
    }
}

static void aMenuReviews(HotelSystem& sys) {
    while (true) {
        printSectionHeader("Review Management");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " View All Reviews\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " View Reviews by Room\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 2);
        if (c == 0) return;
        loadingAnimation(5);

        if (c == 1) {
            sys.viewAllReviews();
        } else {
            int rn = readInt("  Room #: ", 1, 9999);
            printSectionHeader("Reviews - Room " + to_string(rn));
            sys.viewReviewsByRoom(rn);
        }
        pressEnter();
    }
}

static void aMenuAccounts(HotelSystem& sys, Admin* me) {
    while (true) {
        printSectionHeader("Admin Account Management");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " View All Admins\n"
             << "  " << BOLD_WHITE << "[2]" << RESET
             << " Add New Admin  " << DIM << "(Super level only)" << RESET << "\n"
             << "  " << BOLD_WHITE << "[3]" << RESET << " Change My Password\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 3);
        if (c == 0) return;
        loadingAnimation(5);

        switch (c) {
            case 1:
                sys.viewAllAdmins();
                pressEnter();
                break;

            case 2: {
                if (me->getLevel() != "Super") {
                    printError("Access denied - Super level required.");
                    pressEnter();
                    break;
                }
                printSectionHeader("Add New Admin");
                string name = readStr("  Full Name : ");
                string id   = readStr("  Admin ID  : ");
                if (sys.adminExists(id)) {
                    printError("That Admin ID is already taken.");
                    pressEnter();
                    break;
                }
                cout << BOLD_CYAN << "  Password  : " << RESET;
                string pwd; getline(cin, pwd);
                cout << "  " << BOLD_WHITE  << "[1]" << RESET << " Staff\n"
                     << "  " << BOLD_YELLOW << "[2]" << RESET << " Manager\n"
                     << "  " << BOLD_RED    << "[3]" << RESET << " Super\n";
                int lv = readInt("  Level: ", 1, 3);
                const string levels[] = {"Staff","Manager","Super"};
                processingAnimation(8);
                if (sys.addAdmin(name, id, pwd, levels[lv-1])) {
                    printSuccess("Admin account created.");
                    sys.saveAll();
                } else { printError("Failed to create admin."); }
                pressEnter();
                break;
            }

            case 3: {
                printSectionHeader("Change My Password");
                cout << BOLD_CYAN << "  Current Password : " << RESET;
                string op; getline(cin, op);
                cout << BOLD_CYAN << "  New Password     : " << RESET;
                string np; getline(cin, np);
                cout << BOLD_CYAN << "  Confirm New      : " << RESET;
                string cp; getline(cin, cp);
                if (np != cp) {
                    printError("Passwords do not match.");
                } else if (sys.changeAdminPwd(me->getID(), op, np)) {
                    printSuccess("Password updated.");
                    sys.saveAll();
                } else {
                    printError("Incorrect current password.");
                }
                pressEnter();
                break;
            }
        }
    }
}

static void aMenuReports(HotelSystem& sys) {
    while (true) {
        printSectionHeader("Reports & Analytics");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " Occupancy Report\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " Revenue Report\n"
             << "  " << BOLD_WHITE << "[3]" << RESET << " Guest Report\n"
             << "  " << BOLD_WHITE << "[4]" << RESET << " Service Report\n"
             << "  " << BOLD_WHITE << "[5]" << RESET << " Full System Report\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 5);
        if (c == 0) return;
        loadingAnimation(5);

        processingAnimation(8);
        printSectionHeader("Report");

        switch (c) {
            case 1: sys.reportOccupancy(); break;
            case 2: sys.reportRevenue();   break;
            case 3: sys.reportGuests();    break;
            case 4: sys.reportServices();  break;
            case 5: sys.reportFull();      break;
        }
        pressEnter();
    }
}

static void adminMain(HotelSystem& sys, Admin* a) {
    while (true) {
        printBanner("ADMIN PORTAL", "The Grand Meridian");

        cout << "  " << BOLD_MAGENTA << a->getName()
             << RESET << "  |  " << a->getLevel()
             << "  |  ID: " << a->getID() << "\n\n";

        cout << DIM
             << "  Rooms:"  << sys.getRoomCnt()
             << "  Guests:" << sys.getGuestCnt()
             << "  Res:"    << sys.getResCnt()
             << "  Svcs:"   << sys.getSvcCnt()
             << "  Bills:"  << sys.getBillCnt()
             << "  Reviews:"<< sys.getRevCnt()
             << RESET << "\n";
        printDivider();

        cout << "  " << BOLD_WHITE << "[1]" << RESET << " Room Management\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " Reservation Management\n"
             << "  " << BOLD_WHITE << "[3]" << RESET << " Guest Management\n"
             << "  " << BOLD_WHITE << "[4]" << RESET << " Service Management\n"
             << "  " << BOLD_WHITE << "[5]" << RESET << " Billing Management\n"
             << "  " << BOLD_WHITE << "[6]" << RESET << " Review Management\n"
             << "  " << BOLD_WHITE << "[7]" << RESET << " Admin Accounts\n"
             << "  " << BOLD_WHITE << "[8]" << RESET << " Reports & Analytics\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Logout\n";
        printDivider();

        int c = readInt("  Select: ", 0, 8);

        switch (c) {
            case 1: loadingAnimation(5); aMenuRooms       (sys);     break;
            case 2: loadingAnimation(5); aMenuReservations(sys);     break;
            case 3: loadingAnimation(5); aMenuGuests      (sys);     break;
            case 4: loadingAnimation(5); aMenuServices    (sys);     break;
            case 5: loadingAnimation(5); aMenuBilling     (sys);     break;
            case 6: loadingAnimation(5); aMenuReviews     (sys);     break;
            case 7: loadingAnimation(5); aMenuAccounts    (sys, a);  break;
            case 8: loadingAnimation(5); aMenuReports     (sys);     break;
            case 0:
                cout << "\n  " << BOLD_YELLOW
                     << "Logging out, " << a->getName() << "."
                     << RESET << "\n\n";
                return;
        }
    }
}

// ============================================================
//  ADMIN ACCESS MAIN
// ============================================================

int main() {
    HotelSystem sys;
    sys.loadAll();

    while (true) {
        printBanner("HOTEL MANAGEMENT SYSTEM", "The Grand Meridian  |  Admin Portal");

        cout << "  " << BOLD_WHITE << "[1]" << RESET << " Admin Login\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Exit\n";
        printDivider();

        int c = readInt("  Select: ", 0, 1);

        switch (c) {
            case 1: {
                loadingAnimation(5);
                Admin* a = doAdminLogin(sys);
                if (a) adminMain(sys, a);
                break;
            }
            case 0:
                sys.saveAll();
                cout << "\n" << BOLD_GREEN
                     << "  Data saved. Goodbye!" << RESET << "\n\n";
                return 0;
        }
    }
}
