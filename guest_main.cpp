#include "hotel_system.h"
#include <iostream>
using namespace std;

// ============================================================
//  FUNCTION DECLARATIONS
// ============================================================

static void gMenuBrowse      (HotelSystem& sys, Guest* g);
static void gMenuReservations(HotelSystem& sys, Guest* g);
static void gMenuServices    (HotelSystem& sys, Guest* g);
static void gMenuBilling     (HotelSystem& sys, Guest* g);
static void gMenuReviews     (HotelSystem& sys, Guest* g);
static void gMenuProfile     (HotelSystem& sys, Guest* g);
static void guestMain        (HotelSystem& sys, Guest* g);
static Guest* doGuestLogin   (HotelSystem& sys);
static bool   doGuestRegister(HotelSystem& sys);

// ============================================================
//  FUNCTION DEFINITIONS
// ============================================================

static Guest* doGuestLogin(HotelSystem& sys) {
    printSectionHeader("Guest Login");
    string id = readStr("  Guest ID  : ");
    cout << BOLD_CYAN << "  Password  : " << RESET;
    string pwd; getline(cin, pwd);
    processingAnimation(8);
    Guest* g = sys.loginGuest(id, pwd);
    if (!g) {
        printError("Invalid credentials. Please try again.");
        pressEnter();
    }
    return g;
}

static bool doGuestRegister(HotelSystem& sys) {
    printSectionHeader("New Guest Registration");
    string name = readStr("  Full Name : ");
    string id   = readStr("  Guest ID  : ");
    if (sys.guestExists(id)) {
        printError("That Guest ID is already taken. Choose another.");
        pressEnter();
        return false;
    }
    cout << BOLD_CYAN << "  Password  : " << RESET;
    string pwd; getline(cin, pwd);
    if (pwd.empty()) {
        printError("Password cannot be empty.");
        pressEnter();
        return false;
    }
    processingAnimation(8);
    if (sys.registerGuest(name, id, pwd)) {
        printSuccess("Account created! You can now log in.");
        sys.saveAll();
        pressEnter();
        return true;
    }
    printError("Registration failed. Please try again.");
    pressEnter();
    return false;
}

static void gMenuBrowse(HotelSystem& sys, Guest* /*g*/) {
    while (true) {
        printSectionHeader("Browse Rooms");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " All Available Rooms\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " Filter by Room Type\n"
             << "  " << BOLD_WHITE << "[3]" << RESET << " View Room Details\n"
             << "  " << BOLD_WHITE << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 3);
        if (c == 0) return;
        loadingAnimation(5);

        switch (c) {
            case 1:
                printSectionHeader("Available Rooms");
                sys.browseRooms(true);
                pressEnter();
                break;

            case 2: {
                cout << "\n  " << BOLD_GREEN   << "[1] Standard"   << RESET
                     << "  "   << BOLD_CYAN    << "[2] Deluxe"     << RESET
                     << "  "   << BOLD_YELLOW  << "[3] Suite"      << RESET
                     << "  "   << BOLD_MAGENTA << "[4] Penthouse"  << RESET << "\n";
                int t = readInt("  Type: ", 1, 4);
                const string types[] = {"Standard","Deluxe","Suite","Penthouse"};
                printSectionHeader(types[t-1] + " Rooms");
                sys.browseByType(types[t-1]);
                pressEnter();
                break;
            }

            case 3: {
                int rn = readInt("  Room Number: ", 1, 9999);
                printSectionHeader("Room #" + to_string(rn));
                sys.viewRoom(rn);
                pressEnter();
                break;
            }
        }
    }
}

static void gMenuReservations(HotelSystem& sys, Guest* g) {
    while (true) {
        printSectionHeader("My Reservations");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " View All My Reservations\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " Make a New Reservation\n"
             << "  " << BOLD_WHITE << "[3]" << RESET << " Cancel a Reservation\n"
             << "  " << BOLD_WHITE << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 3);
        if (c == 0) return;
        loadingAnimation(5);

        switch (c) {
            case 1:
                sys.viewGuestRes(g->getID());
                pressEnter();
                break;

            case 2: {
                printSectionHeader("Make a Reservation");
                cout << "\n"; sys.browseRooms(true);
                int    rn = readInt("  Room Number           : ", 1, 9999);
                string ci = readStr ("  Check-In  (YYYY-MM-DD): ");
                string co = readStr ("  Check-Out (YYYY-MM-DD): ");
                int    n  = readInt ("  Number of Nights      : ", 1, 365);
                processingAnimation(10);
                if (sys.makeReservation(g->getID(), rn, ci, co, n)) {
                    printSuccess("Reservation confirmed! Bill has been created.");
                    sys.saveAll();
                } else {
                    printError("Reservation failed - room unavailable or not found.");
                }
                pressEnter();
                break;
            }

            case 3: {
                sys.viewGuestRes(g->getID());
                string rid = readStr("\n  Reservation ID to cancel: ");
                if (readYesNo("  Confirm cancellation?")) {
                    if (sys.cancelReservation(g->getID(), rid)) {
                        printSuccess("Reservation cancelled.");
                        sys.saveAll();
                    } else {
                        printError("Cannot cancel - not found or already active/completed.");
                    }
                } else {
                    printInfo("Cancellation aborted.");
                }
                pressEnter();
                break;
            }
        }
    }
}

static void gMenuServices(HotelSystem& sys, Guest* g) {
    while (true) {
        printSectionHeader("Request a Service");
        cout << "  " << BOLD_WHITE << "[1]" << RESET
             << " Room Service    " << DIM << "(flat $50)" << RESET << "\n"
             << "  " << BOLD_WHITE << "[2]" << RESET
             << " Laundry         " << DIM << "($5 std / $10 express per item)" << RESET << "\n"
             << "  " << BOLD_WHITE << "[3]" << RESET
             << " Spa & Wellness  " << DIM << "($60 / $120 / $200)" << RESET << "\n"
             << "  " << BOLD_WHITE << "[4]" << RESET
             << " Transport       " << DIM << "($1.50 - $2.50 / km)" << RESET << "\n"
             << "  " << BOLD_WHITE << "[5]" << RESET
             << " View My Service Requests\n"
             << "  " << BOLD_WHITE << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 5);
        if (c == 0) return;
        loadingAnimation(5);

        if (c == 5) {
            sys.viewGuestServices(g->getID());
            pressEnter();
            continue;
        }

        string dt = readStr("  Date (YYYY-MM-DD): ");

        switch (c) {
            case 1: {
                string desc = readStr("  Order Description : ");
                processingAnimation(8);
                if (sys.requestRoomService(g->getID(), dt, desc)) {
                    printSuccess("Room service requested. $50 added to your bill.");
                    sys.saveAll();
                } else { printError("Request failed."); }
                pressEnter();
                break;
            }

            case 2: {
                int  items   = readInt("  Number of Items   : ", 1, 100);
                bool express = readYesNo("  Express same-day service?");
                processingAnimation(8);
                if (sys.requestLaundry(g->getID(), dt, items, express)) {
                    double cost = items * (express ? 10.0 : 5.0);
                    cout << fixed << setprecision(2);
                    printSuccess("Laundry scheduled. $" + to_string((int)cost) + " added to bill.");
                    sys.saveAll();
                } else { printError("Request failed."); }
                pressEnter();
                break;
            }

            case 3: {
                cout << "\n"
                     << "  " << BOLD_GREEN  << "[1]" << RESET << " Basic   - 45 min   $60\n"
                     << "  " << BOLD_YELLOW << "[2]" << RESET << " Premium - 90 min  $120\n"
                     << "  " << BOLD_MAGENTA<< "[3]" << RESET << " Deluxe  - 150 min $200\n";
                int t = readInt("  Package: ", 1, 3);
                const string pkgs[] = {"Basic","Premium","Deluxe"};
                const int    durs[] = {45, 90, 150};
                processingAnimation(8);
                if (sys.requestSpa(g->getID(), dt, pkgs[t-1], durs[t-1])) {
                    printSuccess("Spa appointment booked.");
                    sys.saveAll();
                } else { printError("Request failed."); }
                pressEnter();
                break;
            }

            case 4: {
                string dest = readStr("  Destination       : ");
                cout << "\n"
                     << "  " << BOLD_WHITE  << "[1]" << RESET << " Sedan  $1.50/km\n"
                     << "  " << BOLD_YELLOW << "[2]" << RESET << " SUV    $2.00/km\n"
                     << "  " << BOLD_CYAN   << "[3]" << RESET << " Van    $2.50/km\n";
                int v = readInt("  Vehicle: ", 1, 3);
                const string vehs[] = {"Sedan","SUV","Van"};
                double dist = readDouble("  Distance (km)     : ");
                processingAnimation(8);
                if (sys.requestTransport(g->getID(), dt, dest, vehs[v-1], dist)) {
                    printSuccess("Transport booked.");
                    sys.saveAll();
                } else { printError("Request failed."); }
                pressEnter();
                break;
            }
        }
    }
}

static void gMenuBilling(HotelSystem& sys, Guest* g) {
    while (true) {
        printSectionHeader("Billing & Check-Out");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " View My Bills\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " Check Out\n"
             << "  " << BOLD_WHITE << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 2);
        if (c == 0) return;
        loadingAnimation(5);

        if (c == 1) {
            sys.viewGuestBills(g->getID());
            pressEnter();
        } else {
            printSectionHeader("Check Out");
            sys.viewGuestRes(g->getID());
            string rid = readStr("\n  Reservation ID: ");
            if (readYesNo("  Confirm check-out?")) {
                processingAnimation(10);
                if (sys.guestCheckOut(g->getID(), rid)) {
                    printSuccess("Checked out successfully. Safe travels!");
                    sys.saveAll();
                } else {
                    printError("Check-out failed - reservation must be Checked-In first.");
                }
            } else {
                printInfo("Check-out cancelled.");
            }
            pressEnter();
        }
    }
}

static void gMenuReviews(HotelSystem& sys, Guest* g) {
    while (true) {
        printSectionHeader("Reviews");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " Submit a Review\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " View Reviews for a Room\n"
             << "  " << BOLD_WHITE << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 2);
        if (c == 0) return;
        loadingAnimation(5);

        if (c == 1) {
            int    rn     = readInt("  Room Number  : ", 1, 9999);
            int    rating = readInt("  Rating (1-5) : ", 1, 5);
            string cmt    = readStr ("  Comment      : ");
            string dt     = readStr ("  Date (YYYY-MM-DD): ");
            processingAnimation(8);
            if (sys.submitReview(g->getID(), rn, rating, cmt, dt)) {
                printSuccess("Review submitted! Thank you for your feedback.");
                sys.saveAll();
            } else { printError("Review submission failed."); }
            pressEnter();
        } else {
            int rn = readInt("  Room Number: ", 1, 9999);
            printSectionHeader("Reviews - Room " + to_string(rn));
            sys.viewRoomReviews(rn);
            pressEnter();
        }
    }
}

static void gMenuProfile(HotelSystem& sys, Guest* g) {
    while (true) {
        printSectionHeader("My Profile");
        cout << "  " << BOLD_WHITE << "[1]" << RESET << " View My Account Details\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " Change Password\n"
             << "  " << BOLD_WHITE << "[0]" << RESET << " Back\n";
        printDivider();
        int c = readInt("  Select: ", 0, 2);
        if (c == 0) return;
        loadingAnimation(5);

        if (c == 1) {
            printSectionHeader("Account Details");
            sys.viewGuestProfile(g->getID());
            pressEnter();
        } else {
            printSectionHeader("Change Password");
            cout << BOLD_CYAN << "  Current Password : " << RESET;
            string op; getline(cin, op);
            cout << BOLD_CYAN << "  New Password     : " << RESET;
            string np; getline(cin, np);
            cout << BOLD_CYAN << "  Confirm New      : " << RESET;
            string cp; getline(cin, cp);

            if (np != cp) {
                printError("Passwords do not match.");
            } else if (sys.changeGuestPwd(g->getID(), op, np)) {
                printSuccess("Password updated successfully.");
                sys.saveAll();
            } else {
                printError("Incorrect current password.");
            }
            pressEnter();
        }
    }
}

static void guestMain(HotelSystem& sys, Guest* g) {
    while (true) {
        printBanner("GUEST PORTAL", "The Grand Meridian");

        cout << "  Welcome, "
             << BOLD_WHITE << g->getName() << RESET;
        if (g->getIsVIP())
            cout << "  " << BG_YELLOW << BLACK << " VIP GUEST " << RESET;
        cout << "\n\n";

        cout << DIM
             << "  Reservations: " << g->getResCnt()
             << "  |  Services: "  << g->getSvcCnt()
             << "  |  Bills: "     << g->getBillCnt()
             << RESET << "\n";
        printDivider();

        cout << "  " << BOLD_WHITE << "[1]" << RESET << " Browse Rooms\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " My Reservations\n"
             << "  " << BOLD_WHITE << "[3]" << RESET << " Request a Service\n"
             << "  " << BOLD_WHITE << "[4]" << RESET << " Billing & Check-Out\n"
             << "  " << BOLD_WHITE << "[5]" << RESET << " Reviews\n"
             << "  " << BOLD_WHITE << "[6]" << RESET << " My Profile\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Logout\n";
        printDivider();

        int c = readInt("  Select: ", 0, 6);

        switch (c) {
            case 1: loadingAnimation(5); gMenuBrowse      (sys, g); break;
            case 2: loadingAnimation(5); gMenuReservations(sys, g); break;
            case 3: loadingAnimation(5); gMenuServices    (sys, g); break;
            case 4: loadingAnimation(5); gMenuBilling     (sys, g); break;
            case 5: loadingAnimation(5); gMenuReviews     (sys, g); break;
            case 6: loadingAnimation(5); gMenuProfile     (sys, g); break;
            case 0:
                cout << "\n  " << BOLD_YELLOW
                     << "Goodbye, " << g->getName() << "! Have a great stay."
                     << RESET << "\n\n";
                return;
        }
    }
}

// ============================================================
//  GUEST INTERFACE MAIN
// ============================================================

int main() {
    HotelSystem sys;
    sys.loadAll();

    while (true) {
        printBanner("HOTEL MANAGEMENT SYSTEM", "The Grand Meridian  |  Guest Portal");

        cout << "  " << BOLD_WHITE << "[1]" << RESET << " Guest Login\n"
             << "  " << BOLD_WHITE << "[2]" << RESET << " Create a Guest Account\n"
             << "  " << BOLD_RED   << "[0]" << RESET << " Exit\n";
        printDivider();

        int c = readInt("  Select: ", 0, 2);

        switch (c) {
            case 1: {
                loadingAnimation(5);
                Guest* g = doGuestLogin(sys);
                if (g) guestMain(sys, g);
                break;
            }
            case 2:
                loadingAnimation(5);
                doGuestRegister(sys);
                break;
            case 0:
                sys.saveAll();
                cout << "\n" << BOLD_GREEN
                     << "  Data saved. Goodbye!" << RESET << "\n\n";
                return 0;
        }
    }
}
