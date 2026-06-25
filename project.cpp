#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;
class MetroEntity {
public:
    virtual string getName() const = 0;
    virtual ~MetroEntity() {}
};

class Station : public MetroEntity {
public:
    int id;
    string name;
    string line;
    string firstTrain;
    string lastTrain;
    vector<string> hotPlaces;

    Station() {}

    string getName() const override { return name; }

    void display() const {
        cout << "\n========== Station Info ==========\n";
        cout << "ID         : " << id << "\n";
        cout << "Name       : " << name << "\n";
        cout << "Line       : " << line << "\n";
        cout << "First Train: " << firstTrain << "\n";
        cout << "Last Train : " << lastTrain << "\n";
        cout << "Hot Places :\n";
        for (size_t i = 0; i < hotPlaces.size(); i++) {
            cout << "  - " << hotPlaces[i] << "\n";
        }
        cout << "==================================\n";
    }
};


class Line : public MetroEntity {
public:
    string lineName;
    vector<string> stationsInOrder;

    Line() {}
    Line(const string& name) : lineName(name) {}

    string getName() const override { return lineName; }

    void addStation(const string& stName) {
        stationsInOrder.push_back(stName);
    }
};

class RoutePlanner {
public:
    virtual bool plan(const string& src,
                      const string& dest,
                      vector<string>& path,
                      bool expressMode) = 0;
    virtual ~RoutePlanner() {}
};

class LineBasedRoutePlanner : public RoutePlanner {
private:
    const Line& blueLine;
    const Line& yellowLine;
    const Line& pinkLine;

    string toLower(string s) const {
        for (size_t i = 0; i < s.size(); ++i)
            if (s[i] >= 'A' && s[i] <= 'Z') s[i] = char(s[i] + 32);
        return s;
    }

    int findInLine(const Line& ln, const string& name) const {
        string low = toLower(name);
        for (size_t i = 0; i < ln.stationsInOrder.size(); ++i) {
            if (toLower(ln.stationsInOrder[i]) == low) return (int)i;
        }
        return -1;
    }

    vector<string> buildPathOnLine(const Line& ln, int from, int to) const {
        vector<string> path;
        if (from <= to) {
            for (int i = from; i <= to; ++i) path.push_back(ln.stationsInOrder[i]);
        } else {
            for (int i = from; i >= to; --i) path.push_back(ln.stationsInOrder[i]);
        }
        return path;
    }

public:
    LineBasedRoutePlanner(const Line& b, const Line& y, const Line& p)
        : blueLine(b), yellowLine(y), pinkLine(p) {}

    bool plan(const string& src,
              const string& dest,
              vector<string>& path,
              bool expressMode) override {
        path.clear();
        vector<string> rawPath;
        bool found = false;

        
        int sIdx[3] = {
            findInLine(blueLine, src),
            findInLine(yellowLine, src),
            findInLine(pinkLine, src)
        };
        int dIdx[3] = {
            findInLine(blueLine, dest),
            findInLine(yellowLine, dest),
            findInLine(pinkLine, dest)
        };
        const Line* lines[3] = { &blueLine, &yellowLine, &pinkLine };

        
        const char* interchanges[3][3] = {
            {"",            "Rajiv Chowk",    "Rajouri Garden"},
            {"Rajiv Chowk", "",               "INA"},
            {"Rajouri Garden", "INA",         ""}
        };

        
        for (int i = 0; i < 3 && !found; ++i) {
            if (sIdx[i] != -1 && dIdx[i] != -1) {
                rawPath = buildPathOnLine(*lines[i], sIdx[i], dIdx[i]);
                found = true;
            }
        }

        
        for (int a = 0; a < 3 && !found; ++a) {
            for (int b = 0; b < 3 && !found; ++b) {
                if (a == b || sIdx[a] == -1 || dIdx[b] == -1) continue;
                const char* intName = interchanges[a][b];
                if (!intName || intName[0] == '\0') continue;
                int iA = findInLine(*lines[a], intName);
                int iB = findInLine(*lines[b], intName);
                if (iA != -1 && iB != -1) {
                    vector<string> p1 = buildPathOnLine(*lines[a], sIdx[a], iA);
                    vector<string> p2 = buildPathOnLine(*lines[b], iB, dIdx[b]);
                    rawPath.insert(rawPath.end(), p1.begin(), p1.end());
                    rawPath.insert(rawPath.end(), p2.begin() + 1, p2.end());
                    found = true;
                }
            }
        }

        
        for (int a = 0; a < 3 && !found; ++a) {
            for (int b = 0; b < 3 && !found; ++b) {
                for (int c = 0; c < 3 && !found; ++c) {
                    if (a == b || b == c || a == c) continue;
                    if (sIdx[a] == -1 || dIdx[c] == -1) continue;

                    const char* intAB = interchanges[a][b];
                    const char* intBC = interchanges[b][c];
                    if (!intAB || intAB[0] == '\0' || !intBC || intBC[0] == '\0')
                        continue;

                    int iAB_a = findInLine(*lines[a], intAB);
                    int iAB_b = findInLine(*lines[b], intAB);
                    int iBC_b = findInLine(*lines[b], intBC);
                    int iBC_c = findInLine(*lines[c], intBC);

                    if (iAB_a != -1 && iAB_b != -1 && iBC_b != -1 && iBC_c != -1) {
                        vector<string> p1 = buildPathOnLine(*lines[a], sIdx[a], iAB_a);
                        vector<string> p2 = buildPathOnLine(*lines[b], iAB_b, iBC_b);
                        vector<string> p3 = buildPathOnLine(*lines[c], iBC_c, dIdx[c]);

                        rawPath.insert(rawPath.end(), p1.begin(), p1.end());
                        rawPath.insert(rawPath.end(), p2.begin() + 1, p2.end());
                        rawPath.insert(rawPath.end(), p3.begin() + 1, p3.end());
                        found = true;
                    }
                }
            }
        }

        
        if (!found) {
            int yB = findInLine(blueLine, "Yamuna Bank");
            int mP = findInLine(pinkLine, "Mayur Vihar Phase 1");
            if (yB != -1 && mP != -1) {
                
                if (sIdx[0] != -1 && dIdx[2] != -1) {
                    vector<string> p1 = buildPathOnLine(blueLine, sIdx[0], yB);
                    vector<string> p2 = buildPathOnLine(pinkLine, mP, dIdx[2]);
                    rawPath.insert(rawPath.end(), p1.begin(), p1.end());
                    rawPath.insert(rawPath.end(), p2.begin() + 1, p2.end());
                    found = true;
                }
                
                else if (sIdx[2] != -1 && dIdx[0] != -1) {
                    vector<string> p1 = buildPathOnLine(pinkLine, sIdx[2], mP);
                    vector<string> p2 = buildPathOnLine(blueLine, yB, dIdx[0]);
                    rawPath.insert(rawPath.end(), p1.begin(), p1.end());
                    rawPath.insert(rawPath.end(), p2.begin() + 1, p2.end());
                    found = true;
                }
            }
        }

        if (!found) return false;

        
        if (expressMode && rawPath.size() > 2) {
            path.clear();
            path.push_back(rawPath[0]);
            for (size_t i = 2; i + 1 < rawPath.size(); i += 2)
                path.push_back(rawPath[i]);
            path.push_back(rawPath[rawPath.size() - 1]);
        } else {
            path = rawPath;
        }
        return true;
    }
};


class MetroSystem {
private:
    vector<Station> stations;

    Line blueLine;
    Line yellowLine;
    Line pinkLine;

    RoutePlanner* planner;
    LineBasedRoutePlanner linePlanner;

    string toLower(string s) const {
        for (size_t i = 0; i < s.size(); ++i)
            if (s[i] >= 'A' && s[i] <= 'Z') s[i] = char(s[i] + 32);
        return s;
    }

    string trim(string s) const {
        while (!s.empty() && s[0] == ' ') s.erase(0, 1);
        while (!s.empty() && s[s.size()-1] == ' ') s.erase(s.size()-1, 1);
        return s;
    }

    int findStationIndexByName(const string& name) const {
        string low = toLower(name);
        for (size_t i = 0; i < stations.size(); i++) {
            if (toLower(stations[i].name) == low) return (int)i;
        }
        return -1;
    }

    double calculateFare(double km) const {
        if (km <= 2) return 10;
        if (km <= 5) return 20;
        if (km <= 12) return 30;
        if (km <= 21) return 40;
        if (km <= 32) return 50;
        return 60;
    }

    int timeToMinutes(const string& t) const {
        int h = 0, m = 0;
        sscanf(t.c_str(), "%d:%d", &h, &m);
        return h * 60 + m;
    }

    string minutesToTime(int minutes) const {
        int h = minutes / 60;
        int m = minutes % 60;
        char buf[10];
        sprintf(buf, "%02d:%02d", h, m);
        return string(buf);
    }

public:
    MetroSystem()
        : blueLine("Blue"), yellowLine("Yellow"), pinkLine("Pink"),
          linePlanner(blueLine, yellowLine, pinkLine) {
        planner = &linePlanner; 
    }

    void setupLines() {
        
        blueLine.stationsInOrder.clear();
        blueLine.addStation("Dwarka Sector 21");
        blueLine.addStation("Dwarka Sector 14");
        blueLine.addStation("Dwarka Sector 12");
        blueLine.addStation("Dwarka Sector 9");
        blueLine.addStation("Dwarka Mor");
        blueLine.addStation("Uttam Nagar East");
        blueLine.addStation("Janakpuri East");
        blueLine.addStation("Tilak Nagar");
        blueLine.addStation("Subhash Nagar");
        blueLine.addStation("Rajouri Garden");
        blueLine.addStation("Moti Nagar");
        blueLine.addStation("Karol Bagh");
        blueLine.addStation("Ramakrishna Ashram Marg");
        blueLine.addStation("Rajiv Chowk");
        blueLine.addStation("Barakhamba Road");
        blueLine.addStation("Mandi House");
        blueLine.addStation("Pragati Maidan");
        blueLine.addStation("Akshardham");
        blueLine.addStation("Yamuna Bank");
        blueLine.addStation("IP Extension");
        blueLine.addStation("Anand Vihar");
        blueLine.addStation("Kaushambi");
        blueLine.addStation("Vaishali");

        
        yellowLine.stationsInOrder.clear();
        yellowLine.addStation("Samaypur Badli");
        yellowLine.addStation("Rohini Sector 18,19");
        yellowLine.addStation("Rithala");
        yellowLine.addStation("Netaji Subhash Place");
        yellowLine.addStation("Kashmere Gate");
        yellowLine.addStation("Civil Lines");
        yellowLine.addStation("Vidhan Sabha");
        yellowLine.addStation("Vishwavidyalaya");
        yellowLine.addStation("GTB Nagar");
        yellowLine.addStation("Model Town");
        yellowLine.addStation("Azadpur");
        yellowLine.addStation("Chandni Chowk");
        yellowLine.addStation("New Delhi");
        yellowLine.addStation("Rajiv Chowk");
        yellowLine.addStation("Patel Chowk");
        yellowLine.addStation("Central Secretariat");
        yellowLine.addStation("Udyog Bhawan");
        yellowLine.addStation("Lok Kalyan Marg");
        yellowLine.addStation("Jor Bagh");
        yellowLine.addStation("INA");
        yellowLine.addStation("AIIMS");
        yellowLine.addStation("Green Park");
        yellowLine.addStation("Hauz Khas");
        yellowLine.addStation("Malviya Nagar");
        yellowLine.addStation("Saket");
        yellowLine.addStation("Qutub Minar");
        yellowLine.addStation("Chhattarpur");
        yellowLine.addStation("Ghitorni");
        yellowLine.addStation("Arjan Garh");
        yellowLine.addStation("Guru Dronacharya");
        yellowLine.addStation("Sikandarpur");
        yellowLine.addStation("MG Road");
        yellowLine.addStation("IFFCO Chowk");
        yellowLine.addStation("HUDA City Centre");
        yellowLine.addStation("Khan Market");
        yellowLine.addStation("Nehru Place");

        
        pinkLine.stationsInOrder.clear();
        pinkLine.addStation("Majlis Park");
        pinkLine.addStation("Azadpur");
        pinkLine.addStation("Netaji Subhash Place");
        pinkLine.addStation("Shakurpur");
        pinkLine.addStation("Punjabi Bagh West");
        pinkLine.addStation("Rajouri Garden");
        pinkLine.addStation("Mayapuri");
        pinkLine.addStation("Naraina Vihar");
        pinkLine.addStation("Delhi Cantt");
        pinkLine.addStation("Durgabai Deshmukh South Campus");
        pinkLine.addStation("INA");
        pinkLine.addStation("Lajpat Nagar");
        pinkLine.addStation("Mayur Vihar Phase 1");
        pinkLine.addStation("Mayur Vihar Pocket 1");
    }

    bool loadStations(const string& filename) {
        ifstream file(filename.c_str());
        if (!file.is_open()) {
            cout << "Error: Cannot open " << filename << "\n";
            return false;
        }
        stations.clear();
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            Station st;
            stringstream ss(line);
            string temp;
            getline(ss, temp, '|'); st.id = atoi(temp.c_str());
            getline(ss, st.name, '|');
            getline(ss, st.line, '|');
            getline(ss, st.firstTrain, '|');
            getline(ss, st.lastTrain, '|');
            string hotStr;
            getline(ss, hotStr);
            stringstream hss(hotStr);
            string place;
            while (getline(hss, place, ',')) {
                place = trim(place);
                if (!place.empty()) st.hotPlaces.push_back(place);
            }
            stations.push_back(st);
        }
        file.close();
        setupLines();
        return true;
    }

    void listStations() const {
        cout << "\n========== All Stations ==========\n";
        for (size_t i = 0; i < stations.size(); ++i) {
            cout << stations[i].id << ". " << stations[i].name
                 << " [" << stations[i].line << "]\n";
        }
        cout << "==================================\n";
    }

    void showStationInfo() const {
        cout << "\nEnter station name: ";
        string name;
        getline(cin, name);
        int idx = findStationIndexByName(name);
        if (idx == -1) {
            cout << "Station not found!\n";
            return;
        }
        stations[idx].display();
    }

    void planJourney() const {
        cout << "\nEnter source station: ";
        string src, dest;
        getline(cin, src);
        cout << "Enter destination station: ";
        getline(cin, dest);

        int choice;
        cout << "\nChoose metro type:\n";
        cout << "1. Normal Metro (all stops)\n";
        cout << "2. Express Metro (fewer stops, faster)\n";
        cout << "Enter choice (1 or 2): ";
        cin >> choice;
        cin.ignore();

        bool express = (choice == 2);
        vector<string> namePath;
        bool ok = planner->plan(src, dest, namePath, express);
        if (!ok) {
            cout << "No route found between these stations.\n";
            return;
        }

        int timePerStop = express ? 2 : 3;
        double kmPerStop = 1.0;
        int totalTime = int(namePath.size() - 1) * timePerStop;
        double totalDist = double(namePath.size() - 1) * kmPerStop;
        double fare = calculateFare(totalDist);

        cout << "\n========== Journey Details ==========\n";
        cout << "Mode: " << (express ? "Express Metro" : "Normal Metro") << "\n\n";
        cout << "Route:\n";
        for (size_t i = 0; i < namePath.size(); ++i) {
            cout << "  " << (i + 1) << ". " << namePath[i];
            if (i + 1 < namePath.size()) cout << " -->";
            cout << "\n";
        }
        cout << "\nTotal Stations: " << namePath.size() << "\n";
        cout << "Travel Time   : " << totalTime << " minutes\n";
        cout << "Distance      : " << fixed << setprecision(1) << totalDist << " km\n";
        cout << "Fare          : Rs " << fare << "\n";

        cout << "\nHot Places on Route:\n";
        for (size_t i = 0; i < namePath.size(); ++i) {
            int idx = findStationIndexByName(namePath[i]);
            if (idx != -1) {
                cout << "\n[" << stations[idx].name << "]\n";
                for (size_t j = 0; j < stations[idx].hotPlaces.size(); ++j) {
                    cout << "  - " << stations[idx].hotPlaces[j] << "\n";
                }
            }
        }
        cout << "==================================\n";
    }

    void fullDayPlanner() const {
        cout << "\n========== Full Day Planner ==========\n";
        cout << "Enter your home/nearest station: ";
        string home;
        getline(cin, home);

        int homeIdx = findStationIndexByName(home);
        if (homeIdx == -1) {
            cout << "Station not found!\n";
            return;
        }

        int n;
        cout << "How many free time slots do you have today? ";
        cin >> n;
        cin.ignore();
        if (n <= 0) {
            cout << "Invalid number of slots.\n";
            return;
        }

        struct Slot {
            int startMin;
            int endMin;
            string startStr, endStr;
        };
        vector<Slot> slots;

        for (int i = 0; i < n; ++i) {
            string s,e;
            cout << "\nSlot " << (i+1) << ":\n";
            cout << "  Start time (HH:MM): ";
            getline(cin, s);
            cout << "  End time (HH:MM):   ";
            getline(cin, e);

            int sMin = timeToMinutes(s);
            int eMin = timeToMinutes(e);
            if (sMin >= eMin) {
                cout << "  Invalid slot. Skipping.\n";
                continue;
            }
            Slot slot;
            slot.startMin = sMin;
            slot.endMin = eMin;
            slot.startStr = s;
            slot.endStr = e;
            slots.push_back(slot);
        }

        if (slots.empty()) {
            cout << "No valid slots.\n";
            return;
        }

        
        vector<string> places;
        places.push_back("Rajiv Chowk");
        places.push_back("Chandni Chowk");
        places.push_back("Kashmere Gate");
        places.push_back("Hauz Khas");
        places.push_back("Qutub Minar");
        places.push_back("Akshardham");
        places.push_back("Khan Market");
        places.push_back("Nehru Place");
        places.push_back("Karol Bagh");
        places.push_back("Mayur Vihar Phase 1");
        places.push_back("Netaji Subhash Place");
        places.push_back("Rajouri Garden");

        vector<bool> used(places.size(), false);

        cout << "\n========== Your Day Plan ==========\n";

        const Station& homeSt = stations[homeIdx];

        for (size_t i = 0; i < slots.size(); ++i) {
            const Slot& slot = slots[i];
            int slotDur = slot.endMin - slot.startMin;

            int dwell;
            if (slotDur <= 90) dwell = 30;
            else if (slotDur <= 180) dwell = 60;
            else dwell = 90;

            cout << "\n--- Slot " << (i+1) << ": "
                 << slot.startStr << " to " << slot.endStr << " ---\n";

            bool foundAny = false;

            for (size_t p = 0; p < places.size(); ++p) {
                if (used[p]) continue; // avoid repeating same place

                int destIdx = findStationIndexByName(places[p]);
                if (destIdx == -1) continue;
                const Station& destSt = stations[destIdx];

                int travel = 15; // rough estimate each way
                int totalNeed = travel + dwell + travel;
                if (totalNeed <= slotDur) {
                    int depart = slot.startMin;
                    int arrive = depart + travel;
                    int leave  = arrive + dwell;
                    int back   = leave + travel;

                    cout << "Suggested: " << destSt.name << "\n";
                    cout << "  " << minutesToTime(depart) << " - "
                         << minutesToTime(arrive) << " : Travel from "
                         << homeSt.name << " to " << destSt.name << "\n";
                    cout << "  " << minutesToTime(arrive) << " - "
                         << minutesToTime(leave) << " : Explore\n";
                    cout << "    Places to see:\n";
                    for (size_t h = 0; h < destSt.hotPlaces.size(); ++h) {
                        cout << "      - " << destSt.hotPlaces[h] << "\n";
                    }
                    cout << "  " << minutesToTime(leave) << " - "
                         << minutesToTime(back) << " : Return to "
                         << homeSt.name << "\n";

                    used[p] = true;
                    foundAny = true;
                    break;
                }
            }

            if (!foundAny) {
                cout << "No suitable place fits in this slot.\n";
            }
        }

        cout << "\n====================================\n";
    }
};


int main() {
    MetroSystem metro;
    if (!metro.loadStations("stations.txt")) {
        return 1;
    }

    int choice;
    do {
        cout << "\n======== Delhi Metro Planner (OOP + Polymorphism) ========\n";
        cout << "1. Plan a Journey\n";
        cout << "2. View Station Info\n";
        cout << "3. List All Stations\n";
        cout << "4. Full Day Planner\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: metro.planJourney(); break;
            case 2: metro.showStationInfo(); break;
            case 3: metro.listStations(); break;
            case 4: metro.fullDayPlanner(); break;
            case 5: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}