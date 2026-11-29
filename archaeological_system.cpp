#include <streambuf>
#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <algorithm>
#include <cctype>
#include <cmath>

#include <fstream>
#include <sstream>
#include <random>
#include <ctime>

using namespace std;

// ==========================================
// TWO-SCREEN TERMINAL HISTORY
// ==========================================

class TwoScreenBuffer : public streambuf {
private:
    streambuf* originalBuffer;
    string currentScreen;
    string previousScreen;

    protected:
     int_type overflow(int_type character) override {
        if (traits_type::eq_int_type(character, traits_type::eof())) {
        return traits_type::not_eof(character);
     }

      char output = traits_type::to_char_type(character);
    currentScreen += output;

     return originalBuffer->sputc(output);
    }

      streamsize xsputn(const char* text, streamsize count) override {
      currentScreen.append(text, static_cast<size_t>(count));
     return originalBuffer->sputn(text, count);
    }
     int sync() override {
   return originalBuffer->pubsync();
     }
    public:
     explicit TwoScreenBuffer(streambuf* buffer) {
      originalBuffer = buffer;
     }

                                                                                                                                    void nextScreen() {
                                                                                                                                            originalBuffer->pubsync();

                                                                                                                                                    previousScreen = currentScreen;
                                                                                                                                                            currentScreen.clear();

                                                                                                                                                                    // Clear old terminal output and scrollback.
                                                                                                                                                                            const char* clearCommand = "\033[3J\033[2J\033[H";

                                                                                                                                                                                    originalBuffer->sputn(clearCommand, 11);

                                                                                                                                                                                            // Restore the immediately previous screen.
                                                                                                                                                                                                    if (!previousScreen.empty()) {
                                                                                                                                                                                                                originalBuffer->sputn(
                                                                                                                                                                                                                                previousScreen.c_str(),
                                                                                                                                                                                                                                                previousScreen.length()
                                                                                                                                                                                                                                                            );
                                                                                                                                                                                                                                                                    }

                                                                                                                                                                                                                                                                            originalBuffer->pubsync();
                                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                                                };

                                                                                                                                                                                                                                                                                TwoScreenBuffer* screenHistory = nullptr;

// ==========================================
// DYNAMIC SYSTEM LAYOUT FUNCTIONS
// ==========================================

void printDynamicSection(string title, vector<string> content) {

        if (screenHistory != nullptr) {
                screenHistory->nextScreen();
                    }

                        int width = 40;

                            // Determine the longest content or title.
                                if (title.length() > width) {
                                        width = title.length();
                                            }

                                                for (const string& line : content) {
                                                        if (line.length() > width) {
                                                                    width = line.length();
                                                                            }
                                                                                }

                                                                                    // Print top border.
                                                                                        cout << "\n" << string(width + 4, '=') << "\n";

                                                                                            // Center the title.
                                                                                                int padding = (width + 4 - title.length()) / 2;

                                                                                                    cout << string(padding, ' ')
                                                                                                             << title
                                                                                                                      << "\n";

                                                                                                                          // Print separator.
                                                                                                                              cout << string(width + 4, '=') << "\n";

                                                                                                                                  // Print content.
                                                                                                                                      for (const string& line : content) {
                                                                                                                                              cout << "  " << line << "\n";
                                                                                                                                                  }

                                                                                                                                                      // Print bottom border.
                                                                                                                                                          cout << string(width + 4, '=') << "\n";
                                                                                                                                                          }


    
// MAXIMUM NUMBER OF SITES
const int MAX_SITES = 100;

// STRUCTURE FOR EXCAVATION SITE
struct ExcavationSite {
    string siteID;
    string siteName;
    string location;
    double latitude;
    double longitude;
    string description;
    string status;
};

struct Artifact {
    int artifactID;
    string siteID;
    string artifactName;
    string discoveryDate;
    string discoverer;
    string excavationGrid;
    string discoveryDescription;
    
};

// STRUCTURE FOR ARTIFACT CLASSIFICATION
struct ArtifactClassification {
    int artifactID;
    string category;
    string material;
    string characteristics;
    string classificationNotes;
};

// STRUCTURE FOR ARTIFACT AGE ESTIMATION
struct AgeEstimation {
    int artifactID;
    string historicalPeriod;
    int startingYear;
    int endingYear;
    int minimumAge;
    int maximumAge;
    string referenceBasis;
    string estimationNotes;
};

// STRUCTURE FOR HISTORICAL PERIOD REFERENCES
struct HistoricalPeriod {
    string periodName;
    int startingYear;
    int endingYear;
};

struct ExcavationTeam {
    string teamMemberID;
    string memberName;
    string contactInformation;
    string assignedRole;
    string siteID;
};

vector<ExcavationTeam> excavationTeam;
int nextTeamID = 1;


// STRUCTURE FOR PRESERVATION MANAGEMENT

struct PreservationRecord {

    int preservationID;
    int artifactID;
    string preservationActivity;
    string preservationMethod;
    string responsiblePerson;
    string preservationDate;
    string nextMonitoringDate;
    string preservationStatus;

};

// STRUCTURE FOR RESTORATION FACILITIES AND MUSEUMS

struct HeritageFacility {

    int facilityID;
    string facilityName;
    string facilityType;
    string location;
    string contactPerson;
    string contactNumber;
    string services;

};


// STRUCTURE FOR ARTIFACT TRANSFERS

struct ArtifactTransfer {

    int transferID;
    int artifactID;
    int facilityID;
    string transferDate;
    string transferPurpose;
    string transferStatus;

};

// STRUCTURE FOR USER MANAGEMENT

struct User {

    int userID;
    string fullName;
    string username;
    string password;
    string role;

};



// GLOBAL ARRAY
ExcavationSite sites[MAX_SITES];
int siteCount = 0;


// MAXIMUM NUMBER OF ARTIFACTS
const int MAX_ARTIFACTS = 500;

// GLOBAL ARTIFACT ARRAY
Artifact artifacts[MAX_ARTIFACTS];
int artifactCount = 0;
int nextArtifactID = 1;


// MAXIMUM NUMBER OF CLASSIFICATIONS
const int MAX_CLASSIFICATIONS = 500;

// GLOBAL CLASSIFICATION ARRAY
ArtifactClassification classifications[MAX_CLASSIFICATIONS];
int classificationCount = 0;

// TWO-DIMENSIONAL ARRAY FOR CLASSIFICATION CATEGORIES
string classificationOptions[5][2] = {

    {"Fossils", "Preserved remains or traces of ancient organisms."},

    {"Pottery", "Ceramic objects such as pots, jars, and fragments."},

    {"Tools", "Objects made or used for practical activities."},

    {"Jewelry", "Decorative objects such as rings, beads, and ornaments."},

    {"Other Artifacts", "Other discovered materials that do not fit the listed categories."}

};

// MAXIMUM NUMBER OF AGE ESTIMATION RECORDS
const int MAX_AGE_RECORDS = 500;

// GLOBAL AGE ESTIMATION ARRAY
AgeEstimation ageRecords[MAX_AGE_RECORDS];
int ageCount = 0;

// CURRENT REFERENCE YEAR
const int CURRENT_YEAR = 2026;

// PREDEFINED PHILIPPINE HISTORICAL PERIODS
HistoricalPeriod historicalPeriods[5] = {

    {"Precolonial Period (before 1565)", 0, 1565},

    {"Spanish Colonial Period", 1565, 1898},

    {"American Colonial Period", 1898, 1946},

    {"Japanese Occupation Period", 1942, 1945},

    {"Postwar Period (1946 onward)", 1946, 2026}

};

// EXCAVATION TEAM ARRAY

const int MAX_TEAM_MEMBERS = 100;

ExcavationTeam teamMembers[MAX_TEAM_MEMBERS];


int teamCount = 0;

int nextMemberID = 1;

// PRESERVATION RECORD ARRAY

const int MAX_PRESERVATION = 500;

PreservationRecord preservationRecords[MAX_PRESERVATION];

int preservationCount = 0;
int nextPreservationID = 1;

// RESTORATION AND MUSEUM ARRAYS

const int MAX_FACILITIES = 100;
const int MAX_TRANSFERS = 500;

HeritageFacility facilities[MAX_FACILITIES];
ArtifactTransfer transfers[MAX_TRANSFERS];

int facilityCount = 0;
int transferCount = 0;

int nextFacilityID = 1;
int nextTransferID = 1;


// USER MANAGEMENT ARRAY

const int MAX_USERS = 100;

User users[MAX_USERS];

int userCount = 0;
int nextUserID = 1;



// FUNCTION DECLARATIONS

//EXCAVATION SITE MANAGEMENT
void excavationSiteMenu();
void registerSite();
void viewSites();
void searchSite();
void updateSite();
void deleteSite();
int findSite(string id);
string generateSiteID();

void artifactMenu();
void classificationMenu();
void agePeriodMenu();
void teamMenu();
void preservationMenu();
void restorationMenu();
void reportsMenu();
void userMenu();

// ARTIFACT DISCOVERY AND CATALOGUING
void artifactMenu();
void registerArtifact();
void viewArtifacts();
void searchArtifact();
void updateArtifact();
void deleteArtifact();

int findArtifact(int id);
void displayArtifact(int index);

// ARTIFACT CLASSIFICATION
void classificationMenu();
void classifyArtifact();
void viewClassifications();
void searchClassification();
void updateClassification();
void deleteClassification();

int findClassification(int id);
void displayClassification(int index);

string toLowerCase(string text);

string suggestClassification(
    string artifactName,
    string material,
    string characteristics
);

string confirmClassification(string suggested);

// AGE ESTIMATION AND HISTORICAL PERIOD MANAGEMENT
void ageEstimationMenu();
void estimateArtifactAge();
void viewAgeEstimates();
void searchAgeEstimate();
void updateAgeEstimate();
void deleteAgeEstimate();

int findAgeEstimate(int id);
void displayAgeEstimate(int index);
void calculateAgeRange(int periodChoice, int &minimumAge, int &maximumAge);





// TEAM MANAGEMENT
void registerTeamMember();
void viewTeamMembers();
void searchTeamMember();
void updateTeamMember();
void deleteTeamMember();

// SEARCH FUNCTIONS
int findTeamMember(int id);

// DISPLAY FUNCTIONS
void displayTeamMember(int index);

// PRESERVATION MANAGEMENT FUNCTIONS

void preservationMenu();

void addPreservationRecord();
void viewPreservationRecords();
void searchPreservationRecord();
void updatePreservationRecord();
void deletePreservationRecord();

int findPreservationRecord(int id);

void displayPreservationRecord(int index);


// RESTORATION AND MUSEUM FUNCTIONS

void restorationMuseumMenu();

// FACILITY MANAGEMENT
void registerFacility();
void viewFacilities();
void searchFacility();
void updateFacility();
void deleteFacility();

// ARTIFACT TRANSFER MANAGEMENT
void recordArtifactTransfer();
void viewArtifactTransfers();
void searchArtifactTransfer();

// SEARCH FUNCTIONS
int findFacility(int id);
int findArtifactTransfer(int id);

// DISPLAY FUNCTIONS
void displayFacility(int index);
void displayArtifactTransfer(int index);


// REPORTS AND RECORDS FUNCTIONS

void reportsMenu();


void generateSystemSummary();
void displaySite(int index);
void generateSiteReport();
void generateArtifactReport();
void generateActivityReport();



int findUser(int id);
void displayUser(int index);

void registerUser();
void login();
void userAccountMenu();
bool loginUser();
void userMenu();
void adminMenu();
void adminLogin();


// EXCAVATION SITE FILE HANDLING

void saveSites();
void loadSites();
//artifact catalog FH
void saveArtifacts();
void loadArtifacts();
void saveClassifications();
void loadClassifications();


string readValidatedName(string prompt) {
    string input;

    while (true) {
        cout << prompt << " (0 = Back): ";
        getline(cin >> ws, input);

        if (input == "0") {
            return "0";
        }

        bool valid = !input.empty();
        bool hasLetter = false;

        for (char c : input) {
            if (isalpha(static_cast<unsigned char>(c))) {
                hasLetter = true;
            }
            else if (c != ' ' && c != '-' &&
                     c != '\'' && c != '.') {
                valid = false;
                break;
            }
        }

        if (valid && hasLetter) {
            return input;
        }

        cout << "Invalid name! Use letters, spaces, "
             << "hyphens, apostrophes, and periods only.\n";
    }
}


string readValidatedWords(string prompt) {
    string input;

    while (true) {
        cout << prompt;
        getline(cin >> ws, input);

        bool valid = !input.empty();
        bool hasLetter = false;

        for (char c : input) {
            if (isalpha(static_cast<unsigned char>(c))) {
                hasLetter = true;
            }
            else if (c != ' ') {
                valid = false;
                break;
            }
        }

        if (valid && hasLetter) {
            return input;
        }

        cout << "Invalid input! Please enter words using letters and spaces only.\n";
    }
}

string readValidatedUsername(string prompt) {
    string input;

    while (true) {
        cout << prompt << " (0 = Back): ";
        getline(cin >> ws, input);

        if (input == "0") {
            return "0";
        }

        if (input.length() > 30) {
            cout << "Username too long! Maximum of 30 characters allowed.\n";
            continue;
        }

        bool valid = !input.empty();
        bool hasContent = false;

        for (char c : input) {
            if (isalnum(static_cast<unsigned char>(c))) {
                hasContent = true;
            }
            else if (c == '_') {
                continue;
            }
            else {
                valid = false;
                break;
            }
        }

        if (valid && hasContent) {
            return input;
        }

        cout << "Invalid username! Use letters, numbers, "
             << "and underscores (_) only.\n";
    }
}

string readValidatedDescription(string prompt) {
    string input;

    while (true) {
        cout << prompt;
        getline(cin >> ws, input);

        if (input.length() > 200) {
            cout << "Input too long! Maximum of 200 characters allowed. Please try again.\n";
            continue;
        }

        bool valid = !input.empty();
        bool hasContent = false;

        for (char c : input) {
            if (isalnum(static_cast<unsigned char>(c))) {
                hasContent = true;
            }
            else if (isspace(static_cast<unsigned char>(c)) ||
                     c == '.' || c == ',' || c == ';' ||
                     c == ':' || c == '!' || c == '?' ||
                     c == '\'' || c == '"' ||
                     c == '(' || c == ')' ||
                     c == '-' || c == '_' ||
                     c == '/' || c == '\\' ||
                     c == '@' || c == '#' ||
                     c == '&' || c == '+' ||
                     c == '%') {
                continue;
            }
            else {
                valid = false;
                break;
            }
        }

        if (valid && hasContent) {
            return input;
        }

        cout << "Invalid description! Use letters, numbers, spaces, "
             << "and common punctuation only.\n";
    }
}



int readValidatedInteger(string prompt) {
    string input;

    while (true) {
        cout << prompt;
        getline(cin >> ws, input);

        bool valid = !input.empty();

        for (char c : input) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                valid = false;
                break;
            }
        }

        if (valid) {
            try {
                size_t position;
                long long number = stoll(input, &position);

                if (position == input.length() &&
                    number <= numeric_limits<int>::max()) {
                    return static_cast<int>(number);
                }
            }
            catch (...) {
                // Invalid or out-of-range number.
            }
        }

        cout << "Invalid input! Please enter whole numbers only.\n";
    }
}


string readValidatedDigits(string prompt) {
    string input;

    while (true) {
        cout << prompt;
        getline(cin >> ws, input);

        bool valid = (input.length() == 11);

        for (char c : input) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                valid = false;
                break;
            }
        }

        if (valid) {
            return input;
        }

        cout << "Invalid input! Please enter exactly 11 digits only.\n";
    }
}

char readBackConfirmation(string prompt) {
    string input;

    while (true) {
        cout << prompt << " (0 = Back): ";
        getline(cin >> ws, input);

        if (input == "0") {
            return 'B';
        }

        if (input == "Y" || input == "y") {
            return 'Y';
        }

        if (input == "N" || input == "n") {
            return 'N';
        }

        cout << "Invalid input! Please enter Y, N, or 0 only.\n";
    }
}


void registerUser() {
    string fullname, username, password, confirmPassword;
    string savedUsername, savedPassword, savedName;
    string line;

    int step = 0;

    cout << "\n===== CREATE USER ACCOUNT =====\n";
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the account menu.\n";

    cout << "\nPASSWORD REQUIREMENTS:\n";
    cout << "- At least 8 characters\n";
    cout << "- Maximum of 15 characters\n";
    cout << "- Must contain at least one letter (A-Z)\n";
    cout << "- Must contain at least one number (0-9)\n";
    cout << "- Must contain at least one special character\n";
    cout << "- Allowed special characters: _ - * @ # $ % & ! + ? .\n";
    cout << "- No spaces or other special characters allowed\n";

    while (step < 4) {

        // FULL NAME
        if (step == 0) {
            fullname = readValidatedName("Enter Full Name:");

            if (fullname == "0") {
                cout << "\nReturning to account menu...\n";
                return;
            }

            step++;
        }

        // USERNAME
        else if (step == 1) {
            username = readValidatedUsername("Create Username:");

            if (username == "0") {
                step--;
                continue;
            }

            ifstream file("users.txt");
            bool usernameExists = false;

            while (getline(file, line)) {
                stringstream ss(line);

                getline(ss, savedName, '|');
                getline(ss, savedUsername, '|');
                getline(ss, savedPassword, '|');

                if (username == savedUsername) {
                    usernameExists = true;
                    break;
                }
            }

            file.close();

            if (usernameExists) {
                cout << "\nUsername already exists! Please try another.\n";
                continue;
            }

            step++;
        }

        // PASSWORD
        else if (step == 2) {
            bool validPassword = false;

            while (!validPassword) {
                bool hasLetter = false;
                bool hasNumber = false;
                bool hasSpecial = false;

                cout << "\nCreate Password (0 = Back): ";
                getline(cin, password);

                if (password == "0") {
                    step--;
                    break;
                }

                if (password.length() > 15) {
                   cout << "\nPassword too long! Maximum of 15 characters allowed.\n";
                   continue;
                }

                validPassword = password.length() >= 8;

                for (char c : password) {
                    if (isalpha(static_cast<unsigned char>(c))) {
                        hasLetter = true;
                    }
                    else if (isdigit(static_cast<unsigned char>(c))) {
                        hasNumber = true;
                    }
                    else if (string("_-*@#$%&!+?.").find(c)
                             != string::npos) {
                        hasSpecial = true;
                    }
                    else {
                        validPassword = false;
                    }
                }

                if (!hasLetter || !hasNumber || !hasSpecial) {
                    validPassword = false;
                }

                if (!validPassword) {
                    cout << "\nInvalid password!\n";
                    cout << "Your password must follow all the requirements.\n";
                }
            }

            if (validPassword) {
                step++;
            }
        }

        // CONFIRM PASSWORD
        else if (step == 3) {
            cout << "\nConfirm Password (0 = Back): ";
            getline(cin, confirmPassword);

            if (confirmPassword == "0") {
                step--;
                continue;
            }
            if (confirmPassword.length() > 15) {
                cout << "\nPassword too long! Maximum of 15 characters allowed.\n";
                continue;
            }

            if (password != confirmPassword) {
                cout << "\nPasswords do not match! Please try again.\n";
                continue;
            }

            step++;
        }
    }

    // SAVE ACCOUNT ONLY AFTER ALL INPUTS ARE VALID
    ofstream output("users.txt", ios::app);

    if (!output) {
        cout << "\nUnable to save account. Please try again.\n";
        return;
    }

    output << fullname << "|"
           << username << "|"
           << password << "\n";

    output.close();

    cout << "\nAccount created successfully!\n";
    cout << "You can now log in.\n";
}


bool loginUser() {
    string username, password;
    string savedName, savedUsername, savedPassword;
    string line;

    int step = 0;

    cout << "\n===== USER LOGIN =====\n";
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the account menu.\n";

    while (step < 2) {

        if (step == 0) {
            username = readValidatedUsername("Username:");

            if (username == "0") {
                cout << "\nReturning to account menu...\n";
                return false;
            }

            step++;
        }

        else if (step == 1) {
            cout << "Password (0 = Back): ";
            getline(cin, password);

            if (password == "0") {
                step--;
                continue;
            }
            if (password.length() > 15) {
               cout << "\nPassword too long! Maximum of 15 characters allowed.\n";
               step--;
               continue;
            }

            step++;
        }
    }

    ifstream file("users.txt");

    if (!file) {
        cout << "\nUnable to access user records.\n";
        return false;
    }

    while (getline(file, line)) {
        stringstream ss(line);

        getline(ss, savedName, '|');
        getline(ss, savedUsername, '|');
        getline(ss, savedPassword, '|');

        if (username == savedUsername &&
            password == savedPassword) {

            file.close();

            cout << "\nLogin successful!\n";
            cout << "Welcome, " << savedName << "!\n";

            return true;
        }
    }

    file.close();

    cout << "\nInvalid username or password.\n";

    return false;
}

void userAccountMenu() {
    int choice;

    do {
        printDynamicSection("USER ACCOUNT", {
    "[1] Log In",
    "[2] Create Account",
    "[3] Back"
});

                choice = readValidatedInteger("Enter choice: ");

        

        if (choice == 1) {
            if (loginUser()) {
                userMenu();
            }
        }
        else if (choice == 2) {
            registerUser();
        }
        else if (choice == 3) {
            cout << "Returning to main menu...\n";
        }
        else {
            cout << "Invalid choice.\n";
        }

    }
     while (choice != 3);
}

void ExcavationTeamManagement();
void userMenu() {
    int choice;

    do {
        printDynamicSection("USER MENU", {
    "[1] Excavation Site Management",
    "[2] Artifact Discovery and Cataloguing",
    "[3] Artifact Classification",
    "[4] Artifact Age Estimation",
    "[5] Excavation Team Management",
    "[6] Preservation Management",
    "[7] Log Out"
});
                choice = readValidatedInteger("Enter your choice: ");
        

        switch (choice) {
            case 1:
                excavationSiteMenu();
                break;

            case 2:
                artifactMenu();
                break;

            case 3:
                classificationMenu();
                break;

            case 4:
                ageEstimationMenu();
                break;

                case 5:
    ExcavationTeamManagement();
    break;

case 6:
    preservationMenu();
    break;

            case 7:
                cout << "\nLogging out...\n";
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 7);
}

void trackingReportsMenu();

void adminMenu() {
    int choice;

    do {
        printDynamicSection("ADMIN MENU", {
            "[1] Tracking and Records",
            "[2] Reports",
            "[3] Restoration and Museum Management",
            "[4] Log Out"
        });

        choice = readValidatedInteger("Enter your choice: ");

        switch (choice) {
            case 1:
                trackingReportsMenu();
                break;

            case 2:
                reportsMenu();
                break;

            case 3:
                restorationMuseumMenu();
                break;

            case 4:
                cout << "\nLogging out...\n";
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 4);
}

void login() {
    int choice;

    string username;
    string password;

    do {
        printDynamicSection("ARCHAEOLOGICAL MANAGEMENT SYSTEM", {
    "LOGIN",
    "[1] User",
    "[2] Admin",
    "[3] Exit"
});
                choice = readValidatedInteger("Enter your choice: ");
        


 if (choice == 1) {

    userAccountMenu();

}
else if (choice == 2) {

            cout << "\nEnter Username: ";
            cin >> username;

            cout << "Enter Password: ";
            cin >> password;

                if (username == "admin" && password == "admin123") {
                    cout << "\nAdmin Login Successful!\n";
                    adminMenu();
                }
                else {
                    cout << "\nInvalid username or password.\n";
                }
            

        } else if (choice == 3) {
            cout << "\nExiting Archaeological Management System...\n";
        }
        else {
            cout << "\nInvalid choice. Please try again.\n";
        }


    } while (choice != 3);
}


void trackingReportsMenu() {
    int choice;

    do {
        printDynamicSection("TRACKING AND RECORDS", {
            "[1] View Excavation Site Records",
            "[2] View Artifact Catalogue",
            "[3] View Classification Records",
            "[4] View Age Estimation Records",
            "[5] View Preservation Records",
            "[6] Back to Admin Menu"
        });

        choice = readValidatedInteger("Enter your choice: ");

        switch (choice) {
            case 1:
                viewSites();
                break;

            case 2:
                viewArtifacts();
                break;

            case 3:
                viewClassifications();
                break;

            case 4:
                viewAgeEstimates();
                break;

            case 5:
                viewPreservationRecords();
                break;

            case 6:
                cout << "\nReturning to Admin Menu...\n";
                break;

            default:
                cout << "\nInvalid choice!\n";
        }

    } while (choice != 6);
}

// MAIN FUNCTION
int main() {

    TwoScreenBuffer screenBuffer(cout.rdbuf());
        streambuf* originalBuffer = cout.rdbuf();

            screenHistory = &screenBuffer;
                cout.rdbuf(&screenBuffer);

                    loadSites();
                        loadArtifacts();
                            loadClassifications();

                                login();

                                    cout.flush();
                                        cout.rdbuf(originalBuffer);
                                            screenHistory = nullptr;

                                                return 0;
                                                }
// EXCAVATION SITE MANAGEMENT

void excavationSiteMenu() {

    int choice;

    do {

        printDynamicSection("EXCAVATION SITE MANAGEMENT", {
    "1. Register New Excavation Site",
    "2. View All Excavation Sites",
    "3. Search Excavation Site",
    "4. Update Site Information",
    "5. Delete Site Record",
    "6. Return to Main Menu"
});

                choice = readValidatedInteger("\nEnter your choice: ");
        

        

        switch (choice) {

            case 1:
                registerSite();
                break;

            case 2:
                viewSites();
                break;

            case 3:
                searchSite();
                break;

            case 4:
                updateSite();
                break;

            case 5:
                deleteSite();
                break;

            case 6:
                cout << "\nReturning to Main Menu..." << endl;
                break;

            default:
                cout << "\nInvalid choice!" << endl;
        }

    } while (choice != 6);
}




bool isValidText(string input) {
    bool hasContent = false;

    if (input.empty()) {
        return false;
    }

    for (char ch : input) {
        if (isalnum(static_cast<unsigned char>(ch))) {
            hasContent = true;
        }
        else if (isspace(static_cast<unsigned char>(ch)) ||
                 ch == ',' || ch == '.' ||
                 ch == '-' || ch == '\'' ||
                 ch == '"' || ch == ';' ||
                 ch == ':' || ch == '!' ||
                 ch == '?' || ch == '(' ||
                 ch == ')' || ch == '_' ||
                 ch == '/' || ch == '\\' ||
                 ch == '@' || ch == '#' ||
                 ch == '&' || ch == '+' ||
                 ch == '%') {
            continue;
        }
        else {
            return false;
        }
    }

    return hasContent;
}

string readValidatedText(string prompt) {
    string input;

    while (true) {
        cout << prompt;
        getline(cin, input);

        if (input.length() > 200) {
            cout << "Input too long! Maximum of 200 characters allowed. Please try again.\n";
            continue;
        }

        if (isValidText(input)) {
            return input;
        }

        cout << "Invalid input! Please enter letters, numbers, spaces, "
             << "and common punctuation only.\n";
    }
}

double readValidatedDouble(string prompt, double minimum, double maximum) {
    string input;
    double number;

    while (true) {
        cout << prompt;
        getline(cin, input);

        try {
            size_t position;
            number = stod(input, &position);

            if (position != input.length() ||
                !isfinite(number) ||
                number < minimum ||
                number > maximum) {

                cout << "Invalid input! Please enter a valid number within the allowed range.\n";
            }
            else {
                return number;
            }
        }
        catch (...) {
            cout << "Invalid input! Numbers only. Please try again.\n";
        }
    }
}


string readBackText(string prompt) {
    string input;

    while (true) {
        cout << prompt << " (0 = Back): ";
        getline(cin, input);

        if (input == "0") {
            return "0";
        }

        if (input.length() > 200) {
            cout << "Input too long! Maximum of 200 characters allowed. Please try again.\n";
            continue;
        }

        if (isValidText(input)) {
            return input;
        }

        cout << "Invalid input! Please enter letters, numbers, "
             << "spaces, and common punctuation only.\n";
    }
}

string readBackDigits(string prompt) {
    string input;

    while (true) {
        cout << prompt << " (0 = Back): ";
        getline(cin >> ws, input);

        if (input == "0") {
            return "0";
        }

        bool valid = (input.length() == 11);

        for (char c : input) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                valid = false;
                break;
            }
        }

        if (valid) {
            return input;
        }

        cout << "Invalid input! Please enter exactly 11 digits only.\n";
    }
}

string readBackWords(string prompt) {
    string input;

    while (true) {
        cout << prompt << " (0 = Back): ";
        getline(cin >> ws, input);

        if (input == "0") {
            return "0";
        }

        bool valid = !input.empty();
        bool hasLetter = false;

        for (char c : input) {
            if (isalpha(static_cast<unsigned char>(c))) {
                hasLetter = true;
            }
            else if (c != ' ') {
                valid = false;
                break;
            }
        }

        if (valid && hasLetter) {
            return input;
        }

        cout << "Invalid input! Please enter words using letters and spaces only.\n";
    }
}

int readBackInteger(string prompt) {
    string input;

    while (true) {
        cout << prompt << " (0 = Back): ";
        getline(cin >> ws, input);

        if (input == "0") {
            return 0;
        }

        bool valid = !input.empty();

        for (char c : input) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                valid = false;
                break;
            }
        }

        if (valid) {
            try {
                size_t position;
                long long number = stoll(input, &position);

                if (position == input.length() &&
                    number > 0 &&
                    number <= numeric_limits<int>::max()) {
                    return static_cast<int>(number);
                }
            }
            catch (...) {
                // Invalid or out-of-range number.
            }
        }

        cout << "Invalid input! Please enter a valid positive number.\n";
    }
}

double readBackDouble(string prompt, double minimum, double maximum) {
    string input;
    double number;

    while (true) {
        cout << prompt << " (0 = Back): ";
        getline(cin, input);

        if (input == "0") {
            return numeric_limits<double>::quiet_NaN();
        }

        try {
            size_t position;
            number = stod(input, &position);

            if (position == input.length() &&
                isfinite(number) &&
                number >= minimum &&
                number <= maximum) {
                return number;
            }
        }
        catch (...) {
            // Invalid number.
        }

        cout << "Invalid input! Please enter a valid number "
             << "within the allowed range.\n";
    }
}

// REGISTER NEW EXCAVATION SITE
// GENERATE UNIQUE 8-CHARACTER EXCAVATION SITE ID

string generateSiteID() {

    const string characters =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    random_device rd;
    mt19937 generator(rd());

    uniform_int_distribution<int> distribution(
        0, static_cast<int>(characters.length()) - 1
    );

    string newID;
    bool exists;

    do {
        newID.clear();

        for (int i = 0; i < 8; i++) {
            newID += characters[distribution(generator)];
        }

        exists = false;

        for (int i = 0; i < siteCount; i++) {
            if (sites[i].siteID == newID) {
                exists = true;
                break;
            }
        }

    } while (exists);

    return newID;
}

void registerSite() {

    if (siteCount >= MAX_SITES) {
        cout << "\nSite storage is full!\n";
        return;
    }

    ExcavationSite newSite;
    int step = 0;

    printDynamicSection("REGISTER EXCAVATION SITE", {});
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "For latitude or longitude, enter 0.0 if the coordinate is zero.\n";
    cout << "Entering 0 without a decimal point will be treated as Back.\n";
    cout << "At the first input, 0 returns to the site menu.\n";

    newSite.siteID = generateSiteID();

    while (step < 6) {

        if (step == 0) {
            newSite.siteName = readBackText("Enter Site Name:");

            if (newSite.siteName == "0") {
                cout << "\nReturning to site menu...\n";
                return;
            }

            step++;
        }

        else if (step == 1) {
            newSite.location = readBackText("Enter Location:");

            if (newSite.location == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {
            newSite.latitude = readBackDouble(
                "Enter Latitude (0 = Back, use 0.0 for zero):", -90.0, 90.0
            );

            if (isnan(newSite.latitude)) {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {
            newSite.longitude = readBackDouble(
                    "Enter Longitude (0 = Back, use 0.0 for zero):",
                -180.0, 180.0
            );

            if (isnan(newSite.longitude)) {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {
            newSite.description =
                readBackText("Enter Description:");

            if (newSite.description == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 5) {
            string statusChoice;

            cout << "\nSelect Site Status:\n";
            cout << "[1] Active\n";
            cout << "[2] Inactive\n";
            cout << "[3] Completed\n";

            cout << "Enter Choice (0 = Back): ";
            getline(cin, statusChoice);

            if (statusChoice == "0") {
                step--;
                continue;
            }
            else if (statusChoice == "1") {
                newSite.status = "Active";
            }
            else if (statusChoice == "2") {
                newSite.status = "Inactive";
            }
            else if (statusChoice == "3") {
                newSite.status = "Completed";
            }
            else {
                cout << "Invalid choice! Please select 1, 2, or 3.\n";
                continue;
            }

            step++;
        }
    }

    sites[siteCount] = newSite;
    siteCount++;

    saveSites();

    printDynamicSection("EXCAVATION SITE REGISTERED SUCCESSFULLY!", {
        "Site ID: " + newSite.siteID,
        "Site Name: " + newSite.siteName,
        "Location: " + newSite.location,
        "Latitude: " + to_string(newSite.latitude),
        "Longitude: " + to_string(newSite.longitude),
        "Description: " + newSite.description,
        "Status: " + newSite.status
    });
}

// VIEW ALL EXCAVATION SITES    
void displaySite(int index) {

    if (index < 0 || index >= siteCount) {
        cout << "\nInvalid excavation site index." << endl;
        return;
    }

    printDynamicSection("EXCAVATION SITE DETAILS", {
        "Site ID: " + sites[index].siteID,
        "Site Name: " + sites[index].siteName,
        "Location: " + sites[index].location,
        "Latitude: " + to_string(sites[index].latitude),
        "Longitude: " + to_string(sites[index].longitude),
        "Description: " + sites[index].description,
        "Status: " + sites[index].status
    });
}


void viewSites() {

    printDynamicSection("REGISTERED EXCAVATION SITES", {
    "Total Registered Sites: " + to_string(siteCount)
});

    if (siteCount == 0) {
        cout << "No excavation sites registered yet." << endl;
        return;
    }

    
    for (int i = 0; i < siteCount; i++) {
        displaySite(i);
    }
}


// FIND SITE USING ID

int findSite(string id) {

    for (int i = 0; i < siteCount; i++) {

        if (sites[i].siteID == id) {
            return i;
        }
    }

    return -1;
}

// SEARCH EXCAVATION SITE

void searchSite() {

    string id;

    cout << "\nEnter Site ID to Search: ";
    getline(cin >> ws, id);

    int index = findSite(id);

    if (index == -1) {
        cout << "\nExcavation site not found!" << endl;
        return;
    }

    cout << "\n===== SITE RECORD FOUND =====" << endl;

    cout << "Site ID: " << sites[index].siteID << endl;
    cout << "Site Name: " << sites[index].siteName << endl;
    cout << "Location: " << sites[index].location << endl;
    cout << "Latitude: " << sites[index].latitude << endl;
    cout << "Longitude: " << sites[index].longitude << endl;
    cout << "Description: " << sites[index].description << endl;
    cout << "Status: " << sites[index].status << endl;
}

// UPDATE SITE INFORMATION

void updateSite() {

    string id;

    cout << "\nEnter Site ID to Update (0 = Back): ";
    getline(cin >> ws, id);

    if (id == "0") {
        cout << "\nReturning to site menu...\n";
        return;
    }

    int index = findSite(id);

    if (index == -1) {
        cout << "\nExcavation site not found!" << endl;
        return;
    }

    cout << "\n===== UPDATE SITE INFORMATION =====" << endl;
    cout << "[NOTICE] Type 0 to return to the previous input.\n";
    cout << "For latitude or longitude, enter 0.0 if the coordinate is zero.\n";
    cout << "Entering 0 without a decimal point will be treated as Back.\n";

    ExcavationSite updatedSite = sites[index];
    int step = 0;

    while (step < 6) {

        if (step == 0) {
            updatedSite.siteName =
                readBackText("Enter New Site Name:");

            if (updatedSite.siteName == "0") {
                cout << "\nUpdate cancelled.\n";
                return;
            }

            step++;
        }

        else if (step == 1) {
            updatedSite.location =
                readBackText("Enter New Location:");

            if (updatedSite.location == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {
            updatedSite.latitude = readBackDouble(
            "Enter New Latitude (0 = Back, use 0.0 for zero):",
              -90.0, 90.0
            );

            if (isnan(updatedSite.latitude)) {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {
            updatedSite.longitude = readBackDouble(
            "Enter New Longitude (0 = Back, use 0.0 for zero):",
             -180.0, 180.0
            );

            if (isnan(updatedSite.longitude)) {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {
            updatedSite.description =
                readBackText("Enter New Description:");

            if (updatedSite.description == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 5) {
            string statusChoice;

            cout << "\nSelect New Status:\n";
            cout << "[1] Active\n";
            cout << "[2] Inactive\n";
            cout << "[3] Completed\n";

            cout << "Enter Choice (0 = Back): ";
            getline(cin, statusChoice);

            if (statusChoice == "0") {
                step--;
                continue;
            }
            else if (statusChoice == "1") {
                updatedSite.status = "Active";
            }
            else if (statusChoice == "2") {
                updatedSite.status = "Inactive";
            }
            else if (statusChoice == "3") {
                updatedSite.status = "Completed";
            }
            else {
                cout << "Invalid status! Please select 1, 2, or 3.\n";
                continue;
            }

            step++;
        }
    }

    sites[index] = updatedSite;
    saveSites();

    cout << "\nSite information successfully updated!" << endl;
}

// DELETE SITE RECORD

void deleteSite() {

    string id;

    cout << "\nEnter Site ID to Delete: ";
    getline(cin >> ws, id);

    int index = findSite(id);

    if (index == -1) {
        cout << "\nExcavation site not found!" << endl;
        return;
    }

    for (int i = 0; i < artifactCount; i++) {
        if (artifacts[i].siteID == id) {
            cout << "\nCannot delete this site! "
                 << "Artifacts are still assigned to it.\n";
            return;
        }
    }

    for (int i = 0; i < excavationTeam.size(); i++) {
        if (excavationTeam[i].siteID == id) {
            cout << "\nCannot delete this site! "
                 << "Team members are still assigned to it.\n";
            return;
        }
    }
    
    for (int i = index; i < siteCount - 1; i++) {
        sites[i] = sites[i + 1];
    }

    siteCount--;
    saveSites();

    cout << "\nSite record successfully deleted!" << endl;
}

// ========================================
// EXCAVATION SITE FILE HANDLING
// ========================================

// SAVE EXCAVATION SITES TO FILE

void saveSites() {

    ofstream file("sites.txt");

    if (!file.is_open()) {
        cout << "\nError: Unable to save excavation site records.\n";
        return;
    }

    for (int i = 0; i < siteCount; i++) {

        file << sites[i].siteID << "|"
             << sites[i].siteName << "|"
             << sites[i].location << "|"
             << sites[i].latitude << "|"
             << sites[i].longitude << "|"
             << sites[i].description << "|"
             << sites[i].status << "\n";
    }

    file.close();
}


// LOAD EXCAVATION SITES FROM FILE

void loadSites() {

    ifstream file("sites.txt");

    if (!file.is_open()) {
        // The file does not exist yet.
        // It will be created when the first site is saved.
        return;
    }

    string line;

    siteCount = 0;

    while (getline(file, line) && siteCount < MAX_SITES) {

        stringstream ss(line);
        ExcavationSite loadedSite;
        string latitudeText;
        string longitudeText;

        getline(ss, loadedSite.siteID, '|');
        getline(ss, loadedSite.siteName, '|');
        getline(ss, loadedSite.location, '|');
        getline(ss, latitudeText, '|');
        getline(ss, longitudeText, '|');
        getline(ss, loadedSite.description, '|');
        getline(ss, loadedSite.status);

        try {

            loadedSite.latitude = stod(latitudeText);
            loadedSite.longitude = stod(longitudeText);

            sites[siteCount] = loadedSite;
            siteCount++;

        }
        catch (...) {

            // Skip a record if its coordinates are invalid.
            continue;
        }
    }

    file.close();
}

// ARTIFACT DISCOVERY AND CATALOGUING MENU

void artifactMenu() {

    int choice;

    do {

        printDynamicSection("ARTIFACT DISCOVERY AND CATALOGUING", {
    "1. Register New Artifact",
    "2. View All Artifacts",
    "3. Search Artifact",
    "4. Update Artifact Information",
    "5. Delete Artifact Record",
    "6. Return to Main Menu"
});

                choice = readValidatedInteger("\nEnter your choice: ");

        

        switch (choice) {

            case 1:
                registerArtifact();
                break;

            case 2:
                viewArtifacts();
                break;

            case 3:
                searchArtifact();
                break;

            case 4:
                updateArtifact();
                break;

            case 5:
                deleteArtifact();
                break;

            case 6:
                cout << "\nReturning to Main Menu..." << endl;
                break;

            default:
                cout << "\nInvalid choice!" << endl;
        }

    } while (choice != 6);
}

bool isValidDiscoveryDate(string date, bool allowFuture = false) {
    if (date.length() != 10 ||
        date[2] != '/' || date[5] != '/') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5)
            continue;

        if (!isdigit(static_cast<unsigned char>(date[i])))
            return false;
    }

    int month = stoi(date.substr(0, 2));
    int day = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    if (month < 1 || month > 12 || year < 1)
        return false;

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (year % 400 == 0 ||
        (year % 4 == 0 && year % 100 != 0)) {
        daysInMonth[1] = 29;
    }

    if (day < 1 || day > daysInMonth[month - 1])
        return false;

    // Check whether the date is in the future.
    if (!allowFuture) {
        time_t currentTime = time(nullptr);
        tm* currentDate = localtime(&currentTime);

        if (currentDate == nullptr)
            return false;

        int currentYear = currentDate->tm_year + 1900;
        int currentMonth = currentDate->tm_mon + 1;
        int currentDay = currentDate->tm_mday;

        if (year > currentYear ||
            (year == currentYear && month > currentMonth) ||
            (year == currentYear && month == currentMonth &&
             day > currentDay)) {
            return false;
        }
    }

    return true;
}

string readBackDate(string prompt, bool allowFuture = false) {
    string date;

    cout << "\nNOTICE: Date format must be MM/DD/YYYY.\n";
    cout << "Example: 11/27/2026\n";

    if (!allowFuture) {
        cout << "Future dates are not allowed for this field.\n";
    }

    while (true) {
        cout << prompt << " (0 = Back): ";
        getline(cin, date);

        if (date == "0") {
            return "0";
        }

        if (isValidDiscoveryDate(date, allowFuture)) {
            return date;
        }

        cout << "Invalid date! Please use MM/DD/YYYY "
             << "and enter a valid calendar date.";

        if (!allowFuture) {
            cout << " Future dates are not allowed.";
        }

        cout << "\n";
    }
}


// REGISTER NEW ARTIFACT

void registerArtifact() {

    if (artifactCount >= MAX_ARTIFACTS) {
        cout << "\nMaximum number of artifacts reached!" << endl;
        return;
    }

    if (siteCount == 0) {
        cout << "\nNo excavation sites registered yet." << endl;
        cout << "Please register an excavation site first." << endl;
        return;
    }

    Artifact newArtifact;

    int step = 0;
    int siteIndex = -1;

    cout << "\n===== REGISTER NEW ARTIFACT =====" << endl;
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Artifact menu.\n";

    cout << "\n===== AVAILABLE EXCAVATION SITES =====" << endl;
    viewSites();

    while (step < 6) {

        switch (step) {

            case 0:
                newArtifact.siteID =
                    readBackText("Enter Excavation Site ID:");

                if (newArtifact.siteID == "0") {
                    cout << "\nRegistration cancelled.\n";
                    return;
                }

                siteIndex = findSite(newArtifact.siteID);

                if (siteIndex == -1) {
                    cout << "\nInvalid Site ID! Please try again.\n";
                    viewSites();
                    continue;
                }

                cout << "\nExcavation Site: "
                     << sites[siteIndex].siteName << endl;

                step++;
                break;

            case 1:
                newArtifact.artifactName =
                    readValidatedName("Enter Artifact Name:");

                if (newArtifact.artifactName == "0") {
                    step--;
                } else {
                    step++;
                }
                break;

            case 2:
                newArtifact.discoveryDate =
                    readBackDate("Enter Discovery Date:");

                if (newArtifact.discoveryDate == "0") {
                    step--;
                } else {
                    step++;
                }
                break;

            case 3:
                newArtifact.discoverer =
                    readValidatedName("Enter Discoverer's Name:");

                if (newArtifact.discoverer == "0") {
                    step--;
                } else {
                    step++;
                }
                break;

            case 4:
                newArtifact.excavationGrid =
                    readBackText("Enter Excavation Grid or Area:");

                if (newArtifact.excavationGrid == "0") {
                    step--;
                } else {
                    step++;
                }
                break;

            case 5:
                newArtifact.discoveryDescription =
                    readBackText("Enter Discovery Description:");

                if (newArtifact.discoveryDescription == "0") {
                    step--;
                } else {
                    step++;
                }
                break;
        }
    }

    newArtifact.artifactID = nextArtifactID++;

    artifacts[artifactCount] = newArtifact;
    artifactCount++;

    saveArtifacts();

    cout << "\nArtifact successfully registered!" << endl;
    cout << "Assigned Artifact ID: "
         << newArtifact.artifactID << endl;
}

// VIEW ALL ARTIFACTS

void viewArtifacts() {

    if (artifactCount == 0) {
        cout << "\nNo artifacts registered yet." << endl;
        return;
    }

    cout << "\n===== REGISTERED ARTIFACTS =====" << endl;

    for (int i = 0; i < artifactCount; i++) {

        displayArtifact(i);

    }
}
// DISPLAY ARTIFACT INFORMATION

void displayArtifact(int index) {

    cout << "\n----------------------------------------" << endl;

    cout << "Artifact ID: " << artifacts[index].artifactID << endl;
    cout << "Artifact Name: " << artifacts[index].artifactName << endl;
    cout << "Excavation Site ID: " << artifacts[index].siteID << endl;

    int siteIndex = findSite(artifacts[index].siteID);

    if (siteIndex != -1) {
        cout << "Excavation Site: " << sites[siteIndex].siteName << endl;
    }

    cout << "Discovery Date: " << artifacts[index].discoveryDate << endl;
    cout << "Discoverer: " << artifacts[index].discoverer << endl;
    cout << "Excavation Grid: " << artifacts[index].excavationGrid << endl;
    cout << "Description: " << artifacts[index].discoveryDescription << endl;
    
    cout << "----------------------------------------" << endl;
}

// FIND ARTIFACT USING ID

int findArtifact(int id) {

    for (int i = 0; i < artifactCount; i++) {

        if (artifacts[i].artifactID == id) {
            return i;
        }
    }

    return -1;
}

// SEARCH ARTIFACT

void searchArtifact() {

    cout << "\n[NOTICE] Enter 0 to return to the Artifact menu.\n";

    int id = readBackInteger("\nEnter Artifact ID to Search:");

    if (id == 0) {
        cout << "\nReturning to Artifact menu...\n";
        return;
    }

    int index = findArtifact(id);

    if (index == -1) {
        cout << "\nArtifact not found!" << endl;
        return;
    }

    cout << "\n===== ARTIFACT RECORD FOUND =====" << endl;

    displayArtifact(index);
}
// UPDATE ARTIFACT INFORMATION

void updateArtifact() {

    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Artifact menu.\n";

    int id = readBackInteger("\nEnter Artifact ID to Update:");

    if (id == 0) {
        cout << "\nReturning to Artifact menu...\n";
        return;
    }

    int index = findArtifact(id);

    if (index == -1) {
        cout << "\nArtifact not found!" << endl;
        return;
    }

    Artifact updatedArtifact = artifacts[index];

    int step = 0;
    int siteIndex = -1;

    cout << "\n===== UPDATE ARTIFACT INFORMATION =====" << endl;
    cout << "\nCurrent Artifact Name: "
         << updatedArtifact.artifactName << endl;

    cout << "\n===== AVAILABLE EXCAVATION SITES =====" << endl;
    viewSites();

    while (step < 6) {

        switch (step) {

            case 0:
                updatedArtifact.siteID =
                    readBackText("Enter New Excavation Site ID:");

                if (updatedArtifact.siteID == "0") {
                    cout << "\nUpdate cancelled.\n";
                    return;
                }

                siteIndex = findSite(updatedArtifact.siteID);

                if (siteIndex == -1) {
                    cout << "\nInvalid Site ID! Please try again.\n";
                    viewSites();
                    continue;
                }

                step++;
                break;

            case 1:
                updatedArtifact.artifactName =
                    readValidatedName("Enter New Artifact Name:");

                if (updatedArtifact.artifactName == "0") {
                    step--;
                } else {
                    step++;
                }
                break;

            case 2:
                updatedArtifact.discoveryDate =
                    readBackDate("Enter New Discovery Date:");

                if (updatedArtifact.discoveryDate == "0") {
                    step--;
                } else {
                    step++;
                }
                break;

            case 3:
                updatedArtifact.discoverer =
                    readValidatedName("Enter New Discoverer's Name:");

                if (updatedArtifact.discoverer == "0") {
                    step--;
                } else {
                    step++;
                }
                break;

            case 4:
                updatedArtifact.excavationGrid =
                    readBackText("Enter New Excavation Grid or Area:");

                if (updatedArtifact.excavationGrid == "0") {
                    step--;
                } else {
                    step++;
                }
                break;

            case 5:
                updatedArtifact.discoveryDescription =
                    readBackText("Enter New Discovery Description:");

                if (updatedArtifact.discoveryDescription == "0") {
                    step--;
                } else {
                    step++;
                }
                break;
        }
    }

    artifacts[index] = updatedArtifact;

    saveArtifacts();

    cout << "\nArtifact information successfully updated!" << endl;
}

// DELETE ARTIFACT RECORD

void deleteArtifact() {

    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";

    while (true) {

        int id = readBackInteger("\nEnter Artifact ID to Delete:");

        if (id == 0) {
            cout << "\nReturning to Artifact menu...\n";
            return;
        }

        int index = findArtifact(id);

        if (index == -1) {
            cout << "\nArtifact not found!" << endl;
            return;
        }

        cout << "\nArtifact Name: "
             << artifacts[index].artifactName << endl;

        char confirmation = readBackConfirmation(
            "Are you sure you want to delete this artifact? (Y/N):"
        );

        if (confirmation == 'B') {
            continue;
        }

        if (confirmation == 'Y') {

            for (int i = index; i < artifactCount - 1; i++) {
                artifacts[i] = artifacts[i + 1];
            }

            artifactCount--;
            saveArtifacts();

            cout << "\nArtifact record successfully deleted!" << endl;

        } else {

            cout << "\nDeletion cancelled." << endl;
        }

        return;
    }
}

// ========================================
// ARTIFACT FILE HANDLING
// ========================================

// SAVE ARTIFACT RECORDS

void saveArtifacts() {

    ofstream file("artifacts.txt");

    if (!file.is_open()) {
        cout << "\nError: Unable to save artifact records.\n";
        return;
    }

    for (int i = 0; i < artifactCount; i++) {

        file << artifacts[i].artifactID << "|"
             << artifacts[i].siteID << "|"
             << artifacts[i].artifactName << "|"
             << artifacts[i].discoveryDate << "|"
             << artifacts[i].discoverer << "|"
             << artifacts[i].excavationGrid << "|"
             << artifacts[i].discoveryDescription << "\n";
    }

    file.close();
}


// LOAD ARTIFACT RECORDS

void loadArtifacts() {

    ifstream file("artifacts.txt");

    if (!file.is_open()) {
        return;
    }

    string line;

    artifactCount = 0;
    nextArtifactID = 1;

    while (getline(file, line) &&
           artifactCount < MAX_ARTIFACTS) {

        stringstream ss(line);
        Artifact loadedArtifact;

        string idText;

        getline(ss, idText, '|');

        try {
            loadedArtifact.artifactID = stoi(idText);
        }
        catch (...) {
            continue;
        }

        getline(ss, loadedArtifact.siteID, '|');
        getline(ss, loadedArtifact.artifactName, '|');
        getline(ss, loadedArtifact.discoveryDate, '|');
        getline(ss, loadedArtifact.discoverer, '|');
        getline(ss, loadedArtifact.excavationGrid, '|');
        getline(ss, loadedArtifact.discoveryDescription, '|');

        artifacts[artifactCount] = loadedArtifact;

        artifactCount++;

        if (loadedArtifact.artifactID >= nextArtifactID) {
            nextArtifactID = loadedArtifact.artifactID + 1;
        }
    }

    file.close();
}

// ARTIFACT CLASSIFICATION MENU

void classificationMenu() {

    int choice;

    do {

        printDynamicSection("ARTIFACT CLASSIFICATION", {
    "1. Classify Artifact",
    "2. View All Classifications",
    "3. Search Classification",
    "4. Update Classification",
    "5. Delete Classification",
    "6. Return to Main Menu"
});

                choice = readValidatedInteger("\nEnter your choice: ");

        

        switch (choice) {

            case 1:
                classifyArtifact();
                break;

            case 2:
                viewClassifications();
                break;

            case 3:
                searchClassification();
                break;

            case 4:
                updateClassification();
                break;

            case 5:
                deleteClassification();
                break;

            case 6:
                cout << "\nReturning to Main Menu..." << endl;
                break;

            default:
                cout << "\nInvalid choice!" << endl;
        }

    } while (choice != 6);
}

// CONVERT TEXT TO LOWERCASE

string toLowerCase(string text) {

    for (int i = 0; i < text.length(); i++) {
        text[i] = tolower(text[i]);
    }

    return text;
}


// SUGGEST ARTIFACT CLASSIFICATION

string suggestClassification(
    string artifactName,
    string material,
    string characteristics
) {

    artifactName = toLowerCase(artifactName);
    material = toLowerCase(material);
    characteristics = toLowerCase(characteristics);

    string information = artifactName + " " +
                         material + " " +
                         characteristics;

    // FOSSILS
    if (information.find("fossil") != string::npos ||
        information.find("fossilized") != string::npos) {

        return "Fossils";
    }

    // POTTERY
    else if (information.find("pottery") != string::npos ||
             information.find("ceramic") != string::npos ||
             information.find("clay") != string::npos ||
             information.find("pot fragment") != string::npos ||
             information.find("jar") != string::npos) {

        return "Pottery";
    }

    // JEWELRY
    else if (information.find("jewelry") != string::npos ||
             information.find("jewellery") != string::npos ||
             information.find("bead") != string::npos ||
             information.find("necklace") != string::npos ||
             information.find("ring") != string::npos ||
             information.find("pendant") != string::npos ||
             information.find("ornament") != string::npos) {

        return "Jewelry";
    }

    // TOOLS
    else if (information.find("tool") != string::npos ||
             information.find("blade") != string::npos ||
             information.find("axe") != string::npos ||
             information.find("scraper") != string::npos ||
             information.find("spearhead") != string::npos) {

        return "Tools";
    }

    // NO CLEAR MATCH
    else {

        return "No clear match";
    }
}


// CONFIRM ARTIFACT CLASSIFICATION

string confirmClassification(string suggested) {

    while (true) {
        cout << "\n===== SYSTEM CLASSIFICATION RESULT =====" << endl;

        if (suggested != "No clear match") {
            cout << "Suggested Category: " << suggested << endl;

            char confirmation = readBackConfirmation(
                "Confirm this classification? (Y/N): "
            );

            if (confirmation == 'B') {
                return "0";
            }

            if (confirmation == 'Y') {
                return suggested;
            }
        }
        else {
            cout << "The system could not identify a clear category." << endl;
        }

        cout << "\n===== SELECT CLASSIFICATION MANUALLY =====" << endl;

        for (int i = 0; i < 5; i++) {
            cout << i + 1 << ". " << classificationOptions[i][0] << endl;
        }

        int choice = readBackInteger(
            "\nEnter your preferred category: "
        );

        if (choice == 0) {
            return "0";
        }

        if (choice >= 1 && choice <= 5) {
            return classificationOptions[choice - 1][0];
        }

        cout << "\nInvalid selection! Please choose from 1 to 5.\n";
    }
}

// CLASSIFY ARTIFACT

void classifyArtifact() {

    if (artifactCount == 0) {
        cout << "\nNo registered artifacts available." << endl;
        return;
    }

    if (classificationCount >= MAX_CLASSIFICATIONS) {
        cout << "\nMaximum number of classifications reached!" << endl;
        return;
    }

    cout << "\n===== AUTOMATIC ARTIFACT CLASSIFICATION =====" << endl;
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Classification Menu.\n";

    int step = 0;
    int id = 0;
    int artifactIndex = -1;

    ArtifactClassification newClassification;

    while (step <= 4) {

        if (step == 0) {

            viewArtifacts();

            id = readBackInteger("\nEnter Artifact ID to Classify: ");

            if (id == 0) {
                return;
            }

            artifactIndex = findArtifact(id);

            if (artifactIndex == -1) {
                cout << "\nArtifact not found!" << endl;
                continue;
            }

            if (findClassification(id) != -1) {
                cout << "\nThis artifact already has a classification." << endl;
                cout << "Use Update Classification to modify it." << endl;
                continue;
            }

            newClassification = ArtifactClassification{};
            newClassification.artifactID = id;

            cout << "\nArtifact Name: "
                 << artifacts[artifactIndex].artifactName << endl;

            step++;
        }

        else if (step == 1) {

            newClassification.material =
                readBackText("\nEnter Artifact Material:");

            if (newClassification.material == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            newClassification.characteristics =
                readBackText("\nEnter Artifact Characteristics:");

            if (newClassification.characteristics == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            string suggested = suggestClassification(
                artifacts[artifactIndex].artifactName,
                newClassification.material,
                newClassification.characteristics
            );

            newClassification.category = confirmClassification(suggested);

            if (newClassification.category == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            newClassification.classificationNotes =
                readBackText("\nEnter Additional Classification Notes:");

            if (newClassification.classificationNotes == "0") {
                step--;
                continue;
            }

            classifications[classificationCount] = newClassification;
            classificationCount++;

            saveClassifications();

            cout << "\nArtifact successfully classified!" << endl;
            cout << "Artifact ID: " << id << endl;
            cout << "Artifact Name: "
                 << artifacts[artifactIndex].artifactName << endl;
            cout << "Final Category: "
                 << newClassification.category << endl;

            return;
        }
    }
}


// VIEW ALL CLASSIFICATIONS

void viewClassifications() {

    if (classificationCount == 0) {
        cout << "\nNo artifact classifications recorded yet." << endl;
        return;
    }

    cout << "\n===== ARTIFACT CLASSIFICATION RECORDS =====" << endl;

    for (int i = 0; i < classificationCount; i++) {

        displayClassification(i);

    }
}

// DISPLAY CLASSIFICATION INFORMATION

void displayClassification(int index) {

    cout << "\n----------------------------------------" << endl;

    cout << "Artifact ID: "
         << classifications[index].artifactID << endl;

    int artifactIndex = findArtifact(classifications[index].artifactID);

    if (artifactIndex != -1) {

        cout << "Artifact Name: "
             << artifacts[artifactIndex].artifactName << endl;
    }

    cout << "Category: "
         << classifications[index].category << endl;

    cout << "Material: "
         << classifications[index].material << endl;

    cout << "Characteristics: "
         << classifications[index].characteristics << endl;

    cout << "Classification Notes: "
         << classifications[index].classificationNotes << endl;

    cout << "----------------------------------------" << endl;
}

// FIND CLASSIFICATION USING ARTIFACT ID

int findClassification(int id) {

    for (int i = 0; i < classificationCount; i++) {

        if (classifications[i].artifactID == id) {
            return i;
        }
    }

    return -1;
}

// SEARCH CLASSIFICATION

void searchClassification() {

    cout << "\n[NOTICE] Type 0 to return to the Classification Menu.\n";

    int id = readBackInteger("\nEnter Artifact ID to Search: ");

    if (id == 0) {
        return;
    }

    int index = findClassification(id);

    if (index == -1) {
        cout << "\nClassification record not found!" << endl;
        return;
    }

    cout << "\n===== CLASSIFICATION RECORD FOUND =====" << endl;

    displayClassification(index);
}

// UPDATE CLASSIFICATION

void updateClassification() {

    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Classification Menu.\n";

    int step = 0;
    int id = 0;
    int index = -1;
    int artifactIndex = -1;

    ArtifactClassification updatedClassification;

    while (step <= 4) {

        if (step == 0) {

            id = readBackInteger("\nEnter Artifact ID to Update: ");

            if (id == 0) {
                return;
            }

            index = findClassification(id);

            if (index == -1) {
                cout << "\nClassification record not found!" << endl;
                continue;
            }

            artifactIndex = findArtifact(id);

            if (artifactIndex == -1) {
                cout << "\nAssociated artifact record not found!" << endl;
                return;
            }

            updatedClassification = classifications[index];

            cout << "\n===== UPDATE CLASSIFICATION =====" << endl;
            cout << "Artifact Name: "
                 << artifacts[artifactIndex].artifactName << endl;

            step++;
        }

        else if (step == 1) {

            updatedClassification.material =
                readBackText("\nEnter New Material:");

            if (updatedClassification.material == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            updatedClassification.characteristics =
                readBackText("\nEnter New Characteristics:");

            if (updatedClassification.characteristics == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            string suggested = suggestClassification(
                artifacts[artifactIndex].artifactName,
                updatedClassification.material,
                updatedClassification.characteristics
            );

            string newCategory = confirmClassification(suggested);

            if (newCategory == "0") {
                step--;
                continue;
            }

            updatedClassification.category = newCategory;

            step++;
        }

        else if (step == 4) {

            updatedClassification.classificationNotes =
                readBackText("\nEnter New Classification Notes:");

            if (updatedClassification.classificationNotes == "0") {
                step--;
                continue;
            }

            classifications[index] = updatedClassification;

            cout << "\nClassification successfully updated!" << endl;
            saveClassifications();

            return;
        }
    }
}

// DELETE CLASSIFICATION

void deleteClassification() {

    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Classification Menu.\n";

    while (true) {

        int id = readBackInteger(
            "\nEnter Artifact ID to Delete Classification: "
        );

        if (id == 0) {
            return;
        }

        int index = findClassification(id);

        if (index == -1) {
            cout << "\nClassification record not found!" << endl;
            continue;
        }

        char confirmation = readBackConfirmation(
            "\nAre you sure you want to delete this classification? (Y/N): "
        );

        if (confirmation == 'B') {
            continue;
        }

        if (confirmation == 'N') {
            cout << "\nDeletion cancelled." << endl;
            return;
        }

        for (int i = index; i < classificationCount - 1; i++) {
            classifications[i] = classifications[i + 1];
        }

        classificationCount--;
        saveClassifications();

        cout << "\nClassification successfully deleted!" << endl;

        return;
    }
}

// ========================================
// ARTIFACT CLASSIFICATION FILE HANDLING
// ========================================

// SAVE CLASSIFICATION RECORDS

void saveClassifications() {

    ofstream file("classifications.txt");

    if (!file.is_open()) {
        cout << "\nError: Unable to save classification records.\n";
        return;
    }

    for (int i = 0; i < classificationCount; i++) {

        file << classifications[i].artifactID << "|"
             << classifications[i].category << "|"
             << classifications[i].material << "|"
             << classifications[i].characteristics << "|"
             << classifications[i].classificationNotes << "\n";
    }

    file.close();
}


// LOAD CLASSIFICATION RECORDS

void loadClassifications() {

    ifstream file("classifications.txt");

    if (!file.is_open()) {
        return;
    }

    string line;

    classificationCount = 0;

    while (getline(file, line) &&
           classificationCount < MAX_CLASSIFICATIONS) {

        stringstream ss(line);
        ArtifactClassification loadedClassification;

        string idText;

        getline(ss, idText, '|');

        try {
            loadedClassification.artifactID = stoi(idText);
        }
        catch (...) {
            continue;
        }

        getline(ss, loadedClassification.category, '|');
        getline(ss, loadedClassification.material, '|');
        getline(ss, loadedClassification.characteristics, '|');
        getline(ss, loadedClassification.classificationNotes);

        classifications[classificationCount] = loadedClassification;

        classificationCount++;
    }

    file.close();
}



// AGE ESTIMATION AND HISTORICAL PERIOD MENU

void ageEstimationMenu() {

    int choice;

    do {

        printDynamicSection("AGE ESTIMATION AND HISTORICAL PERIOD", {
    "1. Estimate Artifact Age",
    "2. View All Age Estimates",
    "3. Search Age Estimate",
    "4. Update Age Estimate",
    "5. Delete Age Estimate",
    "6. Return to Main Menu"
});

                choice = readValidatedInteger("\nEnter your choice: ");

        

        switch (choice) {

            case 1:
                estimateArtifactAge();
                break;

            case 2:
                viewAgeEstimates();
                break;

            case 3:
                searchAgeEstimate();
                break;

            case 4:
                updateAgeEstimate();
                break;

            case 5:
                deleteAgeEstimate();
                break;

            case 6:
                cout << "\nReturning to Main Menu..." << endl;
                break;

            default:
                cout << "\nInvalid choice!" << endl;
        }

    } while (choice != 6);
}

// CALCULATE ARTIFACT AGE RANGE

void calculateAgeRange(
    int periodChoice,
    int &minimumAge,
    int &maximumAge
) {

    int startingYear = historicalPeriods[periodChoice - 1].startingYear;
    int endingYear = historicalPeriods[periodChoice - 1].endingYear;

    minimumAge = CURRENT_YEAR - endingYear;

    if (startingYear == 0) {

        // PRECOLONIAL PERIOD HAS NO DEFINED OLDEST YEAR
        maximumAge = 0;

    } else {

        maximumAge = CURRENT_YEAR - startingYear;
    }
}

// ESTIMATE ARTIFACT AGE

void estimateArtifactAge() {

    if (artifactCount == 0) {
        cout << "\nNo registered artifacts available." << endl;
        cout << "Please register an artifact first." << endl;
        return;
    }

    if (ageCount >= MAX_AGE_RECORDS) {
        cout << "\nMaximum number of age records reached!" << endl;
        return;
    }

    cout << "\n===== ARTIFACT AGE ESTIMATION =====" << endl;
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Age Estimation Menu.\n";

    int step = 0;
    int id = 0;
    int artifactIndex = -1;
    int periodChoice = 0;

    AgeEstimation newRecord{};

    while (step <= 3) {

        if (step == 0) {

            viewArtifacts();

            id = readBackInteger("\nEnter Artifact ID:");

            if (id == 0) {
                return;
            }

            artifactIndex = findArtifact(id);

            if (artifactIndex == -1) {
                cout << "\nArtifact not found!" << endl;
                continue;
            }

            if (findAgeEstimate(id) != -1) {
                cout << "\nAn age estimation record already exists for this artifact." << endl;
                cout << "Use Update Age Estimate to modify it." << endl;
                continue;
            }

            newRecord = AgeEstimation{};
            newRecord.artifactID = id;

            cout << "\nArtifact Name: "
                 << artifacts[artifactIndex].artifactName << endl;

            step++;
        }

        else if (step == 1) {

            cout << "\n===== HISTORICAL PERIOD REFERENCES =====" << endl;

            for (int i = 0; i < 5; i++) {

                cout << "\n" << i + 1 << ". "
                     << historicalPeriods[i].periodName << endl;

                if (historicalPeriods[i].startingYear == 0) {
                    cout << "   Before "
                         << historicalPeriods[i].endingYear << endl;
                }
                else {
                    cout << "   "
                         << historicalPeriods[i].startingYear
                         << " - "
                         << historicalPeriods[i].endingYear << endl;
                }
            }

            periodChoice = readBackInteger(
                "\nSelect Historical Period Reference:"
            );

            if (periodChoice == 0) {
                step--;
                continue;
            }

            if (periodChoice < 1 || periodChoice > 5) {
                cout << "\nInvalid selection! Please choose from 1 to 5." << endl;
                continue;
            }

            newRecord.historicalPeriod =
                historicalPeriods[periodChoice - 1].periodName;

            newRecord.startingYear =
                historicalPeriods[periodChoice - 1].startingYear;

            newRecord.endingYear =
                historicalPeriods[periodChoice - 1].endingYear;

            calculateAgeRange(
                periodChoice,
                newRecord.minimumAge,
                newRecord.maximumAge
            );

            step++;
        }

        else if (step == 2) {

            newRecord.referenceBasis =
                readBackText("\nEnter Historical Reference or Evidence Basis:");

            if (newRecord.referenceBasis == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            newRecord.estimationNotes =
                readBackText("\nEnter Additional Estimation Notes:");

            if (newRecord.estimationNotes == "0") {
                step--;
                continue;
            }

            ageRecords[ageCount] = newRecord;
            ageCount++;

            cout << "\n===== AGE ESTIMATION RESULT =====" << endl;

            displayAgeEstimate(ageCount - 1);

            cout << "\nAge estimation record successfully saved!" << endl;

            return;
        }
    }
}


// DISPLAY AGE ESTIMATION RECORD

void displayAgeEstimate(int index) {

    cout << "\n----------------------------------------" << endl;

    cout << "Artifact ID: "
         << ageRecords[index].artifactID << endl;

    int artifactIndex = findArtifact(ageRecords[index].artifactID);

    if (artifactIndex != -1) {
        cout << "Artifact Name: "
             << artifacts[artifactIndex].artifactName << endl;
    }

    cout << "Historical Period: "
         << ageRecords[index].historicalPeriod << endl;

    cout << "Possible Age Range: ";

    if (ageRecords[index].maximumAge == 0) {

        cout << "At least "
             << ageRecords[index].minimumAge
             << " years old" << endl;

    } else {

        cout << ageRecords[index].minimumAge
             << " - "
             << ageRecords[index].maximumAge
             << " years old" << endl;
    }

    cout << "Reference Years: ";

    if (ageRecords[index].startingYear == 0) {

        cout << "Before "
             << ageRecords[index].endingYear << endl;

    } else {

        cout << ageRecords[index].startingYear
             << " - "
             << ageRecords[index].endingYear << endl;
    }

    cout << "Historical Reference or Evidence Basis: "
         << ageRecords[index].referenceBasis << endl;

    cout << "Estimation Notes: "
         << ageRecords[index].estimationNotes << endl;

    cout << "Estimation Type: Preliminary Reference" << endl;

    cout << "----------------------------------------" << endl;
}

// FIND AGE ESTIMATION USING ARTIFACT ID

int findAgeEstimate(int id) {

    for (int i = 0; i < ageCount; i++) {

        if (ageRecords[i].artifactID == id) {
            return i;
        }
    }

    return -1;
}

// VIEW ALL AGE ESTIMATES

void viewAgeEstimates() {

    if (ageCount == 0) {
        cout << "\nNo age estimation records available." << endl;
        return;
    }

    cout << "\n===== ALL ARTIFACT AGE ESTIMATES =====" << endl;

    for (int i = 0; i < ageCount; i++) {

        displayAgeEstimate(i);
    }
}

// SEARCH AGE ESTIMATE

void searchAgeEstimate() {

    cout << "\n[NOTICE] Type 0 to return to the Age Estimation Menu.\n";

    int id = readBackInteger("\nEnter Artifact ID to Search:");

    if (id == 0) {
        return;
    }

    int index = findAgeEstimate(id);

    if (index == -1) {
        cout << "\nAge estimation record not found!" << endl;
        return;
    }

    cout << "\n===== AGE ESTIMATION RECORD FOUND =====" << endl;

    displayAgeEstimate(index);
}

// UPDATE AGE ESTIMATION

void updateAgeEstimate() {

    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Age Estimation Menu.\n";

    int step = 0;
    int id = 0;
    int index = -1;
    int periodChoice = 0;

    AgeEstimation updatedRecord{};

    while (step <= 3) {

        if (step == 0) {

            id = readBackInteger("\nEnter Artifact ID to Update:");

            if (id == 0) {
                return;
            }

            index = findAgeEstimate(id);

            if (index == -1) {
                cout << "\nAge estimation record not found!" << endl;
                continue;
            }

            updatedRecord = ageRecords[index];

            step++;
        }

        else if (step == 1) {

            cout << "\n===== HISTORICAL PERIOD REFERENCES =====" << endl;

            for (int i = 0; i < 5; i++) {
                cout << i + 1 << ". "
                     << historicalPeriods[i].periodName << endl;
            }

            periodChoice = readBackInteger(
                "\nSelect New Historical Period:"
            );

            if (periodChoice == 0) {
                step--;
                continue;
            }

            if (periodChoice < 1 || periodChoice > 5) {
                cout << "\nInvalid selection! Please choose from 1 to 5." << endl;
                continue;
            }

            updatedRecord.historicalPeriod =
                historicalPeriods[periodChoice - 1].periodName;

            updatedRecord.startingYear =
                historicalPeriods[periodChoice - 1].startingYear;

            updatedRecord.endingYear =
                historicalPeriods[periodChoice - 1].endingYear;

            calculateAgeRange(
                periodChoice,
                updatedRecord.minimumAge,
                updatedRecord.maximumAge
            );

            step++;
        }

        else if (step == 2) {

            updatedRecord.referenceBasis =
                readBackText("\nEnter New Historical Reference or Evidence Basis:");

            if (updatedRecord.referenceBasis == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            updatedRecord.estimationNotes =
                readBackText("\nEnter New Estimation Notes:");

            if (updatedRecord.estimationNotes == "0") {
                step--;
                continue;
            }

            ageRecords[index] = updatedRecord;

            cout << "\nAge estimation successfully updated!" << endl;

            displayAgeEstimate(index);

            return;
        }
    }
}

// DELETE AGE ESTIMATION RECORD

void deleteAgeEstimate() {

    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Age Estimation Menu.\n";

    while (true) {

        int id = readBackInteger("\nEnter Artifact ID to Delete:");

        if (id == 0) {
            return;
        }

        int index = findAgeEstimate(id);

        if (index == -1) {
            cout << "\nAge estimation record not found!" << endl;
            continue;
        }

        char confirmation = readBackConfirmation(
            "\nAre you sure you want to delete this age estimation? (Y/N): "
        );

        if (confirmation == 'B') {
            continue;
        }

        if (confirmation == 'N') {
            cout << "\nDeletion cancelled." << endl;
            return;
        }

        for (int i = index; i < ageCount - 1; i++) {
            ageRecords[i] = ageRecords[i + 1];
        }

        ageCount--;

        cout << "\nAge estimation record successfully deleted!" << endl;

        return;
    }
}

// EXCAVATION TEAM MENU

void ExcavationTeamManagement() {

    int choice;

    do {

        printDynamicSection("EXCAVATION TEAM MANAGEMENT", {
            "[1] Register Team Member",
            "[2] View Team Members",
            "[3] Search Team Member",
            "[4] Update Team Member",
            "[5] Delete Team Member",
            "[6] Return to User Menu"
        });

        choice = readValidatedInteger("\nEnter your choice: ");

        switch (choice) {

            case 1:
                registerTeamMember();
                break;

            case 2:
                viewTeamMembers();
                break;

            case 3:
                searchTeamMember();
                break;

            case 4:
                updateTeamMember();
                break;

            case 5:
                deleteTeamMember();
                break;

            case 6:
                cout << "Returning to User Menu...\n";
                break;

            default:
                cout << "Invalid Choice. Please Try Again.\n";
        }

    } while (choice != 6);
}

void registerTeamMember() {

    ExcavationTeam member{};

    cout << "\n===== REGISTER TEAM MEMBER =====" << endl;
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Team Management Menu.\n";

    int step = 0;

    while (step <= 3) {

        if (step == 0) {

            member.memberName =
                readValidatedName("Enter Member Name:");

            if (member.memberName == "0") {
                return;
            }

            step++;
        }

        else if (step == 1) {

            member.contactInformation =
                readBackDigits("Enter Contact Information:");

            if (member.contactInformation == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            member.assignedRole =
                readBackWords("Enter Assigned Role:");

            if (member.assignedRole == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            cout << "\n===== AVAILABLE EXCAVATION SITES =====" << endl;
            viewSites();

            member.siteID =
                readBackText("\nEnter Excavation Site ID:");

            if (member.siteID == "0") {
                step--;
                continue;
            }

            if (findSite(member.siteID) == -1) {
                cout << "\nInvalid Site ID! Please enter an existing site ID.\n";
                continue;
            }

            member.teamMemberID = string("TM") +
                (nextTeamID < 10 ? "00" :
                nextTeamID < 100 ? "0" : "") +
                to_string(nextTeamID);

            nextTeamID++;

            excavationTeam.push_back(member);

            cout << "\nTeam Member Successfully Registered!\n";
            cout << "Team Member ID: " << member.teamMemberID << endl;

            return;
        }
    }
}

void viewTeamMembers() {

    cout << "\n===== EXCAVATION TEAM RECORDS =====\n";

    if (excavationTeam.empty()) {
        cout << "No team members recorded.\n";
        return;
    }

    for (int i = 0; i < excavationTeam.size(); i++) {

        cout << "\nTeam Member ID: "
             << excavationTeam[i].teamMemberID;

        cout << "\nMember Name: "
             << excavationTeam[i].memberName;

        cout << "\nContact Information: "
             << excavationTeam[i].contactInformation;

        cout << "\nAssigned Role: "
             << excavationTeam[i].assignedRole;

        cout << "\nExcavation Site ID: "
             << excavationTeam[i].siteID;

        cout << "\n----------------------------------\n";
    }
}

int findExcavationTeamMember(string id) {

    for (int i = 0; i < excavationTeam.size(); i++) {

        if (excavationTeam[i].teamMemberID == id) {
            return i;
        }
    }

    return -1;
}

void searchTeamMember() {

    cout << "\n[NOTICE] Type 0 to return to the Team Management Menu.\n";

    string id = readBackText("\nEnter Team Member ID to Search:");

    if (id == "0") {
        return;
    }

    int index = findExcavationTeamMember(id);

    if (index == -1) {
        cout << "\nTeam Member Not Found.\n";
        return;
    }

    cout << "\n===== TEAM MEMBER RECORD FOUND =====" << endl;

    cout << "\nTeam Member ID: "
         << excavationTeam[index].teamMemberID;

    cout << "\nMember Name: "
         << excavationTeam[index].memberName;

    cout << "\nContact Information: "
         << excavationTeam[index].contactInformation;

    cout << "\nAssigned Role: "
         << excavationTeam[index].assignedRole;

    cout << "\nExcavation Site ID: "
         << excavationTeam[index].siteID;

    cout << "\n----------------------------------\n";
}

//UPDATE TEAM MEMBERS
void updateTeamMember() {

    cout << "\n===== UPDATE TEAM MEMBER =====" << endl;
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Team Management Menu.\n";

    int step = 0;
    int index = -1;

    string id;
    ExcavationTeam updatedMember{};

    while (step <= 4) {

        if (step == 0) {

            id = readBackText("\nEnter Team Member ID to Update:");

            if (id == "0") {
                return;
            }

            index = findExcavationTeamMember(id);

            if (index == -1) {
                cout << "\nTeam Member Not Found.\n";
                continue;
            }

            updatedMember = excavationTeam[index];

            step++;
        }

        else if (step == 1) {

            updatedMember.memberName =
                readValidatedName("Enter New Member Name:");

            if (updatedMember.memberName == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            updatedMember.contactInformation =
                readBackDigits("Enter New Contact Information:");

            if (updatedMember.contactInformation == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            updatedMember.assignedRole =
                readBackWords("Enter New Assigned Role:");

            if (updatedMember.assignedRole == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            cout << "\n===== AVAILABLE EXCAVATION SITES =====" << endl;
            viewSites();

            updatedMember.siteID =
                readBackText("\nEnter New Excavation Site ID:");

            if (updatedMember.siteID == "0") {
                step--;
                continue;
            }

            if (findSite(updatedMember.siteID) == -1) {
                cout << "\nInvalid Site ID! Please enter an existing site ID.\n";
                continue;
            }

            excavationTeam[index] = updatedMember;

            cout << "\nTeam Member Record Successfully Updated!\n";

            return;
        }
    }
}

//DELETE TEAM MEMBERS
void deleteTeamMember() {

    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Team Management Menu.\n";

    while (true) {

        string id = readBackText("\nEnter Team Member ID to Delete:");

        if (id == "0") {
            return;
        }

        int index = findExcavationTeamMember(id);

        if (index == -1) {
            cout << "\nTeam Member Not Found.\n";
            continue;
        }

        char confirmation = readBackConfirmation(
            "\nAre you sure you want to delete this team member? (Y/N): "
        );

        if (confirmation == 'B') {
            continue;
        }

        if (confirmation == 'N') {
            cout << "\nDeletion cancelled.\n";
            return;
        }

        excavationTeam.erase(excavationTeam.begin() + index);

        cout << "\nTeam Member Record Successfully Deleted!\n";

        return;
    }
}


// PRESERVATION MANAGEMENT MENU

void preservationMenu() {

    int choice;

    do {

        printDynamicSection("PRESERVATION MANAGEMENT", {
    "1. Add Preservation Record",
    "2. View All Preservation Records",
    "3. Search Preservation Record",
    "4. Update Preservation Record",
    "5. Delete Preservation Record",
    "6. Return to Main Menu"
});

                choice = readValidatedInteger("\nEnter your choice: ");
        

        switch (choice) {

            case 1:
                addPreservationRecord();
                break;

            case 2:
                viewPreservationRecords();
                break;

            case 3:
                searchPreservationRecord();
                break;

            case 4:
                updatePreservationRecord();
                break;

            case 5:
                deletePreservationRecord();
                break;

            case 6:
                cout << "\nReturning to Main Menu..." << endl;
                break;

            default:
                cout << "\nInvalid choice!" << endl;
        }

    } while (choice != 6);
}

// ADD PRESERVATION RECORD

void addPreservationRecord() {

    if (artifactCount == 0) {
        cout << "\nNo registered artifacts available." << endl;
        cout << "Please register an artifact first." << endl;
        return;
    }

    if (preservationCount >= MAX_PRESERVATION) {
        cout << "\nMaximum number of preservation records reached!" << endl;
        return;
    }

    PreservationRecord newRecord{};

    cout << "\n===== ADD PRESERVATION RECORD =====" << endl;
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Preservation Management Menu.\n";

    int step = 0;

    while (step <= 6) {

        if (step == 0) {

            cout << "\n===== REGISTERED ARTIFACTS =====" << endl;
            viewArtifacts();

            int artifactID = readBackInteger("\nEnter Artifact ID:");

            if (artifactID == 0) {
                return;
            }

            int artifactIndex = findArtifact(artifactID);

            if (artifactIndex == -1) {
                cout << "\nArtifact not found! Please try again.\n";
                continue;
            }

            newRecord.artifactID = artifactID;
            newRecord.preservationID = nextPreservationID;

            cout << "\nArtifact Name: "
                 << artifacts[artifactIndex].artifactName << endl;

            step++;
        }

        else if (step == 1) {

            newRecord.preservationActivity =
                readBackText("\nEnter Preservation Activity:");

            if (newRecord.preservationActivity == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            newRecord.preservationMethod =
                readBackText("\nEnter Preservation Method:");

            if (newRecord.preservationMethod == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            newRecord.responsiblePerson =
                readValidatedName("\nEnter Responsible Person:");

            if (newRecord.responsiblePerson == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            newRecord.preservationDate =
                readBackDate("\nEnter Preservation Date:");

            if (newRecord.preservationDate == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 5) {

            newRecord.nextMonitoringDate =
                readBackDate("\nEnter Next Monitoring Date:", true);

            if (newRecord.nextMonitoringDate == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 6) {

            cout << "\n===== PRESERVATION STATUS =====" << endl;
            cout << "1. Planned" << endl;
            cout << "2. Ongoing" << endl;
            cout << "3. Completed" << endl;

            int statusChoice =
                readBackInteger("\nSelect Preservation Status:");

            if (statusChoice == 0) {
                step--;
                continue;
            }

            if (statusChoice < 1 || statusChoice > 3) {
                cout << "\nInvalid status selection! Choose from 1 to 3.\n";
                continue;
            }

            if (statusChoice == 1) {
                newRecord.preservationStatus = "Planned";
            }
            else if (statusChoice == 2) {
                newRecord.preservationStatus = "Ongoing";
            }
            else {
                newRecord.preservationStatus = "Completed";
            }

            preservationRecords[preservationCount] = newRecord;

            preservationCount++;
            nextPreservationID++;

            cout << "\nPreservation record successfully added!" << endl;
            cout << "Preservation ID: "
                 << newRecord.preservationID << endl;
            cout << "Artifact ID: "
                 << newRecord.artifactID << endl;

            return;
        }
    }
}

// DISPLAY PRESERVATION RECORD

void displayPreservationRecord(int index) {

    cout << "\n----------------------------------------" << endl;

    cout << "Preservation ID: "
         << preservationRecords[index].preservationID << endl;

    cout << "Artifact ID: "
         << preservationRecords[index].artifactID << endl;

    int artifactIndex = findArtifact(
        preservationRecords[index].artifactID
    );

    if (artifactIndex != -1) {

        cout << "Artifact Name: "
             << artifacts[artifactIndex].artifactName << endl;
    }

    cout << "Preservation Activity: "
         << preservationRecords[index].preservationActivity << endl;

    cout << "Preservation Method: "
         << preservationRecords[index].preservationMethod << endl;

    cout << "Responsible Person: "
         << preservationRecords[index].responsiblePerson << endl;

    cout << "Preservation Date: "
         << preservationRecords[index].preservationDate << endl;

    cout << "Next Monitoring Date: "
         << preservationRecords[index].nextMonitoringDate << endl;

    cout << "Preservation Status: "
         << preservationRecords[index].preservationStatus << endl;

    cout << "----------------------------------------" << endl;
}

// VIEW ALL PRESERVATION RECORDS

void viewPreservationRecords() {

    if (preservationCount == 0) {

        cout << "\nNo preservation records available." << endl;
        return;
    }

    cout << "\n===== ALL PRESERVATION RECORDS =====" << endl;

    for (int i = 0; i < preservationCount; i++) {

        displayPreservationRecord(i);
    }
}


// FIND PRESERVATION RECORD

int findPreservationRecord(int id) {

    for (int i = 0; i < preservationCount; i++) {

        if (preservationRecords[i].preservationID == id) {

            return i;
        }
    }

    return -1;
}


// SEARCH PRESERVATION RECORD

void searchPreservationRecord() {

    cout << "\n[NOTICE] Type 0 to return to the Preservation Management Menu.\n";

    int id = readBackInteger("\nEnter Preservation ID to Search:");

    if (id == 0) {
        return;
    }

    int index = findPreservationRecord(id);

    if (index == -1) {
        cout << "\nPreservation record not found!" << endl;
        return;
    }

    cout << "\n===== PRESERVATION RECORD FOUND =====" << endl;

    displayPreservationRecord(index);
}

// UPDATE PRESERVATION RECORD

void updatePreservationRecord() {

    cout << "\n===== UPDATE PRESERVATION RECORD =====" << endl;
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Preservation Management Menu.\n";

    int step = 0;
    int index = -1;

    int id;
    PreservationRecord updatedRecord{};

    while (step <= 6) {

        if (step == 0) {

            id = readBackInteger("\nEnter Preservation ID to Update:");

            if (id == 0) {
                return;
            }

            index = findPreservationRecord(id);

            if (index == -1) {
                cout << "\nPreservation record not found! Please try again.\n";
                continue;
            }

            updatedRecord = preservationRecords[index];

            step++;
        }

        else if (step == 1) {

            updatedRecord.preservationActivity =
                readBackText("\nEnter New Preservation Activity:");

            if (updatedRecord.preservationActivity == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            updatedRecord.preservationMethod =
                readBackText("\nEnter New Preservation Method:");

            if (updatedRecord.preservationMethod == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            updatedRecord.responsiblePerson =
                readValidatedName("\nEnter New Responsible Person:");

            if (updatedRecord.responsiblePerson == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            updatedRecord.preservationDate =
                readBackDate("\nEnter New Preservation Date:");

            if (updatedRecord.preservationDate == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 5) {

            updatedRecord.nextMonitoringDate =
                readBackDate("\nEnter New Monitoring Date:", true);

            if (updatedRecord.nextMonitoringDate == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 6) {

            cout << "\n===== PRESERVATION STATUS =====" << endl;
            cout << "1. Planned" << endl;
            cout << "2. Ongoing" << endl;
            cout << "3. Completed" << endl;

            int statusChoice =
                readBackInteger("\nSelect New Status:");

            if (statusChoice == 0) {
                step--;
                continue;
            }

            if (statusChoice < 1 || statusChoice > 3) {
                cout << "\nInvalid status selection! Choose from 1 to 3.\n";
                continue;
            }

            if (statusChoice == 1) {
                updatedRecord.preservationStatus = "Planned";
            }
            else if (statusChoice == 2) {
                updatedRecord.preservationStatus = "Ongoing";
            }
            else {
                updatedRecord.preservationStatus = "Completed";
            }

            preservationRecords[index] = updatedRecord;

            cout << "\nPreservation record successfully updated!" << endl;

            displayPreservationRecord(index);

            return;
        }
    }
}


// DELETE PRESERVATION RECORD

void deletePreservationRecord() {

    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Preservation Management Menu.\n";

    while (true) {

        int id = readBackInteger("\nEnter Preservation ID to Delete:");

        if (id == 0) {
            return;
        }

        int index = findPreservationRecord(id);

        if (index == -1) {
            cout << "\nPreservation record not found! Please try again.\n";
            continue;
        }

        char confirmation = readBackConfirmation(
            "\nAre you sure you want to delete this record? (Y/N): "
        );

        if (confirmation == 'B') {
            continue;
        }

        if (confirmation == 'N') {
            cout << "\nDeletion cancelled." << endl;
            return;
        }

        for (int i = index; i < preservationCount - 1; i++) {
            preservationRecords[i] = preservationRecords[i + 1];
        }

        preservationCount--;

        cout << "\nPreservation record successfully deleted!" << endl;

        return;
    }
}

// RESTORATION AND MUSEUM MANAGEMENT MENU

void restorationMuseumMenu() {

    int choice;

    do {

        printDynamicSection("RESTORATION AND MUSEUM MANAGEMENT", {
    "FACILITY AND MUSEUM RECORDS",
    "1. Register Facility or Museum",
    "2. View All Facilities and Museums",
    "3. Search Facility or Museum",
    "4. Update Facility Information",
    "5. Delete Facility Record",
            
    "ARTIFACT TRANSFERS",
    "6. Record Artifact Transfer",
    "7. View All Artifact Transfers",
    "8. Search Artifact Transfer",
    "9. Return to Admin Menu"
});

                choice = readValidatedInteger("\nEnter your choice: ");
        

        switch (choice) {

            case 1:
                registerFacility();
                break;

            case 2:
                viewFacilities();
                break;

            case 3:
                searchFacility();
                break;

            case 4:
                updateFacility();
                break;

            case 5:
                deleteFacility();
                break;

            case 6:
                recordArtifactTransfer();
                break;

            case 7:
                viewArtifactTransfers();
                break;

            case 8:
                searchArtifactTransfer();
                break;

            case 9:
                cout << "\nReturning to Main Menu..." << endl;
                break;

            default:
                cout << "\nInvalid choice!" << endl;
        }

    } while (choice != 9);
}

// REGISTER FACILITY OR MUSEUM

void registerFacility() {

    if (facilityCount >= MAX_FACILITIES) {
        cout << "\nMaximum number of facility records reached!" << endl;
        return;
    }

    HeritageFacility newFacility{};

    cout << "\n===== REGISTER FACILITY OR MUSEUM =====" << endl;
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Restoration and Museum Menu.\n";

    int step = 0;

    while (step <= 5) {

        if (step == 0) {

            cout << "\n1. Restoration Facility" << endl;
            cout << "2. Museum" << endl;

            int typeChoice =
                readBackInteger("\nSelect Institution Type:");

            if (typeChoice == 0) {
                return;
            }

            if (typeChoice < 1 || typeChoice > 2) {
                cout << "\nInvalid selection! Choose 1 or 2.\n";
                continue;
            }

            if (typeChoice == 1) {
                newFacility.facilityType = "Restoration Facility";
            }
            else {
                newFacility.facilityType = "Museum";
            }

            step++;
        }

        else if (step == 1) {

            newFacility.facilityName =
                readBackText("\nEnter Institution Name:");

            if (newFacility.facilityName == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            newFacility.location =
                readBackText("\nEnter Location:");

            if (newFacility.location == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            newFacility.contactPerson =
                readValidatedName("\nEnter Contact Person:");

            if (newFacility.contactPerson == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            newFacility.contactNumber =
                readBackDigits("\nEnter Contact Number:");

            if (newFacility.contactNumber == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 5) {

            newFacility.services =
                readBackText("\nEnter Services or Facilities Offered:");

            if (newFacility.services == "0") {
                step--;
                continue;
            }

            newFacility.facilityID = nextFacilityID;

            facilities[facilityCount] = newFacility;

            facilityCount++;
            nextFacilityID++;

            cout << "\nInstitution successfully registered!" << endl;
            cout << "Facility ID: " << newFacility.facilityID << endl;
            cout << "Institution Name: " << newFacility.facilityName << endl;
            cout << "Institution Type: " << newFacility.facilityType << endl;

            return;
        }
    }
}

// DISPLAY FACILITY OR MUSEUM

void displayFacility(int index) {

    cout << "\n----------------------------------------" << endl;

    cout << "Facility ID: "
         << facilities[index].facilityID << endl;

    cout << "Institution Name: "
         << facilities[index].facilityName << endl;

    cout << "Institution Type: "
         << facilities[index].facilityType << endl;

    cout << "Location: "
         << facilities[index].location << endl;

    cout << "Contact Person: "
         << facilities[index].contactPerson << endl;

    cout << "Contact Number: "
         << facilities[index].contactNumber << endl;

    cout << "Services Offered: "
         << facilities[index].services << endl;

    cout << "----------------------------------------" << endl;
}

// VIEW ALL FACILITIES AND MUSEUMS

void viewFacilities() {

    if (facilityCount == 0) {

        cout << "\nNo registered facilities or museums available." << endl;
        return;
    }

    cout << "\n===== REGISTERED FACILITIES AND MUSEUMS =====" << endl;

    for (int i = 0; i < facilityCount; i++) {

        displayFacility(i);
    }
}


// FIND FACILITY USING FACILITY ID

int findFacility(int id) {

    for (int i = 0; i < facilityCount; i++) {

        if (facilities[i].facilityID == id) {

            return i;
        }
    }

    return -1;
}

// SEARCH FACILITY OR MUSEUM

void searchFacility() {

    cout << "\n[NOTICE] Type 0 to return to the Restoration and Museum Menu.\n";

    int id = readBackInteger("\nEnter Facility ID to Search:");

    if (id == 0) {
        return;
    }

    int index = findFacility(id);

    if (index == -1) {
        cout << "\nFacility record not found!" << endl;
        return;
    }

    cout << "\n===== FACILITY RECORD FOUND =====" << endl;

    displayFacility(index);
}

// UPDATE FACILITY INFORMATION

void updateFacility() {

    cout << "\n===== UPDATE FACILITY INFORMATION =====" << endl;
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Restoration and Museum Menu.\n";

    int step = 0;
    int index = -1;
    int id;

    HeritageFacility updatedFacility{};

    while (step <= 5) {

        if (step == 0) {

            id = readBackInteger("\nEnter Facility ID to Update:");

            if (id == 0) {
                return;
            }

            index = findFacility(id);

            if (index == -1) {
                cout << "\nFacility record not found! Please try again.\n";
                continue;
            }

            updatedFacility = facilities[index];

            step++;
        }

        else if (step == 1) {

            updatedFacility.facilityName =
                readBackText("\nEnter New Institution Name:");

            if (updatedFacility.facilityName == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            updatedFacility.location =
                readBackText("\nEnter New Location:");

            if (updatedFacility.location == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            updatedFacility.contactPerson =
                readValidatedName("\nEnter New Contact Person:");

            if (updatedFacility.contactPerson == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            updatedFacility.contactNumber =
                readBackDigits("\nEnter New Contact Number:");

            if (updatedFacility.contactNumber == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 5) {

            updatedFacility.services =
                readBackText("\nEnter New Services Offered:");

            if (updatedFacility.services == "0") {
                step--;
                continue;
            }

            facilities[index] = updatedFacility;

            cout << "\nFacility information successfully updated!" << endl;

            displayFacility(index);

            return;
        }
    }
}

// DELETE FACILITY RECORD

void deleteFacility() {

    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Restoration and Museum Menu.\n";

    while (true) {

        int id = readBackInteger("\nEnter Facility ID to Delete:");

        if (id == 0) {
            return;
        }

        int index = findFacility(id);

        if (index == -1) {
            cout << "\nFacility record not found! Please try again.\n";
            continue;
        }

        bool linkedToTransfer = false;

        for (int i = 0; i < transferCount; i++) {

            if (transfers[i].facilityID == id) {
                linkedToTransfer = true;
                break;
            }
        }

        if (linkedToTransfer) {
            cout << "\nCannot delete this facility." << endl;
            cout << "It is linked to an artifact transfer record." << endl;
            return;
        }

        char confirmation = readBackConfirmation(
            "\nAre you sure you want to delete this facility? (Y/N): "
        );

        if (confirmation == 'B') {
            continue;
        }

        if (confirmation == 'N') {
            cout << "\nDeletion cancelled." << endl;
            return;
        }

        for (int i = index; i < facilityCount - 1; i++) {
            facilities[i] = facilities[i + 1];
        }

        facilityCount--;

        cout << "\nFacility record successfully deleted!" << endl;

        return;
    }
}

// RECORD ARTIFACT TRANSFER

void recordArtifactTransfer() {

    if (artifactCount == 0) {
        cout << "\nNo registered artifacts available." << endl;
        return;
    }

    if (facilityCount == 0) {
        cout << "\nNo registered facilities or museums available." << endl;
        cout << "Please register an institution first." << endl;
        return;
    }

    if (transferCount >= MAX_TRANSFERS) {
        cout << "\nMaximum number of transfer records reached!" << endl;
        return;
    }

    ArtifactTransfer newTransfer{};

    cout << "\n===== RECORD ARTIFACT TRANSFER =====" << endl;
    cout << "\n[NOTICE] Type 0 to return to the previous input.\n";
    cout << "At the first input, 0 returns to the Restoration and Museum Menu.\n";

    int step = 0;
    int artifactIndex = -1;
    int facilityIndex = -1;

    while (step <= 4) {

        if (step == 0) {

            cout << "\n===== REGISTERED ARTIFACTS =====" << endl;
            viewArtifacts();

            newTransfer.artifactID =
                readBackInteger("\nEnter Artifact ID:");

            if (newTransfer.artifactID == 0) {
                return;
            }

            artifactIndex = findArtifact(newTransfer.artifactID);

            if (artifactIndex == -1) {
                cout << "\nArtifact not found! Please enter a valid Artifact ID.\n";
                continue;
            }

            step++;
        }

        else if (step == 1) {

            cout << "\n===== REGISTERED FACILITIES AND MUSEUMS =====" << endl;
            viewFacilities();

            newTransfer.facilityID =
                readBackInteger("\nEnter Destination Facility ID:");

            if (newTransfer.facilityID == 0) {
                step--;
                continue;
            }

            facilityIndex = findFacility(newTransfer.facilityID);

            if (facilityIndex == -1) {
                cout << "\nFacility not found! Please enter a valid Facility ID.\n";
                continue;
            }

            step++;
        }

        else if (step == 2) {

            newTransfer.transferDate =
                readBackDate("\nEnter Transfer Date:", true);

            if (newTransfer.transferDate == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            newTransfer.transferPurpose =
                readBackText("\nEnter Transfer Purpose:");

            if (newTransfer.transferPurpose == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            cout << "\n===== TRANSFER STATUS =====" << endl;
            cout << "1. Scheduled" << endl;
            cout << "2. In Transit" << endl;
            cout << "3. Received" << endl;

            int statusChoice =
                readBackInteger("\nSelect Transfer Status:");

            if (statusChoice == 0) {
                step--;
                continue;
            }

            if (statusChoice < 1 || statusChoice > 3) {
                cout << "\nInvalid status! Please select 1, 2, or 3.\n";
                continue;
            }

            if (statusChoice == 1) {
                newTransfer.transferStatus = "Scheduled";
            }
            else if (statusChoice == 2) {
                newTransfer.transferStatus = "In Transit";
            }
            else {
                newTransfer.transferStatus = "Received";
            }

            newTransfer.transferID = nextTransferID;

            transfers[transferCount] = newTransfer;

            transferCount++;
            nextTransferID++;

            cout << "\nArtifact transfer successfully recorded!" << endl;
            cout << "Transfer ID: " << newTransfer.transferID << endl;
            cout << "Artifact Name: "
                 << artifacts[artifactIndex].artifactName << endl;
            cout << "Destination: "
                 << facilities[facilityIndex].facilityName << endl;
            cout << "Transfer Status: "
                 << newTransfer.transferStatus << endl;

            return;
        }
    }
}

// DISPLAY ARTIFACT TRANSFER

void displayArtifactTransfer(int index) {

    cout << "\n----------------------------------------" << endl;

    cout << "Transfer ID: "
         << transfers[index].transferID << endl;

    cout << "Artifact ID: "
         << transfers[index].artifactID << endl;

    int artifactIndex = findArtifact(transfers[index].artifactID);

    if (artifactIndex != -1) {

        cout << "Artifact Name: "
             << artifacts[artifactIndex].artifactName << endl;
    }

    cout << "Destination Facility ID: "
         << transfers[index].facilityID << endl;

    int facilityIndex = findFacility(transfers[index].facilityID);

    if (facilityIndex != -1) {

        cout << "Destination Institution: "
             << facilities[facilityIndex].facilityName << endl;

        cout << "Institution Type: "
             << facilities[facilityIndex].facilityType << endl;
    }

    cout << "Transfer Date: "
         << transfers[index].transferDate << endl;

    cout << "Transfer Purpose: "
         << transfers[index].transferPurpose << endl;

    cout << "Transfer Status: "
         << transfers[index].transferStatus << endl;

    cout << "----------------------------------------" << endl;
}

// VIEW ALL ARTIFACT TRANSFERS

void viewArtifactTransfers() {

    if (transferCount == 0) {

        cout << "\nNo artifact transfer records available." << endl;
        return;
    }

    cout << "\n===== ARTIFACT TRANSFER RECORDS =====" << endl;

    for (int i = 0; i < transferCount; i++) {

        displayArtifactTransfer(i);
    }
}

// FIND ARTIFACT TRANSFER

int findArtifactTransfer(int id) {

    for (int i = 0; i < transferCount; i++) {

        if (transfers[i].transferID == id) {

            return i;
        }
    }

    return -1;
}

// SEARCH ARTIFACT TRANSFER


void searchArtifactTransfer() {

    cout << "\n[NOTICE] Type 0 to return to the Restoration and Museum Menu.\n";

    int id = readBackInteger("\nEnter Transfer ID to Search:");

    if (id == 0) {
        return;
    }

    int index = findArtifactTransfer(id);

    if (index == -1) {
        cout << "\nArtifact transfer record not found!" << endl;
        return;
    }

    cout << "\n===== ARTIFACT TRANSFER FOUND =====" << endl;

    displayArtifactTransfer(index);
}

// REPORTS AND RECORDS MENU

// REPORTS MENU

void reportsMenu() {

    int choice;

    do {

        printDynamicSection("REPORTS", {
            "1. System Summary Report",
            "2. Excavation Site Report",
            "3. Artifact Inventory Report",
            "4. Activity Report",
            "5. Return to Admin Menu"
        });

        choice = readValidatedInteger("\nEnter your choice: ");

        switch (choice) {

            case 1:
                generateSystemSummary();
                break;

            case 2:
                generateSiteReport();
                break;

            case 3:
                generateArtifactReport();
                break;

            case 4:
                generateActivityReport();
                break;

            case 5:
                cout << "\nReturning to Admin Menu..." << endl;
                break;

            default:
                cout << "\nInvalid choice!" << endl;
        }

    } while (choice != 5);
}

// GENERATE SYSTEM SUMMARY REPORT

void generateSystemSummary() {

    cout << "\n========================================" << endl;
    cout << "          SYSTEM SUMMARY REPORT" << endl;
    cout << "========================================" << endl;

    cout << "\n===== RECORD TOTALS =====" << endl;

    cout << "Registered Excavation Sites: "
         << siteCount << endl;

    cout << "Registered Artifacts: "
         << artifactCount << endl;

    cout << "Age Estimation Records: "
         << ageCount << endl;

    cout << "Excavation Team Members: "
         << teamCount << endl;

    cout << "Preservation Records: "
         << preservationCount << endl;

    cout << "Registered Facilities and Museums: "
         << facilityCount << endl;

    cout << "Artifact Transfer Records: "
         << transferCount << endl;

    cout << "\n========================================" << endl;
}

// GENERATE EXCAVATION SITE REPORT

void generateSiteReport() {

    if (siteCount == 0) {

        cout << "\nNo excavation site records available." << endl;
        return;
    }

    cout << "\n========================================" << endl;
    cout << "         EXCAVATION SITE REPORT" << endl;
    cout << "========================================" << endl;

    cout << "\nTotal Registered Sites: "
         << siteCount << endl;

    for (int i = 0; i < siteCount; i++) {

        cout << "\n===== SITE RECORD " << i + 1 << " =====" << endl;

        displaySite(i);
    }

    cout << "\n===== END OF SITE REPORT =====" << endl;
}

// GENERATE ARTIFACT INVENTORY REPORT

void generateArtifactReport() {

    if (artifactCount == 0) {

        cout << "\nNo artifact records available." << endl;
        return;
    }

    cout << "\n========================================" << endl;
    cout << "        ARTIFACT INVENTORY REPORT" << endl;
    cout << "========================================" << endl;

    cout << "\nTotal Registered Artifacts: "
         << artifactCount << endl;

    for (int i = 0; i < artifactCount; i++) {

        cout << "\n===== ARTIFACT RECORD " << i + 1 << " =====" << endl;

        displayArtifact(i);
    }

    cout << "\n===== END OF ARTIFACT REPORT =====" << endl;
}

// GENERATE ACTIVITY REPORT

void generateActivityReport() {

    cout << "\n========================================" << endl;
    cout << "             ACTIVITY REPORT" << endl;
    cout << "========================================" << endl;

    // PRESERVATION ACTIVITIES

    cout << "\n===== PRESERVATION ACTIVITIES =====" << endl;

    cout << "Total Preservation Records: "
         << preservationCount << endl;

    if (preservationCount > 0) {

        for (int i = 0; i < preservationCount; i++) {

            displayPreservationRecord(i);
        }
    }
    else {

        cout << "No preservation activities recorded." << endl;
    }

    // ARTIFACT TRANSFERS

    cout << "\n===== ARTIFACT TRANSFERS =====" << endl;

    cout << "Total Transfer Records: "
         << transferCount << endl;

    if (transferCount > 0) {

        for (int i = 0; i < transferCount; i++) {

            displayArtifactTransfer(i);
        }
    }
    else {

        cout << "No artifact transfers recorded." << endl;
    }

    cout << "\n===== END OF ACTIVITY REPORT =====" << endl;
}

// =====================================
// MENU FUNCTION DEFINITIONS
// =====================================

void agePeriodMenu() {
    ageEstimationMenu();
}

void restorationMenu() {
    restorationMuseumMenu();
}

