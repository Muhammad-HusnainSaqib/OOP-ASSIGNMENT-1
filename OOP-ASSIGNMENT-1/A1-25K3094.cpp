#include <iostream>
#include <string>
#include <iomanip> // I have used it to control decimal places.
using namespace std;

// Reasoning for Constructors
//Constructors are used to ensure every object starts with valid data. The Default Constructor is required to initialize arrays of objects (like the inventory), 
//while the Parameterized Constructor allows us to create a complete car listing in a single line. The Copy Constructor ensures that when a car is added to a buyer's favorites,
//all data is safely duplicated rather than just linking memory.

// Reasoning for static string platformName
//This stores the universal branding ("PakWheels Pro 2026") that appears on every listing. By making it static, 
//the string is stored only once in memory rather than being duplicated inside every single car object, which significantly optimizes memory usage as the marketplace grows.

// Reasoning for static int totalPosts
//This variable acts as a global counter for the entire marketplace. It is made static because the total number of live ads is a property of the platform itself,
//not an individual car; this allows all instances to share a single value that updates whenever a post is added or removed.\

//Aggregation 1: CarPost and Dealer
//A CarPost contains a pointer to a Dealer (Dealer* seller). This is aggregation because a dealer exists as a permanent entity
//on PakWheels even if a specific car listing they posted is sold and deleted from the system.
//
//Aggregation 2: Client and CarPost
//The Client class maintains an array of CarPost objects as favorites. 
//This is aggregation because the car listing remains available on the main marketplace independently of whether a specific buyer has it saved in their wishlist or not.
//
//Composition 1: Automobile and PowerUnit
//The Automobile class contains a PowerUnit object (engine specs) as a direct member. This is composition because, in this system,
// an engine's technical data cannot exist without being attached to a specific car; deleting the car removes its mechanical data.
//
//Composition 2: AccountBase and LocationInfo
//Every account on the platform is composed of a LocationInfo object. This mirrors the real-world requirement that a user
//profile must have a geographic region (like Karachi or Lahore) to function;
//the location data is an inseparable part of the user's identity.


// ============================================================
  // 1. LocationInfo (Composition Member)
// ============================================================ 
class LocationInfo {
private:
    string street, city, province, postalCode, country; 
    bool verified; 
public:
    LocationInfo() : street("N/A"), city("Khi"), province("Sindh"), postalCode("0"), country("PK"), verified(false) {}
    LocationInfo(string s, string c, string p, string pc, string co)
        : street(s), city(c), province(p), postalCode(pc), country(co), verified(false) {}
    
    void verifyLocation() { verified = true; }
    void printAddress() const { cout << street << ", " << city << ", " << country << endl; } 
    bool isNearby(string targetCity) const { return city == targetCity; }
    void updateStreet(string s) { street = s; }
    string getCity() const { return city; }
};

/* ============================================================
   2. PowerUnit (Composition Member)
   ============================================================ */
class PowerUnit {
private:
    string fuelType, transmission; 
    int engineCC, horsepower, cylinders, torque; 
public:
    PowerUnit() : fuelType("Petrol"), transmission("Auto"), engineCC(1300), horsepower(100), cylinders(4), torque(110) {}
    PowerUnit(string f, int cc, int hp, int c, int t, string tr) 
        : fuelType(f), engineCC(cc), horsepower(hp), cylinders(c), torque(t), transmission(tr) {}

    void showTechnicalSpecs() const { cout << "   Engine: " << engineCC << "cc " << cylinders << "-Cylinder " << fuelType << endl; }
    double calculateEfficiency() const { return (engineCC < 1500) ? 18.5 : 10.2; }
    void nitroBoost() { horsepower += 50; }
    bool isHighEmission() const { return engineCC > 3000; }
    void tuneEngine() { torque += 10; }
};

/* ============================================================
   3. Inquiry 
   ============================================================ */
class Inquiry {
private:
    const int inquiryID; 
    string sender, receiver, msg, date, priority, status; 
public:
    Inquiry() : inquiryID(0), priority("Normal"), status("Unread") {}
    Inquiry(int i, string s, string r, string m, string d) 
        : inquiryID(i), sender(s), receiver(r), msg(m), date(d), priority("Normal"), status("Unread") {}

    void display() const { cout << "[" << date << "] " << sender << " -> " << receiver << ": " << msg << endl; }
    void setUrgent() { priority = "URGENT"; }
    void clearMessage() { msg = "[Deleted]"; }
    bool checkKeyword(string word) const { return msg.find(word) != string::npos; }
    void markAsRead() { status = "Read"; }
};

/* ============================================================
   4. Automobile
   ============================================================ */
class Automobile {
private:
    string vin; 
    string make, model, color, bodyType; 
    int year; double mileage; 
    PowerUnit engine; 
public:
    Automobile() : vin("N/A"), year(0), mileage(0) {}
    Automobile(string v, string mk, string md, string clr, int y, double mil, PowerUnit e) 
        : vin(v), make(mk), model(md), color(clr), year(y), mileage(mil), engine(e) {}

    void displayFullSpecs() const { cout << "   VIN: " << vin << " | " << year << " " << make << " " << model << " | " << mileage << "km" << endl; }
    void updateOdometer(double km) { mileage += km; }
    double calcTax() const { return (year > 2020) ? 15000.0 : 5000.0; }
    bool isNew() const { return mileage < 5000; } 
    void repaint(string newColor) { color = newColor; }
    string getMake() const { return make; }
    int getYear() const { return year; }
    double getMileage() const { return mileage; }
};

/* ============================================================
   5. AccountBase 
   ============================================================ */
class AccountBase {
private:
    const int accountID; 
    string name, email, phone, status, lastLogin, userRole; 
    LocationInfo location; 
public:
    AccountBase(int i=0, string n="", string e="") : accountID(i), name(n), email(e), status("Active"), userRole("User") {}
    
    void showBasicInfo() const { cout << "ID: " << accountID << " | " << name << " [" << status << "]\n"; }
    void setOffline() { status = "Offline"; }
    void updatePhone(string p) { phone = p; }
    bool checkAuth() const { return status == "Active"; }
    void resetAccount() { status = "Pending"; name = "Guest"; }
    string getName() const { return name; }
};

/* ============================================================
   6. Dealer
   ============================================================ */
class Dealer {
private:
    AccountBase account;
    const string license; 
    string company, website, cityBranch, category; 
    double rating; int totalSales; 
public:
    Dealer() : license("N/A"), rating(5.0), totalSales(0) {}
    Dealer(int id, string n, string c, string lic) 
        : account(id, n, ""), company(c), license(lic), rating(5.0), category("Premium"), totalSales(0) {}

    void processInquiry(Inquiry* const q) { 
        cout << "\n[Dealer " << company << " Processing]: "; 
        q->display(); 
        q->markAsRead();
    }
    
    void updateRating(double r) { rating = (rating + r) / 2.0; }
    void showBusinessDetails() const { cout << company << " | Rating: " << rating << endl; }
    void upgradeCategory() { category = "Gold Tier"; }
    void incrementSales() { totalSales++; }
    string getName() const { return account.getName(); }
};

/* ============================================================
   7. CarPost
   ============================================================ */
class CarPost {
private:
    int postID; 
    Automobile car;
    Dealer* seller; 
    double price;
    string status, postType, expiry, category; 
public:
    static int totalPosts;
    static string platformName;

    CarPost() : postID(0), seller(NULL), price(0), status("Pending") {}
    CarPost(int id, Automobile a, Dealer* d, double p) 
        : postID(id), car(a), seller(d), price(p), status("Pending") { totalPosts++; }

    CarPost(const CarPost& other) {
        postID = other.postID; car = other.car; seller = other.seller; 
        price = other.price; status = other.status; category = other.category;
    }

    static void printGlobalStats() { cout << "\n--- " << platformName << " --- Active: " << totalPosts << endl; }
    void approve() { status = "Live"; }
    void setDiscount(double d) { price -= d; }
    void markAsSold() { status = "Sold"; }
    void display() const { 
        cout << "Post: " << postID << " | PKR " << fixed << setprecision(0) << price << " [" << status << "]" << endl;
        car.displayFullSpecs();
    }
    void updatePrice(double p) { price = p; }
    int getID() const { return postID; }
    string getMake() const { return car.getMake(); } 
    int getYear() const { return car.getYear(); }
    double getPrice() const { return price; }
    double getMileage() const { return car.getMileage(); }
};
int CarPost::totalPosts = 0;
string CarPost::platformName = "PakWheels Pro 2026";

/* ============================================================
   8. Client
   ============================================================ */
class Client {
private:
    AccountBase account;
    CarPost favorites[10]; 
    int favCount;
    double maxBudget;
    Dealer* contactedDealers[5]; 
    int dealerCount;
    string preferredBrand; 
public:
    Client(int id, string n, double b) : account(id, n, ""), favCount(0), maxBudget(b), dealerCount(0), preferredBrand("None") {}

    void bookmarkPost(CarPost* const cp) { 
        if(favCount < 10) {
            favorites[favCount++] = *cp;
            cout << "Client " << account.getName() << " bookmarked Post ID: " << cp->getID() << endl;
        }
    }

    void showWishlist() const {
        cout << "\n--- " << account.getName() << "'s Wishlist ---\n";
        for(int i=0; i<favCount; i++) favorites[i].display();
    }
    
    void updateBudget(double b) { maxBudget = b; }
    void setPreference(string p) { preferredBrand = p; }
    void clearWishlist() { favCount = 0; }
};

/* ============================================================
   10. CarNetwork (Declared early for Moderator)
   ============================================================ */
class CarNetwork {
private:
    const string networkName; 
    CarPost inventory[20]; 
    int count;
    string region, serverStatus, lastUpdate; 
public:
    CarNetwork(string n) : networkName(n), count(0), region("Pakistan"), serverStatus("Online") {}

    void addListing(const CarPost& cp) { if(count < 20) inventory[count++] = cp; }
    
    void deleteListing(int id) {
        for (int i = 0; i < count; i++) {
            if (inventory[i].getID() == id) {
                for (int j = i; j < count - 1; j++) {
                    inventory[j] = inventory[j + 1];
                }
                count--;
                CarPost::totalPosts--;
                cout << "Listing ID " << id << " successfully removed from network.\n";
                return;
            }
        }
        cout << "Listing ID " << id << " not found.\n";
    }

    void securePriceUpdate(CarPost* const p, double newPrice) {
        if(p != NULL) {
            p->updatePrice(newPrice);
            cout << "Price secured for Post " << p->getID() << endl;
        }
    }

    // Filter Functions
    void filterBrand(string brand) const { 
        cout << "\n[Filter: Brand = " << brand << "]\n";
        for(int i=0; i<count; i++) if(inventory[i].getMake() == brand) inventory[i].display();
    }

    void filterPrice(double min, double max) const {
        cout << "\n[Filter: Price Range PKR " << min << " - " << max << "]\n";
        for(int i=0; i<count; i++) 
            if(inventory[i].getPrice() >= min && inventory[i].getPrice() <= max) inventory[i].display();
    }

    void filterYear(int minYear) const {
        cout << "\n[Filter: Year >= " << minYear << "]\n";
        for(int i=0; i<count; i++) if(inventory[i].getYear() >= minYear) inventory[i].display();
    }

    void filterMileage(double maxMil) const {
        cout << "\n[Filter: Mileage <= " << maxMil << "km]\n";
        for(int i=0; i<count; i++) if(inventory[i].getMileage() <= maxMil) inventory[i].display();
    }

    CarPost& getPost(int idx) { return inventory[idx]; }
    int getCount() const { return count; }
};

/* ============================================================
   9. Moderator
   ============================================================ */
class Moderator {
private:
    AccountBase account;
    int itemsApproved, strikesGiven, experienceYears;
    string accessLevel, department; 
public:
    Moderator(int id, string n) : account(id, n, ""), itemsApproved(0), strikesGiven(0), experienceYears(1), accessLevel("Junior"), department("Sales") {}

    void inspectPost(CarPost* const p) { 
        cout << "Mod " << account.getName() << " inspecting: ";
        p->display();
    }

    void auditDealer(Dealer* const d) {
        cout << "Auditing Dealer: " << d->getName() << endl;
        d->showBusinessDetails();
    }

    void approveItem(CarPost& cp) { cp.approve(); itemsApproved++; }
    

    void adminRemoveListing(int id, CarNetwork& net) {
        cout << "Admin Action: Removing Listing ID " << id << " due to policy violation.\n";
        net.deleteListing(id);
    }

    void promote() { accessLevel = "Senior"; }
    void giveStrike() { strikesGiven++; }
};

int main() {
    cout << "=========================================================\n";
    cout << "          PAK-WHEELS MARKETPLACE CLONE OOP              \n";
    cout << "=========================================================\n";

    Dealer d1(501, "Ali Ahmed", "Supreme Motors", "LIC-99");
    Dealer d2(502, "Sara Khan", "AutoHub", "LIC-88");
    Moderator admin(1, "Sami_Admin");
    CarNetwork network("Karachi Digital Hub");

    
    network.addListing(CarPost(101, Automobile("VIN99", "Honda", "Civic", "White", 2022, 12000, PowerUnit()), &d1, 7800000));
    network.addListing(CarPost(102, Automobile("VIN88", "Toyota", "Corolla", "Silver", 2021, 8000, PowerUnit()), &d2, 9500000));
    network.addListing(CarPost(103, Automobile("VIN77", "Suzuki", "Swift", "Red", 2020, 25000, PowerUnit()), &d1, 2500000));

    cout << "\n[Initial Inventory]\n";
    for(int i=0; i<network.getCount(); i++) network.getPost(i).display();

    
    cout << "\n--- Updating Listing 101 ---\n";
    network.securePriceUpdate(&network.getPost(0), 7400000);
    cout << "\nAfter Price Update:\n";
    network.getPost(0).display();

    
    cout << "\n--- Admin Management ---\n";
    admin.approveItem(network.getPost(0));
    admin.approveItem(network.getPost(1));
    admin.adminRemoveListing(103, network); 

    
    cout << "\n--- Searching & Filtering ---\n";
    network.filterBrand("Toyota");
    network.filterPrice(7000000, 10000000);
    network.filterYear(2022);
    network.filterMileage(10000);

    
    cout << "\n--- Buyer Actions ---\n";
    Client c1(1001, "Zain Khan", 9000000.0);
    c1.bookmarkPost(&network.getPost(0));
    c1.showWishlist();

    Inquiry msg(201, "Zain", "Ali", "What is your final price?", "04-03-2026");
    d1.processInquiry(&msg);

    // Show Final Stats
    CarPost::printGlobalStats();
    return 0;
}
