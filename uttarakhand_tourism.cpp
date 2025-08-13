#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <fstream>
using namespace std;

// Base class for Tourism Place
class TourismPlace {
protected:
    string name;
    string description;
    string district;

public:
    TourismPlace(string n, string desc, string dist) : name(n), description(desc), district(dist) {}

    virtual void displayInfo() const {
        cout << "Place: " << name << "\nDescription: " << description << "\nDistrict: " << district << endl;
    }

    string getName() const { return name; }
    string getDescription() const { return description; }
    string getDistrict() const { return district; }

    virtual ~TourismPlace() {}
};

// Derived class for Adventure Place
class AdventurePlace : public TourismPlace {
private:
    string activity;

public:
    AdventurePlace(string n, string desc, string dist, string act)
        : TourismPlace(n, desc, dist), activity(act) {}

    void displayInfo() const override {
        cout << "Adventure Place: " << name << "\nDescription: " << description
             << "\nDistrict: " << district << "\nActivity: " << activity << endl;
    }
};

// Derived class for Spiritual Place
class SpiritualPlace : public TourismPlace {
private:
    string deity;

public:
    SpiritualPlace(string n, string desc, string dist, string d)
        : TourismPlace(n, desc, dist), deity(d) {}

    void displayInfo() const override {
        cout << "Spiritual Place: " << name << "\nDescription: " << description
             << "\nDistrict: " << district << "\nDeity: " << deity << endl;
    }
};

// Derived class for Heritage Site
class HeritageSite : public TourismPlace {
private:
    int year;

public:
    HeritageSite(string n, string desc, string dist, int y)
        : TourismPlace(n, desc, dist), year(y) {}

    void displayInfo() const override {
        cout << "Heritage Site: " << name << "\nDescription: " << description
             << "\nDistrict: " << district << "\nYear: " << year << endl;
    }
};

// Derived class for Nature Reserve
class NatureReserve : public TourismPlace {
private:
    string species;

public:
    NatureReserve(string n, string desc, string dist, string s)
        : TourismPlace(n, desc, dist), species(s) {}

    void displayInfo() const override {
        cout << "Nature Reserve: " << name << "\nDescription: " << description
             << "\nDistrict: " << district << "\nSpecies: " << species << endl;
    }
};

// Distance class to represent distance between places
class Distance {
public:
    string source;
    string destination;
    int distance;

    Distance(string src, string dest, int dist)
        : source(src), destination(dest), distance(dist) {}

    friend ostream& operator<<(ostream& out, const Distance& d) {
        out << "Distance from " << d.source << " to " << d.destination << " is " << d.distance << " km.";
        return out;
    }

    bool operator<(const Distance& other) const {
        return this->distance < other.distance;
    }
};

// Main Application Class
class UttarakhandTourismApp {
private:
    vector<TourismPlace*> places;
    vector<Distance> distances;
    map<string, string> guidelines;
    vector<string> districts = {"Dehradun", "Tehri Garhwal", "Nainital", "Rudraprayag", "Chamoli", "Almora", "Champawat", "Pithoragarh", "Udham Singh Nagar", "Haridwar", "Uttarkashi", "Bageshwar", "Pauri Garhwal"};

public:
    UttarakhandTourismApp() {
        // Predefined places
        places.push_back(new TourismPlace("Mussoorie", "Known as the Queen of Hills.", "Dehradun"));
        places.push_back(new TourismPlace("Rishikesh", "Famous for yoga and river rafting.", "Dehradun"));
        places.push_back(new AdventurePlace("Dhanaulti", "Serene hill station.", "Tehri Garhwal", "Trekking"));
        places.push_back(new TourismPlace("Nainital", "Famous for the Naini Lake.", "Nainital"));
        places.push_back(new TourismPlace("Kedarnath", "Sacred Hindu temple site.", "Rudraprayag"));
        places.push_back(new SpiritualPlace("Badrinath", "Sacred temple dedicated to Lord Vishnu.", "Chamoli", "Vishnu"));
        places.push_back(new HeritageSite("Jageshwar", "Ancient cluster of over 100 stone temples.", "Almora", 9));
        places.push_back(new NatureReserve("Jim Corbett National Park", "Oldest national park in India.", "Nainital", "Tigers, Elephants"));
        places.push_back(new NatureReserve("Baleshwar Temple", "Famous for its exquisite architecture.", "Champawat", "Historic Temple"));
        places.push_back(new NatureReserve("Pithoragarh Fort", "Historic hill fort.", "Pithoragarh", "Historic"));
        places.push_back(new NatureReserve("Gularbhoj Reservoir", "A serene lake with migratory birds.", "Udham Singh Nagar", "Birdwatching"));
        places.push_back(new NatureReserve("Chandi Devi Temple", "Famous pilgrimage spot.", "Haridwar", "Hindu Temple"));
        places.push_back(new AdventurePlace("Gangotri", "Sacred origin of the Ganges river.", "Uttarkashi", "Trekking"));
        places.push_back(new SpiritualPlace("Bagnath Temple", "Dedicated to Lord Shiva.", "Bageshwar", "Shiva"));
        places.push_back(new HeritageSite("Lansdowne", "Popular hill station with colonial charm.", "Pauri Garhwal", 1887));

        // Predefined distances
        distances.push_back(Distance("Dehradun", "Mussoorie", 34));
        distances.push_back(Distance("Dehradun", "Rishikesh", 45));
        distances.push_back(Distance("Dehradun", "Dhanaulti", 60));
        distances.push_back(Distance("Dehradun", "Nainital", 280));
        distances.push_back(Distance("Dehradun", "Kedarnath", 250));
        distances.push_back(Distance("Dehradun", "Badrinath", 330));
        distances.push_back(Distance("Dehradun", "Jim Corbett National Park", 260));
        distances.push_back(Distance("Dehradun", "Baleshwar Temple", 325));
        distances.push_back(Distance("Dehradun", "Pithoragarh Fort", 450));
        distances.push_back(Distance("Dehradun", "Gularbhoj Reservoir", 380));
        distances.push_back(Distance("Dehradun", "Chandi Devi Temple", 54));
        distances.push_back(Distance("Dehradun", "Gangotri", 240));
        distances.push_back(Distance("Dehradun", "Bagnath Temple", 390));
        distances.push_back(Distance("Dehradun", "Lansdowne", 175));

        // Predefined guidelines
        guidelines["Do not litter"] = "Use designated dustbins.";
        guidelines["Respect customs"] = "Follow local traditions and cultures.";
        guidelines["Noise control"] = "Avoid creating unnecessary noise.";
        guidelines["Eco-friendly"] = "Adopt sustainable travel practices.";
        guidelines["Safety"] = "Carry emergency contacts and a first-aid kit.";
    }

    void viewPlacesByDistrict() {
        cout << "\n--- Select a District to View Places ---\n";
        for (size_t i = 0; i < districts.size(); i++) {
            cout << i + 1 << ". " << districts[i] << endl;
        }

        int choice;
        cout << "Enter your choice (1-" << districts.size() << "): ";
        cin >> choice;

        if (choice < 1 || choice > districts.size()) {
            cout << "Invalid choice. Returning to main menu.\n";
            return;
        }

        string selectedDistrict = districts[choice - 1];
        cout << "\n--- Places in " << selectedDistrict << " ---\n";

        bool found = false;
        for (auto place : places) {
            if (place->getDistrict() == selectedDistrict) {
                place->displayInfo();
                cout << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "No places found in " << selectedDistrict << ".\n";
        }
    }

    void findDistance() {
        string src, dest;
        src = "Dehradun";
        cin.ignore();
        cout << "Enter destination location: ";
        getline(cin, dest);

        bool found = false;
        for (const auto& dist : distances) {
            if ((dist.source == src && dist.destination == dest) ||
                (dist.source == dest && dist.destination == src)) {
                cout << dist << endl;
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Sorry, distance information for " << src << " to " << dest << " is not available.\n";
        }
    }

    void viewGuidelines() {
        cout << "\n--- Guidelines for Tourists ---\n";
        for (auto it = guidelines.begin(); it != guidelines.end(); ++it) {
            cout << it->first << ": " << it->second << endl;
        }
    }

    void savePlacesToFile() {
        ofstream outFile("places.txt");
        if (outFile.is_open()) {
            for (auto place : places) {
                outFile << place->getName() << ": " << place->getDescription() << " (" << place->getDistrict() << ")\n";
            }
            cout << "Places have been saved to places.txt\n";
            outFile.close();
        } else {
            cout << "Unable to open file for saving.\n";
        }
    }

    void startTourismBot() {
        string userInput;
        cout << "Welcome to the Uttarakhand Tourism Chatbot!\n";
        cout << "Type 'exit' to quit.\n";

        while (true) {
            cout << "\nPlease enter the type of tourism place you're looking for (adventure, spiritual, heritage, nature): ";
            getline(cin, userInput);

            if (userInput == "exit") {
                cout << "Goodbye! Have a nice day!\n";
                break;
            }

            transform(userInput.begin(), userInput.end(), userInput.begin(), ::tolower);

            bool found = false;
            for (auto place : places) {
                if ((userInput == "adventure" && dynamic_cast<AdventurePlace*>(place)) ||
                    (userInput == "spiritual" && dynamic_cast<SpiritualPlace*>(place)) ||
                    (userInput == "heritage" && dynamic_cast<HeritageSite*>(place)) ||
                    (userInput == "nature" && dynamic_cast<NatureReserve*>(place))) {
                    place->displayInfo();
                    found = true;
                }
            }

            if (!found) {
                cout << "Sorry, no places found for the given category. Please try again.\n";
            }
        }
    }

    ~UttarakhandTourismApp() {
        for (auto place : places) {
            delete place;
        }
    }
};

int main() {
    UttarakhandTourismApp app;
    int choice;

    while (true) {
        cout << "\n1. View Places by District\n2. Find Distance\n3. View Guidelines\n4. Save Places to File\n5. Start Tourism Bot\n6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                app.viewPlacesByDistrict();
                break;
            case 2:
                app.findDistance();
                break;
            case 3:
                app.viewGuidelines();
                break;
            case 4:
                app.savePlacesToFile();
                break;
            case 5:
                app.startTourismBot();
                break;
            case 6:
                cout << "Exiting the application.\n";
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
