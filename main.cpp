#include <iostream>
#include <cstdio>
#include <limits>
#include <climits>
#include <cstdlib>
#include <ctime>
#include <cfloat>
#include <vector>
#include <string>
#include <cstring>
#include <stack>
#include <cmath>
#include <fstream>
#include <queue>       // For priority_queue
#include <functional>  // For std::greater
#include <windows.h> // Required for Colors

using namespace std;
// === RAYLIB VISUALIZER GLOBALS ===
float visualAdj[11][11];
int N_runtime = 11;

#include "map_visualizer.h"

const int N = 11;  // Total number of locations

// Names of locations in Delhi
string names[11] = {"India Gate", "Akshardham Temple", "Rashtrapati Bhavan", "Red Fort",
                    "Yamuna Ghat", "Adventure Island", "ISKCON Temple", "Qutub Minar",
                    "Lotus Temple", "Hauz Khas Village", "Pacific Mall"};

// --- UI & AESTHETICS CLASS ---
class UI {
public:
    // Color Codes
    static const int COLOR_DEFAULT = 7;   // White
    static const int COLOR_PRIMARY = 11;  // Cyan/Light Blue
    static const int COLOR_SUCCESS = 10;  // Green
    static const int COLOR_WARNING = 14;  // Yellow
    static const int COLOR_ERROR   = 12;  // Red
    static const int COLOR_HEADER  = 13;  // Magenta
    static const int COLOR_BOX     = 3;   // Dark Cyan

    static void Color(int color) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    }

    static void ResetColor() {
        Color(COLOR_DEFAULT);
    }

    static void DrawLine(int length = 60) {
        Color(COLOR_BOX);
        cout << "\t";
        for(int i=0; i<length; i++) cout << char(205); // Double horizontal line
        cout << "\n";
        ResetColor();
    }

    static void TitleBox(string title) {
        Color(COLOR_BOX);
        cout << "\n\t" << char(201);
        for(int i=0; i<58; i++) cout << char(205);
        cout << char(187) << "\n";
       
        cout << "\t" << char(186);
        Color(COLOR_HEADER);
        int padding = (58 - title.length()) / 2;
        for(int i=0; i<padding; i++) cout << " ";
        cout << title;
        for(int i=0; i<58-padding-title.length(); i++) cout << " ";
        Color(COLOR_BOX);
        cout << char(186) << "\n";

        cout << "\t" << char(200);
        for(int i=0; i<58; i++) cout << char(205);
        cout << char(188) << "\n";
        ResetColor();
    }

    static void Logo() {
        Color(COLOR_PRIMARY);
        cout << "\n";
        cout << "\t  ____  _____ _     _   _ ___   \n";
        cout << "\t |  _ \\| ____| |   | | | |_ _|  \n";
        cout << "\t | | | |  _| | |   | |_| || |   \n";
        cout << "\t | |_| | |___| |___|  _  || |   \n";
        cout << "\t |____/|_____|_____|_| |_|___|  \n";
        cout << "\t  SMART ROUTE PLANNER (DELHI)   \n\n";
        ResetColor();
    }

    static void LoadingBar(string task) {
        cout << "\n\t" << task << " ";
        Color(COLOR_WARNING);
        cout << "[";
        for(int i=0; i<20; i++) {
            cout << "=";
            Sleep(20);
        }
        cout << "]";
        ResetColor();
        cout << " OK\n";
        Sleep(300);
    }

    // Aesthetic Route Node Display
    static void PrintRouteNode(string location, bool isStart = false, bool isEnd = false) {
        cout << "\t      ";
        if (isStart) {
            Color(COLOR_SUCCESS);
            cout << "  [ START ]";
        } else if (isEnd) {
            Color(COLOR_ERROR);
            cout << "   [ END ] ";
        } else {
            Color(COLOR_BOX);
            cout << "     |     ";
        }
        cout << "\n";
       
        cout << "\t      ";
        Color(COLOR_BOX); cout << char(201); for(int i=0;i<24;i++) cout << char(205); cout << char(187) << "\n";
       
        cout << "\t      ";
        Color(COLOR_BOX); cout << char(186);
        Color(COLOR_DEFAULT);
        cout << " " << location;
        for(int i=0; i<23-location.length(); i++) cout << " ";
        Color(COLOR_BOX); cout << char(186) << "\n";

        cout << "\t      ";
        Color(COLOR_BOX); cout << char(200); for(int i=0;i<24;i++) cout << char(205); cout << char(188) << "\n";
        ResetColor();
    }

    static void PrintArrow(string val, string unit) {
        cout << "\t         ";
        Color(COLOR_WARNING);
        cout << "  |  " << val << unit << "\n";
        cout << "\t           V\n";
        ResetColor();
    }
};

// --- USER MANAGEMENT CLASS ---
class UserManager {
    const string filename = "users.txt";

public:
    void signup() {
        system("CLS");
        UI::Logo();
        UI::TitleBox("REGISTER NEW USER");
        string username, password;
       
        cout << "\n\tEnter Username: ";
        UI::Color(UI::COLOR_PRIMARY); cin >> username; UI::ResetColor();
        cout << "\tEnter Password: ";
        UI::Color(UI::COLOR_PRIMARY); cin >> password; UI::ResetColor();

        ofstream file(filename, ios::app);
        if (file.is_open()) {
            file << username << " " << password << endl;
            file.close();
            UI::LoadingBar("Creating Profile...");
            UI::Color(UI::COLOR_SUCCESS);
            cout << "\n\t>> Registration Successful! You can now login.\n";
        } else {
            UI::Color(UI::COLOR_ERROR);
            cout << "\n\t>> Error: Could not open database file.\n";
        }
        UI::ResetColor();
        cout << "\n\tPress Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
    }

    bool login(string &loggedInUser) {
        system("CLS");
        UI::Logo();
        UI::TitleBox("USER LOGIN");
        string username, password, u, p;
       
        cout << "\n\tEnter Username: ";
        UI::Color(UI::COLOR_PRIMARY); cin >> username; UI::ResetColor();
        cout << "\tEnter Password: ";
        UI::Color(UI::COLOR_PRIMARY); cin >> password; UI::ResetColor();

        ifstream file(filename);
        bool found = false;

        if (file.is_open()) {
            while (file >> u >> p) {
                if (u == username && p == password) {
                    found = true;
                    break;
                }
            }
            file.close();
        }

        if (found) {
            loggedInUser = username;
            UI::LoadingBar("Verifying...");
            UI::Color(UI::COLOR_SUCCESS);
            cout << "\n\t>> Login Successful! Welcome, " << username << ".\n";
            UI::ResetColor();
            cout << "\n\tPress Enter to start...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
            return true;
        } else {
            UI::Color(UI::COLOR_ERROR);
            cout << "\n\t>> Invalid Username or Password!\n";
            UI::ResetColor();
            cout << "\n\tPress Enter to try again...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
            return false;
        }
    }
};

// --- GRAPH CLASS ---
class Graph {
public:
    struct Path {
    float dist;      // changed to float so haversine distances fit
    int traffic;
    float time;
};


    struct Activity {
        string name;
        int start;
        int end;
    };

      Path adj[N][N] = {{{10000}, {14}, {9}, {18}, {10}, {20}, {6}, {10000}, {18}, {10000}, {19}},
                      {{14}, {10000}, {10000}, {10000}, {10000}, {10000}, {9}, {10000}, {13}, {10000}, {10000}},
                      {{9}, {10000}, {10000}, {10000}, {10000}, {10000}, {10000}, {16}, {10}, {22}, {20}},
                      {{18}, {10000}, {10000}, {10000}, {21}, {22}, {10000}, {10000}, {10000}, {10000}, {10000}},
                      {{10}, {10000}, {10000}, {21}, {10000}, {10000}, {7}, {10000}, {10000}, {10000}, {10000}},
                      {{20}, {10000}, {10000}, {22}, {10000}, {10000}, {10000}, {10000}, {10000}, {10000}, {9}},
                      {{6}, {9}, {10000}, {10000}, {7}, {10000}, {10000}, {10000}, {10000}, {10000}, {10000}},
                      {{10000}, {10000}, {16}, {10000}, {10000}, {10000}, {10000}, {10000}, {16}, {10000}, {10000}},
                      {{18}, {13}, {10}, {10000}, {10000}, {10000}, {10000}, {16}, {10000}, {10000}, {10000}},
                      {{10000}, {10000}, {22}, {10000}, {10000}, {10000}, {10000}, {10000}, {10000}, {10000}, {14}},
                      {{19}, {10000}, {20}, {10000}, {10000}, {9}, {10000}, {10000}, {10000}, {14}, {10000}}};


    int availableActs[N][5] = {{0, 1, 2, 3, 4}, {0, 5, 7, 8, 9}, {1, 3, 6, 7, 9}, {2, 4, 5, 6, 8},
                               {0, 1, 4, 8, 9}, {0, 4, 5, 6, 7}, {2, 3, 4, 7, 8}, {1, 2, 4, 6, 9},
                               {0, 1, 3, 5, 7}, {5, 6, 7, 8, 9}, {3, 4, 6, 8, 9}};

    Activity activities[10];
    int n = 11;
    int speed = 32;
    queue<string> history;

    float dp[1 << N][N];
    int parent[1 << N][N];

    Graph() {
        srand(time(0));
        activities[0] = {"AB Exhibition", 10, 12};
        activities[1] = {"Heritage Walk", 6, 9};
        activities[2] = {"Fireworks Show", 21, 22};
        activities[3] = {"Light Show", 17, 18};
        activities[4] = {"CD Exhibition", 14, 16};
        activities[5] = {"Monuments Tour", 11, 14};
        activities[6] = {"PQ Show", 13, 15};
        activities[7] = {"Water Show", 10, 11};
        activities[8] = {"Birdwatching", 5, 7};
        activities[9] = {"Art Gallery", 16, 17};
        updateTime();

        // === Fill Raylib adjacency matrix ===
for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
        visualAdj[i][j] = adj[i][j].dist;

    }

    void updateTime() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (adj[i][j].dist != 10000) {
                    adj[i][j].traffic = rand() % 3;
                    if (adj[i][j].traffic == 1)      adj[i][j].time = (float)adj[i][j].dist / speed;
                    else if (adj[i][j].traffic == 2) adj[i][j].time = (float)adj[i][j].dist / (speed - 15);
                    else                             adj[i][j].time = (float)adj[i][j].dist / (speed + 15);
                } else {
                    adj[i][j].time = 10000;
                }
            }
        }
    }

bool isValidDate(const string& date) {
    if (date.length() != 10) return false;
    if (date[2] != '-' || date[5] != '-') return false;

    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;

    int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};

    // Leap year check
    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (leap) daysInMonth[1] = 29;

    return (day >= 1 && day <= daysInMonth[month - 1]);
}

string getCurrentDate() {
    time_t t = time(nullptr);
    tm *now = localtime(&t);

    char buffer[11];
    sprintf(buffer, "%02d-%02d-%04d", now->tm_mday, now->tm_mon + 1, now->tm_year + 1900);
    return string(buffer);
}

bool isFutureOrToday(const string& date) {
    if (!isValidDate(date)) return false;

    int d = stoi(date.substr(0, 2));
    int m = stoi(date.substr(3, 2));
    int y = stoi(date.substr(6, 4));

    string today = getCurrentDate();
    int td = stoi(today.substr(0, 2));
    int tm = stoi(today.substr(3, 2));
    int ty = stoi(today.substr(6, 4));

    if (y < ty) return false;
    if (y == ty && m < tm) return false;
    if (y == ty && m == tm && d < td) return false;

    return true;
}

    void updateSpeed(string currentUser) {
        system("CLS");
        UI::TitleBox("ADMIN SETTINGS");
       
        if (currentUser != "abc") {
            UI::Color(UI::COLOR_ERROR);
            cout << "\n\t>> ACCESS DENIED: Authorization Failed.";
            cout << "\n\t>> Only Admin (User: abc) can update the speed.\n";
            UI::ResetColor();
            cout << "\n\tPress Enter to return...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
            return;
        }

        int sp;
        while (1) {
            cout << "\n\t(Admin Verified)\n";
            cout << "\tCurrent Speed: " << speed << " km/h\n";
            cout << "\tEnter new speed: ";
            cin >> sp;
            if (sp > 50) cout << "\tSpeed cannot be greater than 50 km/h\n";
            else if (sp <= 15) cout << "\tEnter valid speed (>15 km/h)\n";
            else {
                speed = sp;
                updateTime();
                UI::Color(UI::COLOR_SUCCESS);
                cout << "\n\t>> Speed updated successfully.\n";
                UI::ResetColor();
                break;
            }
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
    }
    // Load history from user's file into the queue (FIFO order)
void loadHistoryFromFile(const string &user) {
    while (!history.empty()) history.pop(); // clear existing
    string filename = user + "_activities.txt";
    ifstream file(filename);
    if (!file.is_open()) return;

    string line;
    // Load file lines into queue in file order (oldest->newest)
    while (getline(file, line)) {
        if (!line.empty()) history.push(line);
    }
    file.close();
}

// Persist in-memory queue back to the file (overwrite)
void persistHistoryToFile(const string &user) {
    string filename = user + "_activities.txt";
    ofstream file(filename, ios::trunc); // overwrite
    if (!file.is_open()) return;

    // Copy queue so we don't mutate original
    queue<string> tmp = history;
    while (!tmp.empty()) {
        file << tmp.front() << "\n";
        tmp.pop();
    }
    file.close();
}


    void calculateShortestPath(int start, int end, bool useTime) {
    system("CLS");
    UI::LoadingBar("Calculating Optimal Path...");

    vector<float> dist(N, FLT_MAX);
    vector<int> par(N, -1);

    // Min-heap (cost, node)
    priority_queue<pair<float, int>, 
                   vector<pair<float, int>>, 
                   greater<pair<float, int>>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [currDist, u] = pq.top();
        pq.pop();

        // Skip if outdated
        if (currDist > dist[u]) continue;

        for (int v = 0; v < N; v++) {
            if (adj[u][v].dist == 10000) continue;

            float weight = useTime ? adj[u][v].time : (float)adj[u][v].dist;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                par[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    // No path found
    if (dist[end] == FLT_MAX) {
        cout << "\n\tNo path exists between " 
             << names[start] << " and " << names[end] << ".\n";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
        return;
    }

    // ---------- UI OUTPUT ----------
    UI::TitleBox("OPTIMAL PATH RESULT");

    stack<int> s;
    int curr = end;
    while (curr != -1) {
        s.push(curr);
        curr = par[curr];
    }

    bool first = true;
    while (!s.empty()) {
        int node = s.top();
        s.pop();

        if (first) {
            UI::PrintRouteNode(names[node], true, false);
            first = false;
        } else {
            UI::PrintArrow("Next", "");
            UI::PrintRouteNode(names[node], false, s.empty());
        }
    }

    cout << "\n\t";
    UI::Color(UI::COLOR_HEADER);
    cout << "TOTAL " << (useTime ? "TIME" : "DISTANCE") 
         << ": " << dist[end] << (useTime ? " hrs" : " km") << "\n";
    UI::ResetColor();

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();

    // === BUILD path vector for Raylib ===
vector<int> path;
stack<int> st;
int node = end;

while (node != -1) {
    st.push(node);
    node = par[node];
}
while (!st.empty()) {
    path.push_back(st.top());
    st.pop();
}

// === Launch Raylib window ===
showVisualRoute(path);

}

    void viewTraffic() {
        system("CLS");
        UI::TitleBox("LIVE TRAFFIC STATUS");
        cout << "\n";
       
        // Header Row
        cout << "\t";
        UI::Color(UI::COLOR_BOX); cout << "FROM -> TO             STATUS\n"; UI::ResetColor();
        UI::DrawLine(40);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (adj[i][j].dist != 10000) {
                    cout << "\t" << names[i].substr(0, 10) << ".. -> " << names[j].substr(0, 10) << ".. : ";
                    if (adj[i][j].traffic == 0) {
                        UI::Color(UI::COLOR_SUCCESS); cout << "LIGHT (Fast)\n";
                    }
                    else if (adj[i][j].traffic == 1) {
                        UI::Color(UI::COLOR_WARNING); cout << "NORMAL\n";
                    }
                    else {
                        UI::Color(UI::COLOR_ERROR); cout << "HEAVY (Slow)\n";
                    }
                    UI::ResetColor();
                }
            }
        }
        cout << "\n\tPress Enter to return...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
    }

    float solveTSP_DP(int mask, int pos, int startNode, bool useTime) {
        if (mask == (1 << n) - 1) {
            return useTime ? adj[pos][startNode].time : (float)adj[pos][startNode].dist;
        }
       
        if (dp[mask][pos] != -1.0f) {
            return dp[mask][pos];
        }

        float ans = FLT_MAX;
        int bestNext = -1;

        for (int nextCity = 0; nextCity < n; nextCity++) {
            if ((mask & (1 << nextCity)) == 0) {
                float weight = useTime ? adj[pos][nextCity].time : (float)adj[pos][nextCity].dist;
                float newCost = weight + solveTSP_DP(mask | (1 << nextCity), nextCity, startNode, useTime);
                if (newCost < ans) {
                    ans = newCost;
                    bestNext = nextCity;
                }
            }
        }
        parent[mask][pos] = bestNext;
        return dp[mask][pos] = ans;
    }

    void fullTour(int source, bool useTime) {
        system("CLS");
        UI::LoadingBar("Computing Optimized Tour...");
       
        for(int i=0; i<(1<<n); i++) {
            for(int j=0; j<n; j++) {
                dp[i][j] = -1.0f;
                parent[i][j] = -1;
            }
        }

        string metric = useTime ? "Time" : "Distance";
        string unit = useTime ? " hrs" : " km";

        float minVal = solveTSP_DP(1 << source, source, source, useTime);

        UI::TitleBox("FULL CITY TOUR ITINERARY");
        int curMask = 1 << source;
        int curPos = source;
       
        UI::PrintRouteNode(names[source], true, false);
       
        for(int i=0; i<n-1; i++) {
            int nextCity = parent[curMask][curPos];
            float val = useTime ? adj[curPos][nextCity].time : (float)adj[curPos][nextCity].dist;
           
            char buff[10];
sprintf(buff, "%.2f", val);
UI::PrintArrow(string(buff), unit);

            UI::PrintRouteNode(names[nextCity], false, false);
           
            curMask = curMask | (1 << nextCity);
            curPos = nextCity;
        }
       
        float lastVal = useTime ? adj[curPos][source].time : (float)adj[curPos][source].dist;
        UI::PrintArrow(to_string((int)lastVal), unit);
        UI::PrintRouteNode(names[source], false, true); // End at source

        cout << "\n\t";
        UI::Color(UI::COLOR_HEADER);
        cout << "TOTAL TOUR " << (useTime ? "TIME" : "DISTANCE") << ": " << minVal << unit << "\n";
        UI::ResetColor();
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();

        // === Build TSP TOUR PATH for Raylib ===
vector<int> path;
int visMask = (1 << source);
int visPos  = source;
path.push_back(source);

for (int i = 0; i < n - 1; i++) {
    int nextCity = parent[visMask][visPos];
    path.push_back(nextCity);
    visMask |= (1 << nextCity);
    visPos = nextCity;
}

// return to start
path.push_back(source);

// === Raylib window ===
showVisualRoute(path);

    }

    void selectTourStart(bool useTime) {
        system("CLS");
        UI::TitleBox("SELECT START POINT");
        for(int i=0; i<n; i++) {
            cout << "\t";
            UI::Color(UI::COLOR_PRIMARY); cout << "[" << i << "] ";
            UI::ResetColor(); cout << names[i] << "\n";
        }
       
        int s;
        cout << "\n\tEnter Location ID: ";
        cin >> s;
       
        if(s >= 0 && s < n) {
            fullTour(s, useTime);
        } else {
            UI::Color(UI::COLOR_ERROR); cout << "\n\tInvalid ID."; UI::ResetColor();
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
        }
    }

    void themedRoutes(string user) {
    system("CLS");
    UI::TitleBox("THEMED ROUTES");
    cout << "\t[1] Heritage Walk\n";
    cout << "\t[2] Shopping Spree\n";
    cout << "\t[3] Spiritual Journey\n";
    cout << "\n\tEnter Choice: ";
    int choice; cin >> choice;

    vector<int> route;
    string themeName;
    string subTheme;

    if (choice == 1) {
        themeName = "Heritage";
        cout << "\n\t--- Heritage Options ---\n";
        cout << "\t[1] Mughal Era (Red Fort -> Qutub Minar)\n";
        cout << "\t[2] British Era (India Gate -> Rashtrapati Bhavan)\n";
        cout << "\t[3] Full Circuit (All Major Monuments)\n";
        cout << "\tChoice: ";
        int hChoice; cin >> hChoice;

        if (hChoice == 1) { route = {3, 7}; subTheme = "Mughal Era"; }
        else if (hChoice == 2) { route = {0, 2}; subTheme = "British Era"; }
        else { route = {3, 0, 2, 7}; subTheme = "Full Circuit"; }
    }
    else if (choice == 2) {
        themeName = "Shopping";
        cout << "\n\t--- Shopping Options ---\n";
        cout << "\t[1] High Street (Hauz Khas)\n";
        cout << "\t[2] Mall Crawl (Pacific -> Adventure Is.)\n";
        cout << "\t[3] Shopaholic (Pacific -> Hauz Khas)\n";
        cout << "\tChoice: ";
        int sChoice; cin >> sChoice;

        if (sChoice == 1) { route = {9}; subTheme = "High Street"; }
        else if (sChoice == 2) { route = {10, 5}; subTheme = "Mall Crawl"; }
        else { route = {10, 9}; subTheme = "Shopaholic"; }
    }
    else if (choice == 3) {
        themeName = "Spiritual";
        cout << "\n\t--- Spiritual Options ---\n";
        cout << "\t[1] Modern (Akshardham -> Lotus)\n";
        cout << "\t[2] Devotional (ISKCON -> Akshardham)\n";
        cout << "\t[3] Serenity (Yamuna -> Lotus -> ISKCON)\n";
        cout << "\tChoice: ";
        int spChoice; cin >> spChoice;

        if (spChoice == 1) { route = {1, 8}; subTheme = "Modern"; }
        else if (spChoice == 2) { route = {6, 1}; subTheme = "Devotional"; }
        else { route = {4, 8, 6}; subTheme = "Serenity"; }
    }
    else {
        cout << "\tInvalid.";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
        return;
    }

    string date;
    cout << "\n\tEnter Date (DD-MM-YYYY): ";
    cin >> date;

    while (!isFutureOrToday(date)) {
        cout << "\tInvalid or Past Date! Enter again (DD-MM-YYYY): ";
        cin >> date;
    }

    system("CLS");
    UI::TitleBox(themeName + " - " + subTheme);
    cout << "\n";

    for (size_t i = 0; i < route.size(); i++) {
        UI::PrintRouteNode(names[route[i]], i==0, i==route.size()-1);
        if (i < route.size() - 1) {
            UI::PrintArrow("", "");
        }
    }

    cout << "\n\tSave route? (y/n): ";
    char saveCh; cin >> saveCh;
    if(saveCh == 'y' || saveCh == 'Y') {
        string saveFile = user + "_activities.txt";
        ofstream file(saveFile, ios::app);
        if(file.is_open()) {
            file << "\n--- " << themeName << ": " << subTheme << " on " << date << " ---\n";
            for (size_t i = 0; i < route.size(); i++) {
                file << names[route[i]];
                if (i < route.size() - 1) file << " -> ";
            }
            file << "\n---------------------------\n";
            file.close();
            UI::Color(UI::COLOR_SUCCESS);
            cout << "\t>> Saved to profile!\n";
            UI::ResetColor();
        }
    }

    cout << "\n\tPress Enter to return...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
}


    void dayPlan(int s, string user) {
    system("CLS");
    UI::TitleBox("DAY ACTIVITY PLANNER");

    string date;
    cout << "\n\tEnter Date (DD-MM-YYYY): ";
    cin >> date;

    while (!isFutureOrToday(date)) {
        cout << "\tInvalid or Past Date! Enter again (DD-MM-YYYY): ";
        cin >> date;
    }

    cout << "\n\tActivities at " << names[s] << ":\n";
    vector<Activity> V;
    int ch;
    for (int i = 0; i < 5; i++) {
        cout << "\t[" << i+1 << "] " << activities[availableActs[s][i]].name << " ("
             << activities[availableActs[s][i]].start << ":00 - "
             << activities[availableActs[s][i]].end << ":00) - Add? (1/0): ";
        cin >> ch;
        if (ch == 1) V.push_back(activities[availableActs[s][i]]);
    }

    if (V.empty()) {
        cout << "\tNo activities selected.";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
        return;
    }

    quicksort(V, 0, V.size() - 1);

    system("CLS");
    UI::TitleBox("OPTIMIZED SCHEDULE");
    cout << "\n";

    string saveFile = user + "_activities.txt";
    ofstream file(saveFile, ios::app);
    if(file.is_open()) file << "\n--- Day Plan at " << names[s] << " on " << date << " ---\n";

    auto printAndSave = [&](Activity a) {
        cout << "\t" << char(254) << " " << a.name << " (" << a.start << ":00 - " << a.end << ":00)\n";
        if(file.is_open()) file << a.name << " (" << a.start << ":00 - " << a.end << ":00)\n";
    };

    int temp = 0;
    printAndSave(V[0]);

    for (int i = 1; i < V.size(); i++) {
        if (V[i].start >= V[temp].end) {
            printAndSave(V[i]);
            temp = i;
        }
    }

    if(file.is_open()) {
        file << "---------------------------\n";
        file.close();
        UI::Color(UI::COLOR_SUCCESS);
        cout << "\n\t>> Plan saved successfully.\n";
        UI::ResetColor();
    }

    cout << "\n\tPress Enter to return...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
}


    void viewSavedPlans(string user) {
    system("CLS");
    UI::TitleBox("MY HISTORY (Oldest -> Newest)");

    // Ensure queue is loaded (if not already)
    // Optionally call loadHistoryFromFile(user) here if you want auto-load

    if (history.empty()) {
        cout << "\n\tNo saved plans found for " << user << ".\n";
    } else {
        cout << "\n";
        queue<string> tmp = history; // copy so original preserved
        while (!tmp.empty()) {
            cout << "\t" << tmp.front() << "\n";
            tmp.pop();
        }
    }

    cout << "\n\tPress Enter to return...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
}


    void quicksort(vector<Activity>& a, int l, int r) {
        if (l >= r) return;
        int p = partition(a, l, r);
        quicksort(a, l, p - 1);
        quicksort(a, p + 1, r);
    }

    int partition(vector<Activity>& a, int l, int r) {
        int p = r, j = l - 1;
        for (int i = l; i <= r; i++) {
            if (a[i].end < a[p].end) {
                j++;
                Activity temp = a[i]; a[i] = a[j]; a[j] = temp;
            }
        }
        Activity temp = a[p]; a[p] = a[j+1]; a[j+1] = temp;
        return j + 1;
    }

    void selectLocations(bool byTime) {
        system("CLS");
        UI::TitleBox("ROUTE FINDER");
        for(int i=0; i<n; i++) {
            cout << "\t[" << i << "] " << names[i] << "\n";
        }
       
        int s, e;
        cout << "\n\tEnter Start ID: "; cin >> s;
        cout << "\tEnter End ID:   "; cin >> e;
       
        if(s >= 0 && s < n && e >= 0 && e < n) calculateShortestPath(s, e, byTime);
        else {
            cout << "\tInvalid IDs.";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
        }
    }
   
    void selectDayPlan(string user) {
        system("CLS");
        UI::TitleBox("PLAN A DAY OUT");
        for(int i=0; i<n; i++) cout << "\t[" << i << "] " << names[i] << "\n";
       
        int s;
        cout << "\n\tChoose Location ID: "; cin >> s;
        if(s >= 0 && s < n) dayPlan(s, user);
        else { cout << "\tInvalid ID."; cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get(); }
    }

    void menu(string currentUser) {
        int choice;
        while (true) {
            system("CLS");
            UI::Logo();
            cout << "\t\t    User: " << currentUser << "\n";
            UI::DrawLine();
           
            cout << "\t[1]  Plan Full City Tour (TSP)\n";
            cout << "\t[2]  Update Speed (Admin)\n";
            cout << "\t[3]  View Traffic Status\n";
            cout << "\t[4]  Shortest Path (Distance)\n";
            cout << "\t[5]  Full Tour (Distance Only)\n";
            cout << "\t[6]  Fastest Path (Time)\n";
            cout << "\t[7]  Day Activity Planner\n";
            cout << "\t[8]  Themed Routes\n";
            cout << "\t[9]  Logout\n";
            cout << "\t[10] View History\n";
           
            UI::DrawLine();
            cout << "\tEnter Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: selectTourStart(true); break;
                case 2: updateSpeed(currentUser); break;
                case 3: viewTraffic(); break;
                case 4: selectLocations(false); break;
                case 5: fullTour(0, false); break;
                case 6: selectLocations(true); break;
                case 7: selectDayPlan(currentUser); break;
                case 8: themedRoutes(currentUser); break;
                case 9:persistHistoryToFile(currentUser);return;

                case 10: viewSavedPlans(currentUser); break;
                default: cout << "\tInvalid!\n"; cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get(); break;
            }
        }
    }
};

int main() {
    // Set Console to support colors
    system("color 07");
   
    UserManager UM;
    Graph G;
    int choice;
    string loggedInUser;

    while (true) {
        system("CLS");
        UI::Logo();
        UI::DrawLine();
        cout << "\t[1] Login\n";
        cout << "\t[2] Sign Up\n";
        cout << "\t[3] Exit\n";
        UI::DrawLine();
        cout << "\tEnter Choice: ";
        cin >> choice;

        if (choice == 1) {
            if (UM.login(loggedInUser)) {
    G.loadHistoryFromFile(loggedInUser); // load user's history into queue
    G.menu(loggedInUser);
}

        } else if (choice == 2) {
            UM.signup();
        } else if (choice == 3) {
            cout << "\n\tExiting...\n";
            exit(0);
        } else {
            cout << "\tInvalid Option.\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get();
        }
    }
    return 0;
}