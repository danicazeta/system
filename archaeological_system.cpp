#include <map>
#include <cstdio>
#include <cstdlib>

#ifdef _WIN32
#include <conio.h>
#include <io.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

#include <iomanip>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include <ctime>
#include <fstream>
#include <random>
#include <sstream>

using namespace std;

// Keeps previously entered values available when navigating backward.
map<string, string> rememberedInputs;

// Tracks actual console output rows so Back navigation can return to the
// previous accepted input even when validation notices or option lists were
// printed between the two prompts.
long long terminalOutputRow = 0;

struct InputHistoryEntry {
  string prompt;
  long long row;
};

vector<InputHistoryEntry> acceptedInputHistory;
InputHistoryEntry pendingInput = {"", -1};

class LineTrackingBuffer : public streambuf {
private:
  streambuf* destination;

  void countNewlines(const char* data, streamsize length) {
    for (streamsize i = 0; i < length; ++i) {
      if (data[i] == '\n') ++terminalOutputRow;
    }
  }

protected:
  int_type overflow(int_type character) override {
    if (traits_type::eq_int_type(character, traits_type::eof())) {
      return traits_type::not_eof(character);
    }
    char value = traits_type::to_char_type(character);
    if (destination->sputc(value) == traits_type::eof()) {
      return traits_type::eof();
    }
    countNewlines(&value, 1);
    return character;
  }

  streamsize xsputn(const char* data, streamsize length) override {
    streamsize written = destination->sputn(data, length);
    countNewlines(data, written);
    return written;
  }

  int sync() override { return destination->pubsync(); }

public:
  explicit LineTrackingBuffer(streambuf* output) : destination(output) {}
};

void clearRememberedInputs() {
  rememberedInputs.clear();
  acceptedInputHistory.clear();
  pendingInput = {"", -1};
}

// Consistent display format for numeric record identifiers.
string formatRecordID(const string& prefix, int value) {
    string number = to_string(value);
    while (number.length() < 3) number = "0" + number;
    return prefix + number;
}

// ==========================================
// TWO-SCREEN TERMINAL HISTORY
// ==========================================

class TwoScreenBuffer {
private:
  string previousScreen;

public:
  
void showScreen(const string &currentScreen) {
  cout.flush();

  // Clear the terminal and its scrollback.
  cout << "\033[3J\033[2J\033[H";
  terminalOutputRow = 0;

 // Display only the current screen.

  // Display the current screen.
  cout << currentScreen;
  cout.flush();

  // Save the current screen for the next transition.
  previousScreen = currentScreen;
  }
};

TwoScreenBuffer *screenHistory = nullptr;


// ==========================================
// DYNAMIC SYSTEM LAYOUT FUNCTIONS
// ==========================================

string repeatUtf8(const string& character, int count) {
    string result;

    for (int i = 0; i < count; i++) {
        result += character;
    }

    return result;
}


vector<string> getBigLetter(char letter) {
    switch (letter) {
        case 'A': return {"███", "█ █", "███", "█ █", "█ █"};
        case 'R': return {"██ ", "█ █", "██ ", "█ █", "█ █"};
        case 'C': return {"███", "█  ", "█  ", "█  ", "███"};
        case 'H': return {"█ █", "█ █", "███", "█ █", "█ █"};
        case 'E': return {"███", "█  ", "██ ", "█  ", "███"};
        case 'O': return {"███", "█ █", "█ █", "█ █", "███"};
        case 'L': return {"█  ", "█  ", "█  ", "█  ", "███"};
        case 'G': return {"███", "█  ", "█ █", "█ █", "███"};
        case 'I': return {"███", " █ ", " █ ", " █ ", "███"};
        case 'S': return {"███", "█  ", "███", "  █", "███"};
        case 'Y': return {"█ █", "█ █", " █ ", " █ ", " █ "};
        case 'T': return {"███", " █ ", " █ ", " █ ", " █ "};
      case 'M': return {"█   █ ","██ ██ ","█ █ █ ","█   █ ","█   █ "};
        case 'N': return {"█  █","██ █","█ ██","█  █","█  █"};
        default: return {"   ", "   ", "   ", "   ", "   "};
    }
}






int countVisualColumns(const string& text) {
    int columns = 0;

    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) {
            columns++;
        }
    }

    return columns;
}

string makeBigTextLine(string word, int row, int width = 120) {
    string result;
    int visualWidth = 0;

    for (size_t i = 0; i < word.length(); i++) {

        if (word[i] == ' ') {
            result += "     ";
            visualWidth += 5;
            continue;
        }

        string letterPattern = getBigLetter(word[i])[row];

        result += letterPattern;
        visualWidth += countVisualColumns(letterPattern);

        if (i + 1 < word.length() && word[i + 1] != ' ') {
            result += " ";
            visualWidth++;
        }
    }

    int leftPadding = max(0, (width - visualWidth) / 2);
    int rightPadding = max(0, width - visualWidth - leftPadding);

    return string(leftPadding, ' ') +
           result +
           string(rightPadding, ' ');
}




namespace UI {
    const string RESET = "\033[0m";
    const string BOLD = "\033[1m";

    // Ancient Earth & Heritage palette
    const string SANDSTONE = "\033[1;38;2;199;168;120m";
    const string PARCHMENT = "\033[38;2;232;220;196m";
    const string TERRACOTTA = "\033[38;2;168;93;59m";
    const string MOSS_GREEN = "\033[38;2;102;124;104m";
    const string BACK_RED = "\033[1;38;2;224;90;71m";

    void success(string message) {
        cout << MOSS_GREEN << "[SUCCESS] " << message << RESET << endl;
    }

    void error(string message) {
        cout << TERRACOTTA << "[ERROR] " << message << RESET << endl;
    }

    void warning(string message) {
        cout << TERRACOTTA << "[WARNING] " << message << RESET << endl;
    }

    void info(string message) {
        cout << SANDSTONE << "[INFO] " << message << RESET << endl;
    }

    void title(string message) {
        cout << BOLD << SANDSTONE << message << RESET << endl;
    }

    void highlight(string message) {
        cout << SANDSTONE << message << RESET;
    }
}

// Calculates the visible length of text, ignoring ANSI color codes.
int visibleTextLength(const string& text) {
    int length = 0;
    bool insideColorCode = false;

    for (char c : text) {
        if (c == '\033') {
            insideColorCode = true;
        } else if (insideColorCode && c == 'm') {
            insideColorCode = false;
        } else if (!insideColorCode) {
            length++;
        }
    }

    return length;
}



string getSystemBanner() {
    const int WIDTH = 120;

    ostringstream banner;

    banner << "\n";

    // Top border
    banner << UI::SANDSTONE << "  ╔"
           << repeatUtf8("═", WIDTH)
           << "╗" << UI::RESET << "\n";

    // Space above title
    banner << UI::SANDSTONE << "  ║"
           << string(WIDTH, ' ')
           << "║" << UI::RESET << "\n";

    // ARCHAEOLOGICAL MANAGEMENT using the original solid block letters.
    for (int i = 0; i < 5; i++) {
        banner << UI::SANDSTONE << "  ║"
               << makeBigTextLine("ARCHAEOLOGICAL MANAGEMENT", i, WIDTH)
               << UI::SANDSTONE << "║"
               << UI::RESET << "\n";
    }

    // SYSTEM
    for (int i = 0; i < 5; i++) {
        banner << UI::SANDSTONE << "  ║"
               << UI::TERRACOTTA
               << makeBigTextLine("SYSTEM", i, WIDTH)
               << UI::SANDSTONE << "║"
               << UI::RESET << "\n";
    }

    // Space below title
    banner << UI::SANDSTONE << "  ║"
           << string(WIDTH, ' ')
           << "║" << UI::RESET << "\n";

    // Bottom border
    banner << UI::SANDSTONE << "  ╚"
           << repeatUtf8("═", WIDTH)
           << "╝" << UI::RESET << "\n\n";

    return banner.str();
}

    

    

// COMPLETE BOX BORDER FOR EVERY DYNAMIC SECTION
void printDynamicSection(string title, vector<string> content) {
    ostringstream section;

    int width = 40;

    // Find the longest visible line.
    width = max(width, visibleTextLength(title));

    for (const string& line : content) {
        width = max(width, visibleTextLength(line));
    }

    string horizontalBorder = repeatUtf8("─", width + 2);

    // Top border
    section << UI::SANDSTONE << "  ┌"
            << horizontalBorder << "┐"
            << UI::RESET << "\n";

    // Centered title
    int titlePadding = width - visibleTextLength(title);
    int leftPadding = titlePadding / 2;
    int rightPadding = titlePadding - leftPadding;

    section << UI::SANDSTONE << "  │ "
            << UI::RESET
            << string(leftPadding, ' ')
            << UI::BOLD << UI::SANDSTONE << title
            << UI::RESET
            << string(rightPadding, ' ')
            << UI::SANDSTONE << " │"
            << UI::RESET << "\n";

    // Title separator
    section << UI::SANDSTONE << "  ├"
            << horizontalBorder << "┤"
            << UI::RESET << "\n";

    // Section content
    for (const string& line : content) {
        int lineLength = visibleTextLength(line);
        int padding = width - lineLength;

        section << UI::SANDSTONE << "  │ "
                << UI::RESET
                << UI::PARCHMENT << line
                << UI::RESET
                << string(padding, ' ')
                << UI::SANDSTONE << " │"
                << UI::RESET << "\n";
    }

    // Bottom border
    section << UI::SANDSTONE << "  └"
            << horizontalBorder << "┘"
            << UI::RESET << "\n";

    string screenContent;

    if (title == "MAIN MENU") {
        screenContent = getSystemBanner() + section.str();
    } else {
        screenContent = section.str();
    }

    if (screenHistory != nullptr) {
        screenHistory->showScreen(screenContent);
    } else {
        cout << screenContent;
    }
}


// ==========================================
// STANDARDIZED INFORMATION DISPLAY HELPERS
// ==========================================

string pendingRecordNotice;

void printRecordCard(string title, vector<string> details) {
    if (!pendingRecordNotice.empty()) {
        details.insert(details.begin(), UI::MOSS_GREEN + pendingRecordNotice + UI::RESET);
        pendingRecordNotice.clear();
    }
    printDynamicSection(title, details);
}

void printSuccessCard(string title, string message) {
    printDynamicSection(
        title,
        {UI::MOSS_GREEN + message + UI::RESET}
    );
}

void printErrorCard(string title, string message) {
    printDynamicSection(
        title,
        {UI::TERRACOTTA + message + UI::RESET}
    );
}

void printInfoCard(string title, string message) {
    printDynamicSection(
        title,
        {UI::SANDSTONE + message + UI::RESET}
    );
}


// UNIFORM HORIZONTAL BORDER
void printHorizontalBorder(const vector<string>& content) {
    size_t width = 40;

    for (const string& line : content) {
        width = max(width, line.length());
    }

    cout << UI::SANDSTONE
         << repeatUtf8("─", width)
         << UI::RESET << endl;
}


// LEGACY SYSTEM BANNER

void printSystemBanner() {
    cout << "\n"
         << UI::PARCHMENT
         << "       ARCHAEOLOGICAL MANAGEMENT\n"
         << UI::TERRACOTTA
         << "                SYSTEM\n\n"
         << UI::SANDSTONE
         << "  ==================================================\n"
         << UI::PARCHMENT
         << "       DIG  |  DOCUMENT  |  DISCOVER\n"
         << UI::SANDSTONE
         << "  ==================================================\n"
         << UI::RESET << "\n";
}



// INTERACTIVE MENU
int interactiveMenu(string menuTitle, vector<string> options) {
    int selected = 0;

    while (true) {
        vector<string> displayOptions;

        for (int i = 0; i < static_cast<int>(options.size()); i++) {
            if (i == selected) {
                displayOptions.push_back(
                    "\033[1;38;2;232;220;196;48;2;168;93;59m  > "
                    + options[i] + "  \033[0m");
            } else {
                displayOptions.push_back(
                    UI::PARCHMENT + "    " + options[i] + UI::RESET);
            }
        }

        displayOptions.push_back("");
        displayOptions.push_back(
            UI::SANDSTONE +
            "  UP/DOWN: Navigate | ENTER: Select" +
            UI::RESET
        );

        printDynamicSection(menuTitle, displayOptions);

        int key;

#ifdef _WIN32
        key = _getch();

        if (key == 0 || key == 224) {
            key = _getch();

            if (key == 72) {
                selected = (selected - 1 + options.size()) % options.size();
            } else if (key == 80) {
                selected = (selected + 1) % options.size();
            }
        } else if (key == 13) {
            return selected;
        }

#else
        struct termios oldSettings, newSettings;

        tcgetattr(STDIN_FILENO, &oldSettings);
        newSettings = oldSettings;
        newSettings.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);

        key = getchar();

        if (key == 27) {
            getchar();
            key = getchar();

            if (key == 'A') {
                selected = (selected - 1 + options.size()) % options.size();
            } else if (key == 'B') {
                selected = (selected + 1) % options.size();
            }
        } else if (key == '\n' || key == '\r') {
            tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
            return selected;
        }

        tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
#endif
    }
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
  string classificationID;
  bool isRegistered;
  int artifactID;
  string artifactName;
  string category;
  string material;
  string characteristics;
  string classificationNotes;
};

// STRUCTURE FOR ARTIFACT AGE ESTIMATION
// STRUCTURE FOR A SINGLE HISTORICAL PERIOD ESTIMATE
struct PeriodAgeEstimate {
  int periodIndex;
  int minimumAge;
  int maximumAge;
};

// STRUCTURE FOR GROUPED ARTIFACT AGE ESTIMATION
struct AgeEstimation {
  string recordID;
  bool isRegistered;
  int artifactID;
  string artifactName;
  string artifactDescription;
  int periodCount;
  PeriodAgeEstimate periodEstimates[5];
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
int nextClassificationID = 1;
int nextUnregisteredClassificationID = 1;

// TWO-DIMENSIONAL ARRAY FOR CLASSIFICATION CATEGORIES
string classificationOptions[5][2] = {

    {"Fossils", "Preserved remains or traces of ancient organisms."},

    {"Pottery", "Ceramic objects such as pots, jars, and fragments."},

    {"Tools", "Objects made or used for practical activities."},

    {"Jewelry", "Decorative objects such as rings, beads, and ornaments."},

    {"Other Artifacts",
     "Other discovered materials that do not fit the listed categories."}

};

// MAXIMUM NUMBER OF AGE ESTIMATION RECORDS
const int MAX_AGE_RECORDS = 500;

// GLOBAL AGE ESTIMATION ARRAY
AgeEstimation ageRecords[MAX_AGE_RECORDS];
int ageCount = 0;

// NEXT UNREGISTERED ARTIFACT ID
int nextUnregisteredArtifactID = 1;
int nextRegisteredAgeID = 1;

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

// EXCAVATION SITE MANAGEMENT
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
int findClassificationByID(const string& id);
int findClassificationForArtifact(bool isRegistered, int artifactID,
                                  const string& artifactName);
void displayClassification(int index);

string toLowerCase(string text);

string suggestClassification(string artifactName, string material,
                             string characteristics);

string confirmClassification(string suggested);

// AGE ESTIMATION MANAGEMENT
void ageEstimationMenu();
void estimateArtifactAge();
void viewAgeEstimates();
void searchAgeEstimate();
void updateAgeEstimate();
void deleteAgeEstimate();

int findAgeEstimateByArtifact(int id);
int findAgeEstimateByID(string id);
void displayAgeEstimate(int index);
void calculateAgeRange(int periodChoice, int &minimumAge, int &maximumAge);

void saveAgeEstimates();
void loadAgeEstimates();

// TEAM MANAGEMENT
void registerTeamMember();
void viewTeamMembers();
void searchTeamMember();
void updateTeamMember();
void deleteTeamMember();
void saveTeamMembers();
void loadTeamMembers();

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
void savePreservationRecords();
void loadPreservationRecords();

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
void saveFacilities();
void loadFacilities();
void saveArtifactTransfers();
void loadArtifactTransfers();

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
// artifact catalog FH
void saveArtifacts();
void loadArtifacts();
void saveClassifications();
void loadClassifications();

string colorBackInstruction(string prompt);
string readEditableLine(string prompt);
string readValidatedName(string prompt) {
  string input;

  while (true) {
    input = readEditableLine(prompt);

    if (input == "0") {
      return "0";
    }

    bool valid = !input.empty();
    bool hasLetter = false;

    for (char c : input) {
      if (isalpha(static_cast<unsigned char>(c))) {
        hasLetter = true;
      } else if (c != ' ' && c != '-' && c != '\'' && c != '.') {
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
    input = readEditableLine(prompt);

    if (input == "0") {
      return "0";
    }

    bool valid = !input.empty();
    bool hasLetter = false;

    for (char c : input) {
      if (isalpha(static_cast<unsigned char>(c))) {
        hasLetter = true;
      } else if (c != ' ') {
        valid = false;
        break;
      }
    }

    if (valid && hasLetter) {
      return input;
    }

    cout
        << "Invalid input! Please enter words using letters and spaces only.\n";
  }
}

string readValidatedUsername(string prompt) {
  string input;

  while (true) {
    input = readEditableLine(prompt);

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
      } else if (c == '_') {
        continue;
      } else {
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
    input = readEditableLine(prompt);

    if (input == "0") {
      return "0";
    }

    if (input.length() > 200) {
      cout << "Input too long! Maximum of 200 characters allowed. Please try "
              "again.\n";
      continue;
    }

    bool valid = !input.empty();
    bool hasContent = false;

    for (char c : input) {
      if (isalnum(static_cast<unsigned char>(c))) {
        hasContent = true;
      } else if (isspace(static_cast<unsigned char>(c)) || c == '.' ||
                 c == ',' || c == ';' || c == ':' || c == '!' || c == '?' ||
                 c == '\'' || c == '"' || c == '(' || c == ')' || c == '-' ||
                 c == '_' || c == '/' || c == '\\' || c == '@' || c == '#' ||
                 c == '&' || c == '+' || c == '%') {
        continue;
      } else {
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

int readValidatedInteger(string prompt, int minimum, int maximum) {
    string input;

    while (true) {
        cout << UI::PARCHMENT
             << prompt
             << UI::RESET
             << " ";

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
                    number >= minimum && number <= maximum) {
                    return static_cast<int>(number);
                }
            } catch (...) {
                // Invalid or out-of-range number.
            }
        }

        cout << "\nInvalid choice! Please enter a number from "
             << minimum << " to " << maximum << ".\n";
    }
}

string readValidatedDigits(string prompt) {
  string input;

  while (true) {
    input = readEditableLine(prompt);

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

string cleanBackPrompt(string prompt);

char readBackConfirmation(string prompt) {
  prompt = cleanBackPrompt(prompt);
  string input;

  while (true) {
    input = readEditableLine(prompt);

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
    clearRememberedInputs();
    string fullname, username, password, confirmPassword;
    string savedUsername, savedPassword, savedName;
    string line;

    int step = 0;

    const int WIDTH = 60;

    cout << "\n";

    // TOP BORDER
    cout << UI::SANDSTONE << "  ╔"
         << repeatUtf8("═", WIDTH)
         << "╗" << UI::RESET << "\n";

    // TITLE
    string title = "CREATE USER ACCOUNT";
    int titlePadding = (WIDTH - title.length()) / 2;

    cout << UI::SANDSTONE << "  ║"
         << string(titlePadding, ' ')
         << UI::PARCHMENT << title
         << UI::SANDSTONE
         << string(WIDTH - titlePadding - title.length(), ' ')
         << "║" << UI::RESET << "\n";

    // TITLE DIVIDER
    cout << UI::SANDSTONE << "  ╠"
         << repeatUtf8("═", WIDTH)
         << "╣" << UI::RESET << "\n";

    // EMPTY LINE
    cout << UI::SANDSTONE << "  ║"
         << string(WIDTH, ' ')
         << "║" << UI::RESET << "\n";

    // PASSWORD REQUIREMENTS TITLE
    string heading = "PASSWORD REQUIREMENTS:";
    int headingPadding = (WIDTH - heading.length()) / 2;

    cout << UI::SANDSTONE << "  ║"
         << string(headingPadding, ' ')
         << UI::PARCHMENT << heading
         << UI::SANDSTONE
         << string(WIDTH - headingPadding - heading.length(), ' ')
         << "║" << UI::RESET << "\n";

    cout << UI::SANDSTONE << "  ║"
         << string(WIDTH, ' ')
         << "║" << UI::RESET << "\n";

    // REQUIREMENTS
    vector<string> requirements = {
        "- At least 8 characters",
        "- Maximum of 15 characters",
        "- Must contain at least one letter (A-Z)",
        "- Must contain at least one number (0-9)",
        "- Must contain at least one special character",
        "- Allowed special characters: _ - * @ # $ % & ! + ? .",
        "- No spaces or other special characters allowed"
    };

    for (const string& requirement : requirements) {
        cout << UI::SANDSTONE << "  ║  "
             << UI::PARCHMENT << requirement
             << string(WIDTH - 2 - requirement.length(), ' ')
             << UI::SANDSTONE << "║"
             << UI::RESET << "\n";
    }

    // EMPTY LINE
    cout << UI::SANDSTONE << "  ║"
         << string(WIDTH, ' ')
         << "║" << UI::RESET << "\n";

    // BOTTOM BORDER
    cout << UI::SANDSTONE << "  ╚"
         << repeatUtf8("═", WIDTH)
         << "╝" << UI::RESET << "\n\n";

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

                password = readEditableLine("Create Password:");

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
                    } else if (isdigit(static_cast<unsigned char>(c))) {
                        hasNumber = true;
                    } else if (string("_-*@#$%&!+?.").find(c) != string::npos) {
                        hasSpecial = true;
                    } else {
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
            confirmPassword = readEditableLine("Confirm Password:");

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

    output << fullname << "|" << username << "|" << password << "\n";

    output.close();

    cout << "\nAccount created successfully!\n";
    cout << "You can now log in.\n";
}


bool loginUser() {
  clearRememberedInputs();
  string username, password;
  string savedName, savedUsername, savedPassword;
  string line;

  int step = 0;

  cout << "\n";
  UI::title("USER LOGIN");
  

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
      password = readEditableLine("Password:");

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

    if (username == savedUsername && password == savedPassword) {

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
    printDynamicSection("USER ACCOUNT",
                        {"[1] Log In", "[2] Create Account", "[3] Back"});

    choice = readValidatedInteger("Enter choice: ", 1, 3);

    if (choice == 1) {
      if (loginUser()) {
        userMenu();
      }
    } else if (choice == 2) {
      registerUser();
    } else if (choice == 3) {
      cout << "Returning to main menu...\n";
    } else {
      cout << "Invalid choice.\n";
    }

  } while (choice != 3);
}

void ExcavationTeamManagement();
void userMenu() {
  int choice;

  do {
    printDynamicSection("USER MENU",
                        {"[1] Excavation Site Management",
                         "[2] Artifact Discovery and Cataloguing",
                         "[3] Artifact Classification",
                         "[4] Artifact Age Estimation",
                         "[5] Excavation Team Management",
                         "[6] Preservation Management", "[7] Log Out"});
    choice = readValidatedInteger("Enter your choice:", 1, 7);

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

        printDynamicSection(
            "ADMIN MENU",
            {
                "[1] Tracking and Records",
                "[2] Reports",
                "[3] Restoration and Museum Management",
                "[4] Log Out"
            }
        );

        choice = readValidatedInteger("Enter your choice: ", 1, 4);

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
                printInfoCard(
                    "ADMIN ACCESS",
                    "Logging out..."
                );
                break;

            default:
                printErrorCard(
                    "INVALID OPTION",
                    "Please select a valid Admin Menu option."
                );
        }

    } while (choice != 4);
}



void login() {
  int choice;

  string username;
  string password;

  do {
    cout << "\n";

    printDynamicSection(
        "MAIN MENU",
        {
            "[1] USER ACCESS",
            "[2] ADMIN ACCESS",
            "[3] EXIT SYSTEM"
        }
    );

    UI::highlight("Enter your choice: ");
    choice = readValidatedInteger("", 1, 3);

    if (choice == 1) {

      userAccountMenu();

    } else if (choice == 2) {

      cout << "\n";
      UI::highlight("Enter Username: ");
      cin >> username;

      UI::highlight("Enter Password: ");
      cin >> password;

      if (username == "admin" && password == "admin123") {
        UI::success("Admin Login Successful!");
        adminMenu();
      } else {
        UI::error("Invalid username or password.");
      }

    } else if (choice == 3) {
      UI::warning("Exiting Archaeological Management System...");
    } else {
      UI::error("Invalid choice. Please try again.");
    }

  } while (choice != 3);
}



void trackingReportsMenu() {

    int choice;

    do {

        printDynamicSection(
            "TRACKING AND RECORDS",
            {
                "[1] View Excavation Site Records",
                "[2] View Artifact Catalogue",
                "[3] View Classification Records",
                "[4] View Age Estimation Records",
                "[5] View Preservation Records",
                "[6] Back to Admin Menu"
            }
        );

        choice = readValidatedInteger("Enter your choice: ", 1, 6);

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
                printInfoCard(
                    "TRACKING AND RECORDS",
                    "Returning to Admin Menu..."
                );
                break;

            default:
                printErrorCard(
                    "INVALID OPTION",
                    "Please select a valid Tracking and Records option."
                );
        }

    } while (choice != 6);
}

// ========================================
// PERSISTENCE FOR TEAM, PRESERVATION,
// FACILITIES, AND ARTIFACT TRANSFERS
// ========================================

void saveTeamMembers() {
    ofstream file("team_members.txt");

    if (!file.is_open()) {
        return;
    }

    for (const ExcavationTeam &member : excavationTeam) {
        file << quoted(member.teamMemberID) << ' '
             << quoted(member.memberName) << ' '
             << quoted(member.contactInformation) << ' '
             << quoted(member.assignedRole) << ' '
             << quoted(member.siteID) << '\n';
    }
}

void loadTeamMembers() {
    ifstream file("team_members.txt");
    if (!file.is_open()) {
        return;
    }

    excavationTeam.clear();
    nextTeamID = 1;
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        ExcavationTeam member{};

        if (!(ss >> quoted(member.teamMemberID)
                 >> quoted(member.memberName)
                 >> quoted(member.contactInformation)
                 >> quoted(member.assignedRole)
                 >> quoted(member.siteID))) {
            continue;
        }

        excavationTeam.push_back(member);

        if ((member.teamMemberID.rfind("TEM", 0) == 0) ||
            (member.teamMemberID.rfind("TM", 0) == 0)) {
            try {
                size_t prefixLength = member.teamMemberID.rfind("TEM", 0) == 0 ? 3 : 2;
                int numericID = stoi(member.teamMemberID.substr(prefixLength));
                if (numericID >= nextTeamID) {
                    nextTeamID = numericID + 1;
                }
            } catch (...) {
                // Keep the record, but ignore an ID that has no numeric suffix.
            }
        }
    }
}

void savePreservationRecords() {
    ofstream file("preservation_records.txt");

    if (!file.is_open()) {
        return;
    }

    for (int i = 0; i < preservationCount; ++i) {
        const PreservationRecord &record = preservationRecords[i];
        file << record.preservationID << ' '
             << record.artifactID << ' '
             << quoted(record.preservationActivity) << ' '
             << quoted(record.preservationMethod) << ' '
             << quoted(record.responsiblePerson) << ' '
             << quoted(record.preservationDate) << ' '
             << quoted(record.nextMonitoringDate) << ' '
             << quoted(record.preservationStatus) << '\n';
    }
}

void loadPreservationRecords() {
    ifstream file("preservation_records.txt");
    if (!file.is_open()) {
        return;
    }

    preservationCount = 0;
    nextPreservationID = 1;
    string line;

    while (getline(file, line) && preservationCount < MAX_PRESERVATION) {
        stringstream ss(line);
        PreservationRecord record{};

        if (!(ss >> record.preservationID
                 >> record.artifactID
                 >> quoted(record.preservationActivity)
                 >> quoted(record.preservationMethod)
                 >> quoted(record.responsiblePerson)
                 >> quoted(record.preservationDate)
                 >> quoted(record.nextMonitoringDate)
                 >> quoted(record.preservationStatus))) {
            continue;
        }

        preservationRecords[preservationCount++] = record;
        if (record.preservationID >= nextPreservationID) {
            nextPreservationID = record.preservationID + 1;
        }
    }
}

void saveFacilities() {
    ofstream file("facilities.txt");

    if (!file.is_open()) {
        return;
    }

    for (int i = 0; i < facilityCount; ++i) {
        const HeritageFacility &facility = facilities[i];
        file << facility.facilityID << ' '
             << quoted(facility.facilityName) << ' '
             << quoted(facility.facilityType) << ' '
             << quoted(facility.location) << ' '
             << quoted(facility.contactPerson) << ' '
             << quoted(facility.contactNumber) << ' '
             << quoted(facility.services) << '\n';
    }
}

void loadFacilities() {
    ifstream file("facilities.txt");
    if (!file.is_open()) {
        return;
    }

    facilityCount = 0;
    nextFacilityID = 1;
    string line;

    while (getline(file, line) && facilityCount < MAX_FACILITIES) {
        stringstream ss(line);
        HeritageFacility facility{};

        if (!(ss >> facility.facilityID
                 >> quoted(facility.facilityName)
                 >> quoted(facility.facilityType)
                 >> quoted(facility.location)
                 >> quoted(facility.contactPerson)
                 >> quoted(facility.contactNumber)
                 >> quoted(facility.services))) {
            continue;
        }

        facilities[facilityCount++] = facility;
        if (facility.facilityID >= nextFacilityID) {
            nextFacilityID = facility.facilityID + 1;
        }
    }
}

void saveArtifactTransfers() {
    ofstream file("artifact_transfers.txt");

    if (!file.is_open()) {
        return;
    }

    for (int i = 0; i < transferCount; ++i) {
        const ArtifactTransfer &transfer = transfers[i];
        file << transfer.transferID << ' '
             << transfer.artifactID << ' '
             << transfer.facilityID << ' '
             << quoted(transfer.transferDate) << ' '
             << quoted(transfer.transferPurpose) << ' '
             << quoted(transfer.transferStatus) << '\n';
    }
}

void loadArtifactTransfers() {
    ifstream file("artifact_transfers.txt");
    if (!file.is_open()) {
        return;
    }

    transferCount = 0;
    nextTransferID = 1;
    string line;

    while (getline(file, line) && transferCount < MAX_TRANSFERS) {
        stringstream ss(line);
        ArtifactTransfer transfer{};

        if (!(ss >> transfer.transferID
                 >> transfer.artifactID
                 >> transfer.facilityID
                 >> quoted(transfer.transferDate)
                 >> quoted(transfer.transferPurpose)
                 >> quoted(transfer.transferStatus))) {
            continue;
        }

        transfers[transferCount++] = transfer;
        if (transfer.transferID >= nextTransferID) {
            nextTransferID = transfer.transferID + 1;
        }
    }
}

// MAIN FUNCTION

int main() {
  LineTrackingBuffer lineTracker(cout.rdbuf());
  streambuf* originalOutputBuffer = cout.rdbuf(&lineTracker);

#ifdef _WIN32
  std::system("chcp 65001 > nul");
#endif

  TwoScreenBuffer screenBuffer;
  screenHistory = &screenBuffer;

  loadSites();
  loadArtifacts();
  loadClassifications();
  loadAgeEstimates();
  loadTeamMembers();
  loadPreservationRecords();
  loadFacilities();
  loadArtifactTransfers();

  login();

  screenHistory = nullptr;
  cout.flush();
  cout.rdbuf(originalOutputBuffer);

  return 0;
}

// EXCAVATION SITE MANAGEMENT

void excavationSiteMenu() {

  int choice;

  do {

    printDynamicSection(
        "EXCAVATION SITE MANAGEMENT",
        {"1. Register New Excavation Site", "2. View All Excavation Sites",
         "3. Search Excavation Site", "4. Update Site Information",
         "5. Delete Site Record", "6. Return to Main Menu"});

    choice = readValidatedInteger("Enter your choice: ", 1, 6);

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
    } else if (isspace(static_cast<unsigned char>(ch)) || ch == ',' ||
               ch == '.' || ch == '-' || ch == '\'' || ch == '"' || ch == ';' ||
               ch == ':' || ch == '!' || ch == '?' || ch == '(' || ch == ')' ||
               ch == '_' || ch == '/' || ch == '\\' || ch == '@' || ch == '#' ||
               ch == '&' || ch == '+' || ch == '%') {
      continue;
    } else {
      return false;
    }
  }

  return hasContent;
}

string readValidatedText(string prompt) {
  string input;

  while (true) {
    input = readEditableLine(prompt);

    if (input == "0") {
      return "0";
    }

    if (input.length() > 200) {
    cout << "\nInput too long! Maximum of 200 characters allowed. "
         << "Please enter a shorter description.\n";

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
    input = readEditableLine(prompt);

    if (input == "0") {
      return numeric_limits<double>::quiet_NaN();
    }

    try {
      size_t position;
      number = stod(input, &position);

      if (position != input.length() || !isfinite(number) || number < minimum ||
          number > maximum) {

        cout << "Invalid input! Please enter a valid number within the allowed "
                "range.\n";
      } else {
        return number;
      }
    } catch (...) {
      cout << "Invalid input! Numbers only. Please try again.\n";
    }
  }
}


// REMEMBER PREVIOUS INPUTS FOR BACK NAVIGATION


// Add the Back instruction consistently to input prompts.
string cleanBackPrompt(string prompt) {
  while (!prompt.empty() && isspace(static_cast<unsigned char>(prompt.back()))) {
    prompt.pop_back();
  }

  // Keep special instructions such as the coordinate 0.0 explanation.
  if (prompt.find("(0 = Back") != string::npos) {
    return prompt;
  }

  // Place the Back instruction before the ending colon.
  if (!prompt.empty() && prompt.back() == ':') {
    prompt.insert(prompt.length() - 1, " (0 = Back)");
  } else {
    prompt += " (0 = Back)";
  }

  return prompt;
}

string colorBackInstruction(string prompt) {
    const string instruction = "(0 = Back";
    size_t start = prompt.find(instruction);

    if (start != string::npos) {
        size_t end = prompt.find(')', start);

        if (end != string::npos) {
            size_t length = end - start + 1;
            string fullInstruction = prompt.substr(start, length);

            prompt.replace(
                start,
                length,
                UI::BACK_RED + fullInstruction + UI::RESET
            );
        }
    }

    return prompt;
}

// Read one keyboard key without displaying typed characters automatically.
int readEditableKey() {
#ifdef _WIN32
  int key = _getch();

  if (key == 0 || key == 224) {
    int specialKey = _getch();

    switch (specialKey) {
    case 75: return 1001; // Left
    case 77: return 1002; // Right
    case 71: return 1003; // Home
    case 79: return 1004; // End
    case 83: return 1005; // Delete
    default: return 0;
    }
  }

  return key;
#else
  char key;
  if (read(STDIN_FILENO, &key, 1) != 1) {
    return -1;
  }

  if (key == '\033') {
    char sequence[2];

    if (read(STDIN_FILENO, &sequence[0], 1) != 1 ||
        read(STDIN_FILENO, &sequence[1], 1) != 1) {
      return 0;
    }

    if (sequence[0] == '[') {
      switch (sequence[1]) {
      case 'D': return 1001; // Left
      case 'C': return 1002; // Right
      case 'H': return 1003; // Home
      case 'F': return 1004; // End
      case '3': {
        char ending;
        read(STDIN_FILENO, &ending, 1);
        return ending == '~' ? 1005 : 0; // Delete
      }
      }
    }

    return 0;
  }

  if (key == 1) return 1003; // Ctrl+A: Home
  if (key == 5) return 1004; // Ctrl+E: End

  return static_cast<unsigned char>(key);
#endif
}

// Editable console input with remembered answers.
string readEditableLine(string prompt) {
  prompt = cleanBackPrompt(prompt);
  string displayPrompt = colorBackInstruction(prompt);

  // A prompt is considered accepted only when the program advances to a
  // different prompt. Repeated calls to the same prompt are validation retries.
  if (!pendingInput.prompt.empty()) {
    if (pendingInput.prompt == prompt) {
      pendingInput = {"", -1};
    } else {
      acceptedInputHistory.push_back(pendingInput);
      pendingInput = {"", -1};
    }
  }

  string input = rememberedInputs[prompt];
  size_t cursor = input.length();
  bool replacePrefilledInput = !input.empty();

#ifdef _WIN32
  bool interactive = _isatty(_fileno(stdin));
#else
  bool interactive = isatty(STDIN_FILENO);
#endif

  // Fallback for redirected input. It still returns Back correctly, although
  // inline cursor editing requires an interactive terminal.
  if (!interactive) {
    cout << displayPrompt;
    getline(cin, input);
    if (input == "0") {
      if (!acceptedInputHistory.empty()) {
        acceptedInputHistory.pop_back();
      }
      pendingInput = {"", -1};
      return input;
    }
    rememberedInputs[prompt] = input;
    pendingInput = {prompt, terminalOutputRow};
    return input;
  }

#ifndef _WIN32
  termios originalSettings;
  tcgetattr(STDIN_FILENO, &originalSettings);
  termios rawSettings = originalSettings;
  rawSettings.c_lflag &= ~(ICANON | ECHO);
  rawSettings.c_cc[VMIN] = 1;
  rawSettings.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSANOW, &rawSettings);
#endif

  auto redraw = [&]() {
    cout << "\r\033[2K" << displayPrompt << input;
    size_t charactersAfterCursor = input.length() - cursor;
    if (charactersAfterCursor > 0) {
      cout << "\033[" << charactersAfterCursor << "D";
    }
    cout.flush();
  };

  // Remember the screen row on which this prompt is displayed.
  long long thisPromptRow = terminalOutputRow;
  redraw();

  while (true) {
    int key = readEditableKey();
    if (key == -1) break;

    if (key == '\r' || key == '\n') {
      if (input == "0") {
        // Return to the last accepted input row, not merely the line directly
        // above. This skips any validation notices and selection-menu text.
        cout << "\r\033[2K";
        pendingInput = {"", -1};

        if (!acceptedInputHistory.empty()) {
          long long targetRow = acceptedInputHistory.back().row;
          acceptedInputHistory.pop_back();
          long long rowsToPreviousInput = terminalOutputRow - targetRow;
          if (rowsToPreviousInput > 0) {
            cout << "\033[" << rowsToPreviousInput << "A";
          }
          cout << "\r\033[J" << flush;
          terminalOutputRow = targetRow;
        } else {
          cout << "\r\033[J" << flush;
          terminalOutputRow = thisPromptRow;
        }

#ifndef _WIN32
        tcsetattr(STDIN_FILENO, TCSANOW, &originalSettings);
#endif
        return "0";
      }

      rememberedInputs[prompt] = input;
#ifndef _WIN32
      tcsetattr(STDIN_FILENO, TCSANOW, &originalSettings);
#endif
      cout << "\r\033[2K" << prompt << input << '\n';
      pendingInput = {prompt, terminalOutputRow - 1};
      return input;
    }

    if (key == 8 || key == 127) {
      replacePrefilledInput = false;
      if (cursor > 0) {
        input.erase(cursor - 1, 1);
        --cursor;
      }
    } else if (key == 1001) {
      replacePrefilledInput = false;
      if (cursor > 0) --cursor;
    } else if (key == 1002) {
      replacePrefilledInput = false;
      if (cursor < input.length()) ++cursor;
    } else if (key == 1003) {
      replacePrefilledInput = false;
      cursor = 0;
    } else if (key == 1004) {
      replacePrefilledInput = false;
      cursor = input.length();
    } else if (key == 1005) {
      replacePrefilledInput = false;
      if (cursor < input.length()) input.erase(cursor, 1);
    } else if (key == 21) {
      replacePrefilledInput = false;
      input.clear();
      cursor = 0;
    } else if (key >= 32 && key <= 126) {
      if (replacePrefilledInput) {
        input.clear();
        cursor = 0;
        replacePrefilledInput = false;
      }
      if (input.length() < 200) {
        input.insert(input.begin() + cursor, static_cast<char>(key));
        ++cursor;
      }
    }

    redraw();
  }

#ifndef _WIN32
  tcsetattr(STDIN_FILENO, TCSANOW, &originalSettings);
#endif
  return input;
}

string readBackText(string prompt) {
  string input;

  while (true) {
    input = readEditableLine(prompt);

    if (input == "0") {
      return "0";
    }

    if (input.length() > 200) {
       rememberedInputs[cleanBackPrompt(prompt)] = "";
      cout << "Input too long! Maximum of 200 characters allowed. Please try "
              "again.\n";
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
    input = readEditableLine(prompt);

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
    input = readEditableLine(prompt);

    if (input == "0") {
      return "0";
    }

    bool valid = !input.empty();
    bool hasLetter = false;

    for (char c : input) {
      if (isalpha(static_cast<unsigned char>(c))) {
        hasLetter = true;
      } else if (c != ' ') {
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
    input = readEditableLine(prompt);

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

        if (position == input.length() && number > 0 &&
            number <= numeric_limits<int>::max()) {
          return static_cast<int>(number);
        }
      } catch (...) {
        // Invalid or out-of-range number.
      }
    }

    cout << "Invalid input! Please enter a valid positive number.\n";
  }
}

// Read a record ID that is displayed with a uniform prefix, such as ART001.
// Plain numeric IDs are also accepted for compatibility with older records.
int readBackRecordID(string prompt, const string& expectedPrefix) {
  while (true) {
    string input = readBackText(prompt);
    if (input == "0") return 0;

    input.erase(remove_if(input.begin(), input.end(),
        [](unsigned char c) { return isspace(c); }), input.end());
    transform(input.begin(), input.end(), input.begin(),
        [](unsigned char c) { return static_cast<char>(toupper(c)); });

    if (input.rfind(expectedPrefix, 0) == 0) {
      input = input.substr(expectedPrefix.length());
    }

    bool digitsOnly = !input.empty();
    for (char c : input) {
      if (!isdigit(static_cast<unsigned char>(c))) {
        digitsOnly = false;
        break;
      }
    }

    if (digitsOnly) {
      try {
        size_t position = 0;
        long long number = stoll(input, &position);
        if (position == input.length() && number > 0 &&
            number <= numeric_limits<int>::max()) {
          return static_cast<int>(number);
        }
      } catch (...) {
        // Keep prompting for a valid ID.
      }
    }

    cout << "Invalid ID! Enter the ID using the " << expectedPrefix
         << " prefix (for example, " << expectedPrefix
         << "001), or enter 0 to go back.\n";
  }
}

double readBackDouble(string prompt, double minimum, double maximum) {
  string input;
  double number;

  while (true) {
    input = readEditableLine(prompt);

    if (input == "0") {
      return numeric_limits<double>::quiet_NaN();
    }

    try {
      size_t position;
      number = stod(input, &position);

      if (position == input.length() && isfinite(number) &&
          number >= minimum && number <= maximum) {
        return number;
      }
    } catch (...) {
      // Invalid number.
    }

    cout << "Invalid input! Please enter a valid number "
         << "within the allowed range.\n";
  }
}


// REGISTER NEW EXCAVATION SITE
// GENERATE UNIQUE 8-CHARACTER EXCAVATION SITE ID

string generateSiteID() {
    int nextID = 1;

    for (int i = 0; i < siteCount; i++) {
        if (sites[i].siteID.rfind("EXC", 0) == 0) {
            try {
                int existingID = stoi(sites[i].siteID.substr(3));

                if (existingID >= nextID) {
                    nextID = existingID + 1;
                }
            } catch (...) {
                continue;
            }
        }
    }

    stringstream ss;
    ss << "EXC" << setw(3) << setfill('0') << nextID;

    return ss.str();
}

void registerSite() {
    clearRememberedInputs();

  if (siteCount >= MAX_SITES) {
    cout << "\nSite storage is full!\n";
    return;
  }
clearRememberedInputs();
  
  ExcavationSite newSite;
  int step = 0;

  printDynamicSection("REGISTER EXCAVATION SITE", {});
  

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
          "Enter Latitude (0 = Back, use 0.0 for zero):", -90.0, 90.0);

      if (isnan(newSite.latitude)) {
        step--;
        continue;
      }

      step++;
    }

    else if (step == 3) {
      newSite.longitude = readBackDouble(
          "Enter Longitude (0 = Back, use 0.0 for zero):", -180.0, 180.0);

      if (isnan(newSite.longitude)) {
        step--;
        continue;
      }

      step++;
    }

    else if (step == 4) {
      newSite.description = readBackText("Enter Description:");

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

      statusChoice = readEditableLine("Enter Choice:");

      if (statusChoice == "0") {
        step--;
        continue;
      } else if (statusChoice == "1") {
        newSite.status = "Active";
      } else if (statusChoice == "2") {
        newSite.status = "Inactive";
      } else if (statusChoice == "3") {
        newSite.status = "Completed";
      } else {
        cout << "Invalid choice! Please select 1, 2, or 3.\n";
        continue;
      }

      step++;
    }
  }

  sites[siteCount] = newSite;
  siteCount++;

  saveSites();

  printRecordCard(
    "EXCAVATION SITE REGISTERED",
    {
        UI::MOSS_GREEN +
            "The excavation site has been successfully registered." +
            UI::RESET,
        "Site ID: " + newSite.siteID,
        "Site Name: " + newSite.siteName,
        "Location: " + newSite.location,
        "Latitude: " + to_string(newSite.latitude),
        "Longitude: " + to_string(newSite.longitude),
        "Description: " + newSite.description,
        "Status: " + newSite.status
    }
);
}

// VIEW ALL EXCAVATION SITES
void displaySite(int index) {

    if (index < 0 || index >= siteCount) {
        printErrorCard(
            "INVALID EXCAVATION SITE",
            "The requested excavation site record is invalid."
        );
        return;
    }

    printRecordCard(
        "EXCAVATION SITE DETAILS",
        {
            "Site ID: " + sites[index].siteID,
            "Site Name: " + sites[index].siteName,
            "Location: " + sites[index].location,
            "Latitude: " + to_string(sites[index].latitude),
            "Longitude: " + to_string(sites[index].longitude),
            "Description: " + sites[index].description,
            "Status: " + sites[index].status
        }
    );
}

void viewSites() {

    if (siteCount == 0) {
        printInfoCard(
            "EXCAVATION SITE RECORDS",
            "No excavation sites have been registered yet."
        );
        return;
    }

    // Display every site in ONE screen. Calling displaySite() repeatedly
    // cleared the previous screen each time, making earlier sites appear
    // to be missing even though they were still stored in memory.
    vector<string> siteDetails;

    for (int i = 0; i < siteCount; i++) {
        if (i > 0) {
            siteDetails.push_back("----------------------------------------");
        }

        siteDetails.push_back("SITE " + to_string(i + 1));
        siteDetails.push_back("Site ID: " + sites[i].siteID);
        siteDetails.push_back("Site Name: " + sites[i].siteName);
        siteDetails.push_back("Location: " + sites[i].location);
        siteDetails.push_back("Latitude: " + to_string(sites[i].latitude));
        siteDetails.push_back("Longitude: " + to_string(sites[i].longitude));
        siteDetails.push_back("Description: " + sites[i].description);
        siteDetails.push_back("Status: " + sites[i].status);
    }

    printDynamicSection(
        "REGISTERED EXCAVATION SITES (" + to_string(siteCount) + ")",
        siteDetails
    );
}
// FIND SITE USING ID

int findSite(string id) {
    auto normalizeID = [](string value) {
        value.erase(remove_if(value.begin(), value.end(),
            [](unsigned char c) { return isspace(c); }), value.end());
        transform(value.begin(), value.end(), value.begin(),
            [](unsigned char c) { return static_cast<char>(tolower(c)); });
        return value;
    };

    const string targetID = normalizeID(id);
    for (int i = 0; i < siteCount; i++) {
        if (normalizeID(sites[i].siteID) == targetID) {
            return i;
        }
    }
    return -1;
}

// SEARCH EXCAVATION SITE


void searchSite() {

    string id;

    id = readBackText("Enter Site ID to Search:");
    if (id == "0") return;

    int index = findSite(id);

    if (index == -1) {
        printErrorCard(
            "EXCAVATION SITE NOT FOUND",
            "No excavation site matched the entered Site ID."
        );
        return;
    }

    printRecordCard(
        "EXCAVATION SITE FOUND",
        {
            UI::MOSS_GREEN +
                "The excavation site has been successfully found." +
                UI::RESET,
            "Site ID: " + sites[index].siteID,
            "Site Name: " + sites[index].siteName,
            "Location: " + sites[index].location,
            "Latitude: " + to_string(sites[index].latitude),
            "Longitude: " + to_string(sites[index].longitude),
            "Description: " + sites[index].description,
            "Status: " + sites[index].status
        }
    );
}


// UPDATE SITE INFORMATION

void updateSite() {

  clearRememberedInputs();

  int step = 0;
  int index = -1;
  string id;
  string statusChoice;

  ExcavationSite updatedSite{};

  printDynamicSection("UPDATE EXCAVATION SITE", {});
  
  while (step <= 6) {

    if (step == 0) {

      id = readBackText("Enter Site ID to Update:");

      if (id == "0") {
        cout << "\nReturning to site menu...\n";
        return;
      }

      index = findSite(id);

      if (index == -1) {
    printErrorCard(
        "EXCAVATION SITE NOT FOUND",
        "No excavation site matched the entered Site ID."
    );
    continue;
      }

      updatedSite = sites[index];
      step++;
    }

    else if (step == 1) {

      updatedSite.siteName = readBackText("Enter New Site Name:");

      if (updatedSite.siteName == "0") {
        step--;
        continue;
      }

      step++;
    }

    else if (step == 2) {

      updatedSite.location = readBackText("Enter New Location:");

      if (updatedSite.location == "0") {
        step--;
        continue;
      }

      step++;
    }

    else if (step == 3) {

      updatedSite.latitude = readBackDouble(
          "Enter New Latitude (0 = Back, use 0.0 for zero):",
          -90.0, 90.0);

      if (isnan(updatedSite.latitude)) {
        step--;
        continue;
      }

      step++;
    }

    else if (step == 4) {

      updatedSite.longitude = readBackDouble(
          "Enter New Longitude (0 = Back, use 0.0 for zero):",
          -180.0, 180.0);

      if (isnan(updatedSite.longitude)) {
        step--;
        continue;
      }

      step++;
    }

    else if (step == 5) {

      updatedSite.description = readBackText("Enter New Description:");

      if (updatedSite.description == "0") {
        step--;
        continue;
      }

      step++;
    }

    else if (step == 6) {

      cout << "\nSelect New Status:\n";
      cout << "[1] Active\n";
      cout << "[2] Inactive\n";
      cout << "[3] Completed\n";
      statusChoice = readEditableLine("Enter Choice:");

      if (statusChoice == "0") {
        step--;
        continue;
      }

      if (statusChoice == "1") {
        updatedSite.status = "Active";
      } else if (statusChoice == "2") {
        updatedSite.status = "Inactive";
      } else if (statusChoice == "3") {
        updatedSite.status = "Completed";
      } else {
        cout << "\nInvalid status! Please select 1, 2, or 3.\n";
        continue;
      }

      sites[index] = updatedSite;
      saveSites();

      printSuccessCard(
    "EXCAVATION SITE UPDATED",
    "The excavation site information has been successfully updated."
);

displaySite(index);

      return;
    }
  }
}

// DELETE SITE RECORD


void deleteSite() {
    clearRememberedInputs();
    while (true) {
        string id = readBackText("Enter Site ID to Delete:");
        if (id == "0") return;

        int index = findSite(id);
        if (index == -1) {
            printErrorCard("EXCAVATION SITE NOT FOUND", "No excavation site matched the entered Site ID.");
            continue;
        }

        const string canonicalSiteID = sites[index].siteID;
        bool hasLinkedRecords = false;
        for (int i = 0; i < artifactCount; ++i) {
            if (artifacts[i].siteID == canonicalSiteID) hasLinkedRecords = true;
        }
        for (size_t i = 0; i < excavationTeam.size(); ++i) {
            if (excavationTeam[i].siteID == canonicalSiteID) hasLinkedRecords = true;
        }
        if (hasLinkedRecords) {
            printErrorCard("SITE DELETION NOT ALLOWED", "Artifacts or team members are still assigned to this excavation site.");
            return;
        }

        printRecordCard("EXCAVATION SITE SELECTED FOR DELETION",
                        {"Site ID: " + sites[index].siteID,
                         "Site Name: " + sites[index].siteName,
                         "Location: " + sites[index].location,
                         "Status: " + sites[index].status});
        char confirmation = readBackConfirmation("Are you sure you want to delete this excavation site? (Y/N):");
        if (confirmation == 'B') continue;
        if (confirmation == 'N') {
            printInfoCard("DELETION CANCELLED", "The excavation site record was not deleted.");
            return;
        }

        for (int i = index; i < siteCount - 1; ++i) sites[i] = sites[i + 1];
        --siteCount;
        saveSites();
        printSuccessCard("EXCAVATION SITE DELETED", "The excavation site record has been successfully deleted.");
        return;
    }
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

    file << sites[i].siteID << "|" << sites[i].siteName << "|"
         << sites[i].location << "|" << sites[i].latitude << "|"
         << sites[i].longitude << "|" << sites[i].description << "|"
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

    } catch (...) {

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

    printDynamicSection("ARTIFACT DISCOVERY AND CATALOGUING",
                        {"1. Register New Artifact", "2. View All Artifacts",
                         "3. Search Artifact", "4. Update Artifact Information",
                         "5. Delete Artifact Record",
                         "6. Return to Main Menu"});

    choice = readValidatedInteger("Enter your choice: ", 1, 6);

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
  if (date.length() != 10 || date[2] != '/' || date[5] != '/') {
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

  int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

  if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)) {
    daysInMonth[1] = 29;
  }

  if (day < 1 || day > daysInMonth[month - 1])
    return false;

  // Check whether the date is in the future.
  if (!allowFuture) {
    time_t currentTime = time(nullptr);
    tm *currentDate = localtime(&currentTime);

    if (currentDate == nullptr)
      return false;

    int currentYear = currentDate->tm_year + 1900;
    int currentMonth = currentDate->tm_mon + 1;
    int currentDay = currentDate->tm_mday;

    if (year > currentYear || (year == currentYear && month > currentMonth) ||
        (year == currentYear && month == currentMonth && day > currentDay)) {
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
    date = readEditableLine(prompt);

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
    clearRememberedInputs();

    if (artifactCount >= MAX_ARTIFACTS) {
        printErrorCard(
            "ARTIFACT REGISTRATION FAILED",
            "The maximum number of artifacts has been reached."
        );
        return;
    }

    if (siteCount == 0) {
        printErrorCard(
            "NO EXCAVATION SITES AVAILABLE",
            "Please register an excavation site before registering an artifact."
        );
        return;
    }

    Artifact newArtifact;

    int step = 0;
    int siteIndex = -1;

    printDynamicSection("REGISTER NEW ARTIFACT", {});

    printInfoCard(
        "AVAILABLE EXCAVATION SITES",
        "Select the excavation site where the artifact was discovered."
    );

    viewSites();

    while (step < 6) {

        switch (step) {

        case 0:
            newArtifact.siteID = readBackText("Enter Excavation Site ID:");

            if (newArtifact.siteID == "0") {
                printInfoCard(
                    "REGISTRATION CANCELLED",
                    "Returning to the Artifact Management menu."
                );
                return;
            }

            siteIndex = findSite(newArtifact.siteID);

            if (siteIndex == -1) {
                printErrorCard(
                    "INVALID EXCAVATION SITE",
                    "The entered Site ID does not exist. Please try again."
                );
                viewSites();
                continue;
            }

            printInfoCard(
                "EXCAVATION SITE SELECTED",
                "Selected site: " + sites[siteIndex].siteName
            );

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

    printRecordCard(
        "ARTIFACT REGISTERED",
        {
            UI::MOSS_GREEN +
                "The artifact has been successfully registered." +
                UI::RESET,
            "Assigned Artifact ID: " + formatRecordID("ART", newArtifact.artifactID),
            "Artifact Name: " + newArtifact.artifactName,
            "Excavation Site: " + sites[siteIndex].siteName,
            "Excavation Site ID: " + newArtifact.siteID,
            "Discovery Date: " + newArtifact.discoveryDate,
            "Discoverer: " + newArtifact.discoverer,
            "Excavation Grid: " + newArtifact.excavationGrid,
            "Description: " + newArtifact.discoveryDescription
        }
    );
}

// VIEW ALL ARTIFACTS

void viewArtifacts() {
    if (artifactCount == 0) {
        printInfoCard("ARTIFACT RECORDS", "No artifacts have been registered yet.");
        return;
    }

    vector<string> details;
    for (int i = 0; i < artifactCount; ++i) {
        if (i > 0) details.push_back("----------------------------------------");
        int siteIndex = findSite(artifacts[i].siteID);
        string siteName = siteIndex == -1 ? "Unknown or unavailable" : sites[siteIndex].siteName;
        details.push_back("ARTIFACT " + to_string(i + 1));
        details.push_back("Artifact ID: " + formatRecordID("ART", artifacts[i].artifactID));
        details.push_back("Artifact Name: " + artifacts[i].artifactName);
        details.push_back("Excavation Site ID: " + artifacts[i].siteID);
        details.push_back("Excavation Site: " + siteName);
        details.push_back("Discovery Date: " + artifacts[i].discoveryDate);
        details.push_back("Discoverer: " + artifacts[i].discoverer);
        details.push_back("Excavation Grid: " + artifacts[i].excavationGrid);
        details.push_back("Description: " + artifacts[i].discoveryDescription);
    }
    printDynamicSection("REGISTERED ARTIFACTS (" + to_string(artifactCount) + ")", details);
}

// DISPLAY ARTIFACT INFORMATION


void displayArtifact(int index) {

    if (index < 0 || index >= artifactCount) {
        printErrorCard(
            "INVALID ARTIFACT RECORD",
            "The requested artifact record is invalid."
        );
        return;
    }

    int siteIndex = findSite(artifacts[index].siteID);

    string siteName = "Unknown or unavailable";

    if (siteIndex != -1) {
        siteName = sites[siteIndex].siteName;
    }

    printRecordCard(
        "ARTIFACT DETAILS",
        {
            "Artifact ID: " + formatRecordID("ART", artifacts[index].artifactID),
            "Artifact Name: " + artifacts[index].artifactName,
            "Excavation Site ID: " + artifacts[index].siteID,
            "Excavation Site: " + siteName,
            "Discovery Date: " + artifacts[index].discoveryDate,
            "Discoverer: " + artifacts[index].discoverer,
            "Excavation Grid: " + artifacts[index].excavationGrid,
            "Description: " + artifacts[index].discoveryDescription
        }
    );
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

    int id = readBackRecordID("Enter Artifact ID to Search (e.g., ART001):", "ART");

    if (id == 0) {
        printInfoCard(
            "SEARCH CANCELLED",
            "Returning to the Artifact Management menu."
        );
        return;
    }

    int index = findArtifact(id);

    if (index == -1) {
        printErrorCard(
            "ARTIFACT NOT FOUND",
            "No artifact matched the entered Artifact ID."
        );
        return;
    }

    pendingRecordNotice = "The artifact has been successfully found.";
    displayArtifact(index);
}

// UPDATE ARTIFACT INFORMATION


void updateArtifact() {
    clearRememberedInputs();
    int step = -1;
    int id = 0;
    int index = -1;
    int siteIndex = -1;
    Artifact updatedArtifact{};

    printDynamicSection("UPDATE ARTIFACT INFORMATION", {});

    while (step < 6) {
        if (step == -1) {
            id = readBackRecordID("Enter Artifact ID to Update (e.g., ART001):", "ART");
            if (id == 0) return;
            index = findArtifact(id);
            if (index == -1) {
                printErrorCard("ARTIFACT NOT FOUND", "No artifact matched the entered Artifact ID.");
                continue;
            }
            updatedArtifact = artifacts[index];
            printInfoCard("CURRENT ARTIFACT", "Artifact Name: " + updatedArtifact.artifactName);
            printInfoCard("AVAILABLE EXCAVATION SITES", "Select the new excavation site for this artifact.");
            viewSites();
            step = 0;
        }
        else if (step == 0) {
            updatedArtifact.siteID = readBackText("Enter New Excavation Site ID:");
            if (updatedArtifact.siteID == "0") { step = -1; continue; }
            siteIndex = findSite(updatedArtifact.siteID);
            if (siteIndex == -1) {
                printErrorCard("INVALID EXCAVATION SITE", "The entered Site ID does not exist. Please try again.");
                viewSites();
                continue;
            }
            step++;
        }
        else if (step == 1) {
            updatedArtifact.artifactName = readValidatedName("Enter New Artifact Name:");
            if (updatedArtifact.artifactName == "0") { step--; continue; }
            step++;
        }
        else if (step == 2) {
            updatedArtifact.discoveryDate = readBackDate("Enter New Discovery Date:");
            if (updatedArtifact.discoveryDate == "0") { step--; continue; }
            step++;
        }
        else if (step == 3) {
            updatedArtifact.discoverer = readValidatedName("Enter New Discoverer's Name:");
            if (updatedArtifact.discoverer == "0") { step--; continue; }
            step++;
        }
        else if (step == 4) {
            updatedArtifact.excavationGrid = readBackText("Enter New Excavation Grid or Area:");
            if (updatedArtifact.excavationGrid == "0") { step--; continue; }
            step++;
        }
        else if (step == 5) {
            updatedArtifact.discoveryDescription = readBackText("Enter New Discovery Description:");
            if (updatedArtifact.discoveryDescription == "0") { step--; continue; }
            artifacts[index] = updatedArtifact;
            saveArtifacts();
            printSuccessCard("ARTIFACT UPDATED", "The artifact information has been successfully updated.");
            displayArtifact(index);
            return;
        }
    }
}


// DELETE ARTIFACT RECORD


void deleteArtifact() {
    clearRememberedInputs();

    while (true) {

        int id = readBackRecordID("Enter Artifact ID to Delete (e.g., ART001):", "ART");

        if (id == 0) {
            printInfoCard(
                "DELETION CANCELLED",
                "Returning to the Artifact Management menu."
            );
            return;
        }

        int index = findArtifact(id);

        if (index == -1) {
            printErrorCard(
                "ARTIFACT NOT FOUND",
                "No artifact matched the entered Artifact ID."
            );
            return;
        }

        bool hasRelatedRecords = false;
        for (int i = 0; i < classificationCount; ++i) {
            if (classifications[i].artifactID == id) hasRelatedRecords = true;
        }
        for (int i = 0; i < ageCount; ++i) {
            if (ageRecords[i].isRegistered && ageRecords[i].artifactID == id)
                hasRelatedRecords = true;
        }
        for (int i = 0; i < preservationCount; ++i) {
            if (preservationRecords[i].artifactID == id) hasRelatedRecords = true;
        }
        for (int i = 0; i < transferCount; ++i) {
            if (transfers[i].artifactID == id) hasRelatedRecords = true;
        }
        if (hasRelatedRecords) {
            printErrorCard(
                "ARTIFACT DELETION NOT ALLOWED",
                "Related classification, age estimation, preservation, or transfer records exist. Remove or resolve those records first."
            );
            return;
        }

        printRecordCard(
            "ARTIFACT SELECTED FOR DELETION",
            {
                "Artifact ID: " + formatRecordID("ART", artifacts[index].artifactID),
                "Artifact Name: " + artifacts[index].artifactName,
                "Excavation Site ID: " + artifacts[index].siteID
            }
        );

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

            printSuccessCard(
                "ARTIFACT DELETED",
                "The artifact record has been successfully deleted."
            );

        } else {

            printInfoCard(
                "DELETION CANCELLED",
                "The artifact record was not deleted."
            );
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

    file << artifacts[i].artifactID << "|" << artifacts[i].siteID << "|"
         << artifacts[i].artifactName << "|" << artifacts[i].discoveryDate
         << "|" << artifacts[i].discoverer << "|" << artifacts[i].excavationGrid
         << "|" << artifacts[i].discoveryDescription << "\n";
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

  while (getline(file, line) && artifactCount < MAX_ARTIFACTS) {

    stringstream ss(line);
    Artifact loadedArtifact;

    string idText;

    getline(ss, idText, '|');

    try {
      loadedArtifact.artifactID = stoi(idText);
    } catch (...) {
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

    printDynamicSection("ARTIFACT CLASSIFICATION",
                        {"1. Classify Artifact", "2. View All Classifications",
                         "3. Search Classification", "4. Update Classification",
                         "5. Delete Classification", "6. Return to Main Menu"});

    choice = readValidatedInteger("Enter your choice: ", 1, 6);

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

  for (size_t i = 0; i < text.length(); i++) {
    text[i] = static_cast<char>(tolower(static_cast<unsigned char>(text[i])));
  }

  return text;
}

// SUGGEST ARTIFACT CLASSIFICATION

string suggestClassification(string artifactName, string material,
                             string characteristics) {

  artifactName = toLowerCase(artifactName);
  material = toLowerCase(material);
  characteristics = toLowerCase(characteristics);

  string information = artifactName + " " + material + " " + characteristics;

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

        if (suggested != "No clear match") {

            printInfoCard(
                "SYSTEM CLASSIFICATION RESULT",
                "Suggested Category: " + suggested
            );

            char confirmation =
                readBackConfirmation("Confirm this classification? (Y/N): ");

            if (confirmation == 'B') {
                return "0";
            }

            if (confirmation == 'Y') {
                printSuccessCard(
                    "CLASSIFICATION CONFIRMED",
                    "The suggested category has been accepted."
                );
                return suggested;
            }

        } else {

            printInfoCard(
                "NO CLEAR CLASSIFICATION",
                "The system could not identify a clear category. Please select one manually."
            );
        }

        printRecordCard(
            "SELECT CLASSIFICATION MANUALLY",
            {
                "1. " + classificationOptions[0][0],
                "2. " + classificationOptions[1][0],
                "3. " + classificationOptions[2][0],
                "4. " + classificationOptions[3][0],
                "5. " + classificationOptions[4][0]
            }
        );

        int choice = readBackInteger("Enter your preferred category:");

        if (choice == 0) {
            return "0";
        }

        if (choice >= 1 && choice <= 5) {
            return classificationOptions[choice - 1][0];
        }

        printErrorCard(
            "INVALID CLASSIFICATION",
            "Please choose a category from 1 to 5."
        );
    }
}

// CLASSIFY ARTIFACT

void classifyArtifact() {
    clearRememberedInputs();
    if (classificationCount >= MAX_CLASSIFICATIONS) {
        printErrorCard("CLASSIFICATION LIMIT REACHED",
                       "The maximum number of classifications has been reached.");
        return;
    }

    // Keep the current step and entered values so Back returns to the
    // immediately previous prompt instead of exiting the whole module.
    int step = 0;
    int artifactType = 0;
    int registeredArtifactID = 0;
    int registeredArtifactIndex = -1;
    ArtifactClassification record{};
    record.artifactID = 0;

    string suggested;

    while (true) {
        if (step == 0) {
            printRecordCard("ARTIFACT CLASSIFICATION",
                            {"1. Registered Artifact", "2. Unregistered Artifact", "0. Back"});
            artifactType = readBackInteger("Choose artifact type:");

            if (artifactType == 0) return; // Back from first step exits module.
            if (artifactType != 1 && artifactType != 2) {
                printErrorCard("INVALID SELECTION", "Please select either 1 or 2.");
                continue;
            }

            record = ArtifactClassification{};
            record.isRegistered = (artifactType == 1);
            record.artifactID = 0;
            registeredArtifactID = 0;
            registeredArtifactIndex = -1;
            step = 1;
        }

        else if (step == 1) {
            if (record.isRegistered) {
                if (artifactCount == 0) {
                    printErrorCard("NO ARTIFACTS AVAILABLE",
                                   "Register an artifact before classifying a registered artifact.");
                    step = 0;
                    continue;
                }

                viewArtifacts();
                registeredArtifactID = readBackRecordID("Enter Registered Artifact ID (e.g., ART001):", "ART");
                if (registeredArtifactID == 0) {
                    step = 0;
                    continue;
                }

                registeredArtifactIndex = findArtifact(registeredArtifactID);
                if (registeredArtifactIndex == -1) {
                    printErrorCard("ARTIFACT NOT FOUND",
                                   "No artifact matched the entered Artifact ID.");
                    continue;
                }

                if (findClassificationForArtifact(true, registeredArtifactID, "") != -1) {
                    printErrorCard("ALREADY CLASSIFIED",
                                   "This registered artifact already has a classification. Use Update Classification.");
                    step = 0;
                    continue;
                }

                record.artifactID = registeredArtifactID;
                record.artifactName = artifacts[registeredArtifactIndex].artifactName;
            } else {
                record.artifactName = readBackText("Enter Unregistered Artifact Name:");
                if (record.artifactName == "0") {
                    step = 0;
                    continue;
                }
                if (record.artifactName.empty()) {
                    printErrorCard("INVALID ARTIFACT NAME", "Artifact name cannot be empty.");
                    continue;
                }
                if (findClassificationForArtifact(false, 0, record.artifactName) != -1) {
                    printErrorCard("ALREADY CLASSIFIED",
                                   "An unregistered artifact with this name already has a classification.");
                    continue;
                }
            }

            step = 2;
        }

        else if (step == 2) {
            record.material = readBackText("Enter Artifact Material:");
            if (record.material == "0") {
                step = 1;
                continue;
            }
            step = 3;
        }

        else if (step == 3) {
            record.characteristics = readBackText("Enter Artifact Characteristics:");
            if (record.characteristics == "0") {
                step = 2;
                continue;
            }
            suggested = suggestClassification(record.artifactName,
                                               record.material,
                                               record.characteristics);
            step = 4;
        }

        else if (step == 4) {
            record.category = confirmClassification(suggested);
            if (record.category == "0") {
                step = 3;
                continue;
            }
            step = 5;
        }

        else if (step == 5) {
            record.classificationNotes = readBackText("Enter Additional Classification Notes:");
            if (record.classificationNotes == "0") {
                step = 4;
                continue;
            }

            // Generate the ID only after every required input is complete.
            if (record.isRegistered) {
                record.classificationID = "CLS";
                string number = to_string(nextClassificationID++);
                while (number.length() < 3) number = "0" + number;
                record.classificationID += number;
            } else {
                record.classificationID = "UNCLS";
                string number = to_string(nextUnregisteredClassificationID++);
                while (number.length() < 3) number = "0" + number;
                record.classificationID += number;
            }

            classifications[classificationCount++] = record;
            saveClassifications();

            printSuccessCard("ARTIFACT CLASSIFIED",
                             "The classification record has been successfully saved.");
            displayClassification(classificationCount - 1);
            return;
        }
    }
}

void viewClassifications() {
    if (classificationCount == 0) {
        printInfoCard("CLASSIFICATION RECORDS", "No artifact classifications have been recorded yet.");
        return;
    }

    vector<string> details;
    for (int i = 0; i < classificationCount; ++i) {
        const ArtifactClassification& c = classifications[i];
        if (i > 0) details.push_back("----------------------------------------");
        details.push_back("Classification ID: " + c.classificationID);
        details.push_back(string("Artifact Type: ") + (c.isRegistered ? "Registered" : "Unregistered"));
        details.push_back("Artifact ID: " + (c.isRegistered ? formatRecordID("ART", c.artifactID) : "N/A"));
        details.push_back("Artifact Name: " + c.artifactName);
        details.push_back("Category: " + c.category);
        details.push_back("Material: " + c.material);
        details.push_back("Characteristics: " + c.characteristics);
        details.push_back("Classification Notes: " + c.classificationNotes);
    }
    printDynamicSection("ARTIFACT CLASSIFICATIONS (" + to_string(classificationCount) + ")", details);
}

void displayClassification(int index) {
    if (index < 0 || index >= classificationCount) {
        printErrorCard("INVALID CLASSIFICATION RECORD",
                       "The requested classification record is invalid.");
        return;
    }
    const ArtifactClassification& c = classifications[index];
    printRecordCard("ARTIFACT CLASSIFICATION DETAILS",
                    {"Classification ID: " + c.classificationID,
                     string("Artifact Type: ") + (c.isRegistered ? "Registered Artifact" : "Unregistered Artifact"),
                     "Artifact ID: " + (c.isRegistered ? formatRecordID("ART", c.artifactID) : "N/A"),
                     "Artifact Name: " + c.artifactName,
                     "Category: " + c.category,
                     "Material: " + c.material,
                     "Characteristics: " + c.characteristics,
                     "Classification Notes: " + c.classificationNotes});
}

int findClassification(int id) {
    for (int i = 0; i < classificationCount; ++i)
        if (classifications[i].isRegistered && classifications[i].artifactID == id) return i;
    return -1;
}

int findClassificationByID(const string& id) {
    for (int i = 0; i < classificationCount; ++i)
        if (classifications[i].classificationID == id) return i;
    return -1;
}

int findClassificationForArtifact(bool isRegistered, int artifactID,
                                  const string& artifactName) {
    for (int i = 0; i < classificationCount; ++i) {
        const ArtifactClassification& c = classifications[i];
        if (c.isRegistered == isRegistered) {
            if (isRegistered && c.artifactID == artifactID) return i;
            if (!isRegistered && toLowerCase(c.artifactName) == toLowerCase(artifactName)) return i;
        }
    }
    return -1;
}

void searchClassification() {
    string id = readBackText("Enter Classification ID to Search (e.g., CLS001 or UNCLS001):");
    if (id == "0") return;
    int index = findClassificationByID(id);
    if (index == -1) {
        printErrorCard("CLASSIFICATION NOT FOUND",
                       "No classification record matched the entered Classification ID.");
        return;
    }
    pendingRecordNotice = "The classification record has been successfully found.";
    displayClassification(index);
}

void updateClassification() {
    clearRememberedInputs();
    int step = 0;
    int index = -1;
    string id;
    string suggested;
    ArtifactClassification updated{};

    while (step <= 4) {
        if (step == 0) {
            id = readBackText("Enter Classification ID to Update:");
            if (id == "0") return;
            index = findClassificationByID(id);
            if (index == -1) {
                printErrorCard("CLASSIFICATION NOT FOUND", "No classification record matched the entered Classification ID.");
                continue;
            }
            updated = classifications[index];
            printRecordCard("CURRENT CLASSIFICATION",
                            {"Classification ID: " + updated.classificationID,
                             "Artifact Name: " + updated.artifactName,
                             "Current Category: " + updated.category});
            step++;
        }
        else if (step == 1) {
            updated.material = readBackText("Enter New Material:");
            if (updated.material == "0") { step--; continue; }
            step++;
        }
        else if (step == 2) {
            updated.characteristics = readBackText("Enter New Characteristics:");
            if (updated.characteristics == "0") { step--; continue; }
            step++;
        }
        else if (step == 3) {
            suggested = suggestClassification(updated.artifactName, updated.material, updated.characteristics);
            updated.category = confirmClassification(suggested);
            if (updated.category == "0") { step--; continue; }
            step++;
        }
        else if (step == 4) {
            updated.classificationNotes = readBackText("Enter New Classification Notes:");
            if (updated.classificationNotes == "0") { step--; continue; }
            classifications[index] = updated;
            saveClassifications();
            printSuccessCard("CLASSIFICATION UPDATED", "The classification information has been successfully updated.");
            displayClassification(index);
            return;
        }
    }
}

void deleteClassification() {
    clearRememberedInputs();
    while (true) {
        string id = readBackText("Enter Classification ID to Delete:");
        if (id == "0") return;
        int index = findClassificationByID(id);
        if (index == -1) {
            printErrorCard("CLASSIFICATION NOT FOUND", "No classification record matched the entered Classification ID.");
            continue;
        }
        displayClassification(index);
        char confirmation = readBackConfirmation("Are you sure you want to delete this classification? (Y/N):");
        if (confirmation == 'B') continue;
        if (confirmation == 'N') {
            printInfoCard("DELETION CANCELLED", "The classification record was not deleted.");
            return;
        }
        for (int i = index; i < classificationCount - 1; ++i)
            classifications[i] = classifications[i + 1];
        --classificationCount;
        saveClassifications();
        printSuccessCard("CLASSIFICATION DELETED", "The classification record has been successfully deleted.");
        return;
    }
}

// ========================================
// ARTIFACT CLASSIFICATION FILE HANDLING
// ========================================

void saveClassifications() {
    ofstream file("classifications.txt");
    if (!file.is_open()) {
        printErrorCard("SAVE FAILED", "Unable to save classification records.");
        return;
    }

    file << "CLASSIFICATION_V2|" << nextClassificationID << "|"
         << nextUnregisteredClassificationID << "\n";
    for (int i = 0; i < classificationCount; ++i) {
        const ArtifactClassification& c = classifications[i];
        file << c.classificationID << "|" << c.isRegistered << "|"
             << c.artifactID << "|" << c.artifactName << "|"
             << c.category << "|" << c.material << "|"
             << c.characteristics << "|" << c.classificationNotes << "\n";
    }
}

void loadClassifications() {
    ifstream file("classifications.txt");
    if (!file.is_open()) return;

    classificationCount = 0;
    nextClassificationID = 1;
    nextUnregisteredClassificationID = 1;

    string line;
    bool firstLine = true;
    while (getline(file, line) && classificationCount < MAX_CLASSIFICATIONS) {
        if (line.empty()) continue;
        if (firstLine) {
            firstLine = false;
            if (line.rfind("CLASSIFICATION_V2|", 0) == 0) {
                stringstream header(line);
                string marker, registeredCounter, unregisteredCounter;
                getline(header, marker, '|');
                getline(header, registeredCounter, '|');
                getline(header, unregisteredCounter, '|');
                try { nextClassificationID = max(1, stoi(registeredCounter)); } catch (...) {}
                try { nextUnregisteredClassificationID = max(1, stoi(unregisteredCounter)); } catch (...) {}
                continue;
            }
        }

        stringstream ss(line);
        vector<string> fields;
        string field;
        while (getline(ss, field, '|')) fields.push_back(field);

        ArtifactClassification c{};
        if (fields.size() >= 8) {
            c.classificationID = fields[0];
            c.isRegistered = (fields[1] == "1" || fields[1] == "true");
            try { c.artifactID = stoi(fields[2]); } catch (...) { continue; }
            c.artifactName = fields[3];
            c.category = fields[4];
            c.material = fields[5];
            c.characteristics = fields[6];
            c.classificationNotes = fields[7];
        } else if (fields.size() >= 5) {
            // Backward compatibility with the previous five-column file format.
            try { c.artifactID = stoi(fields[0]); } catch (...) { continue; }
            c.isRegistered = true;
            int artifactIndex = findArtifact(c.artifactID);
            c.artifactName = artifactIndex == -1 ? "Previously registered artifact" : artifacts[artifactIndex].artifactName;
            c.category = fields[1];
            c.material = fields[2];
            c.characteristics = fields[3];
            c.classificationNotes = fields[4];
            c.classificationID = "CLS";
            string number = to_string(nextClassificationID++);
            while (number.length() < 3) number = "0" + number;
            c.classificationID += number;
        } else {
            continue;
        }

        if (c.classificationID.rfind("CLS", 0) == 0) {
            try { nextClassificationID = max(nextClassificationID, stoi(c.classificationID.substr(3)) + 1); } catch (...) {}
        } else if (c.classificationID.rfind("UNCLS", 0) == 0) {
            try { nextUnregisteredClassificationID = max(nextUnregisteredClassificationID, stoi(c.classificationID.substr(5)) + 1); } catch (...) {}
        }
        classifications[classificationCount++] = c;
    }
}
void ageEstimationMenu() {
  int choice;

  do {
    printDynamicSection(
        "ARTIFACT AGE ESTIMATION",
        {"1. Estimate Artifact Age",
         "2. View All Age Estimates",
         "3. Search Age Estimate",
         "4. Update Age Estimate",
         "5. Delete Age Estimate",
         "6. Return to Main Menu"});

    choice = readValidatedInteger("Enter your choice: ", 1, 6);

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

// FORMAT ARTIFACT RECORD ID
string formatAgeRecordID(bool isRegistered, int id) {
  string prefix = isRegistered ? "AGE" : "UNAGE";
  string number = to_string(id);

  while (number.length() < 3) {
    number = "0" + number;
  }

  return prefix + number;
}

// DETECT MATCHING HISTORICAL PERIODS
vector<int> detectHistoricalPeriods(string description) {
  string text = toLowerCase(description);

  vector<vector<string>> keywords = {
      {
          "indigenous", "traditional pottery", "earthenware",
          "burial jar", "manunggul-style jar", "stone tools",
          "stone adze", "shell ornaments", "gold ornaments",
          "beads", "ancient gold", "traditional weaving",
          "precolonial", "pre-colonial", "early filipino communities",
          "baybayin inscription", "trade beads", "bronze objects",
          "iron implements", "manunggul-style design",
          "ancient stone tool", "shell ornament", "gold ornament",
          "gold ornament with traditional design",
          "beads made from shells or stones",
          "ancient pottery with documented precolonial design"
      },
      {
          "spanish colonial", "spanish inscription", "colonial coin",
          "spanish coin", "real de a ocho", "religious medallion",
          "catholic imagery", "crucifix", "rosary beads",
          "saint figurine", "church bell", "spanish ceramic",
          "majolica pottery", "porcelain trade ware", "cross symbol",
          "colonial seal", "galleon trade", "spanish-era weapon",
          "rosary", "saint image", "saint figurine",
          "spanish colonial coin", "documented spanish monarch",
          "spanish colonial seal", "religious inscription"
      },
      {
          "american colonial", "united states administration",
          "us-philippine", "american-era coin", "philippine peso",
          "commonwealth", "commonwealth-era", "english inscription",
          "american military insignia", "military buttons",
          "government seal", "school materials", "printing press",
          "colonial currency", "american-era medal", "public school",
          "thomasite", "commonwealth seal",
          "documented american-era design",
          "united states government seal",
          "identifiable markings", "documented date",
          "government-issued documents",
          "thomasite-related educational materials"
      },
      {
          "japanese invasion money", "japanese military insignia",
          "japanese government markings", "wartime ration card",
          "japanese occupation document", "japanese military equipment",
          "world war ii identification markings",
          "propaganda materials from the occupation period"
      },
      {
          "republic of the philippines marking",
          "philippine republic-era coin",
          "central bank of the philippines marking",
          "bangko sentral marking",
          "post-independence government seal",
          "documented postwar manufacturing mark",
          "dated postwar inscription", "modern philippine currency"
      }
  };

  vector<int> matches;

  for (int i = 0; i < 5; i++) {
    for (const string &keyword : keywords[i]) {
      if (text.find(keyword) != string::npos) {
        matches.push_back(i + 1);
        break;
      }
    }
  }

  return matches;
}

// CHECK AND DISPLAY DESCRIPTION VALIDATION
bool validateArtifactDescription(string description,vector<int> &matches) {
  matches = detectHistoricalPeriods(description);

  if (matches.empty()) {
    cout << "\nThe system couldn't estimate the artifact's age "
            "based on the description provided."
     << endl;
    return false;
  }

  return true;
}

// APPLY ALL MATCHING PERIOD ESTIMATES
void applyPeriodMatches(AgeEstimation &record,
                        const vector<int> &matches) {
  record.periodCount = 0;

  for (int periodChoice : matches) {
    int minimumAge = 0;
    int maximumAge = 0;

    calculateAgeRange(periodChoice, minimumAge, maximumAge);

    PeriodAgeEstimate estimate;
    estimate.periodIndex = periodChoice;
    estimate.minimumAge = minimumAge;
    estimate.maximumAge = maximumAge;

    record.periodEstimates[record.periodCount] = estimate;
    record.periodCount++;
  }
}

// CALCULATE ARTIFACT AGE RANGE
void calculateAgeRange(int periodChoice, int &minimumAge,
                       int &maximumAge) {
  int startingYear = historicalPeriods[periodChoice - 1].startingYear;
  int endingYear = historicalPeriods[periodChoice - 1].endingYear;

  minimumAge = CURRENT_YEAR - endingYear;

  if (startingYear == 0) {
    maximumAge = 0;
  } else {
    maximumAge = CURRENT_YEAR - startingYear;
  }
}

// FIND REGISTERED ARTIFACT ESTIMATE
int findAgeEstimateByArtifact(int id) {
  for (int i = 0; i < ageCount; i++) {
    if (ageRecords[i].isRegistered &&
        ageRecords[i].artifactID == id) {
      return i;
    }
  }

  return -1;
}

// FIND ESTIMATE USING ART-### OR UNR-###
int findAgeEstimateByID(string id) {
  id = toLowerCase(id);

  for (int i = 0; i < ageCount; i++) {
    if (toLowerCase(ageRecords[i].recordID) == id) {
      return i;
    }
  }

  return -1;
}

// DISPLAY ONE GROUPED AGE ESTIMATION RECORD
// DISPLAY ONE GROUPED AGE ESTIMATION RECORD

void displayAgeEstimate(int index) {

    if (index < 0 || index >= ageCount) {
        printErrorCard(
            "INVALID AGE ESTIMATION RECORD",
            "The requested age estimation record is invalid."
        );
        return;
    }

    AgeEstimation record = ageRecords[index];

    vector<string> details = {
        "Artifact Record ID: " + record.recordID,
        "Estimation Type: " +
            string(record.isRegistered ? "Registered Artifact" :
                                         "Unregistered Artifact"),
        "Artifact Name: " + record.artifactName,
        "Artifact Description: " + record.artifactDescription
    };

    for (int i = 0; i < record.periodCount; i++) {

        int periodIndex = record.periodEstimates[i].periodIndex - 1;

        if (periodIndex < 0 || periodIndex >= 5) {
            continue;
        }

        details.push_back(
            "Historical Period: " +
            historicalPeriods[periodIndex].periodName
        );

        if (historicalPeriods[periodIndex].startingYear == 0) {
            details.push_back(
                "Reference Years: Before " +
                to_string(historicalPeriods[periodIndex].endingYear)
            );
        } else {
            details.push_back(
                "Reference Years: " +
                to_string(historicalPeriods[periodIndex].startingYear) +
                " - " +
                to_string(historicalPeriods[periodIndex].endingYear)
            );
        }

        if (record.periodEstimates[i].maximumAge == 0) {
            details.push_back(
                "Estimated Age: At least " +
                to_string(record.periodEstimates[i].minimumAge) +
                " years old"
            );
        } else {
            details.push_back(
                "Estimated Age: " +
                to_string(record.periodEstimates[i].minimumAge) +
                " - " +
                to_string(record.periodEstimates[i].maximumAge) +
                " years old"
            );
        }
    }

    details.push_back(
        "Historical Reference or Evidence Basis: " +
        record.referenceBasis
    );

    details.push_back(
        "Additional Estimation Notes: " +
        record.estimationNotes
    );

    printRecordCard("ARTIFACT AGE ESTIMATION DETAILS", details);
}

// ESTIMATE ARTIFACT AGE

void estimateArtifactAge() {
    clearRememberedInputs();
    if (ageCount >= MAX_AGE_RECORDS) {
        printErrorCard("AGE ESTIMATION LIMIT REACHED", "The maximum number of age estimation records has been reached.");
        return;
    }

    clearRememberedInputs();
    int step = 0;
    int choice = 0;
    int artifactIndex = -1;
    int registeredArtifactID = 0;
    AgeEstimation newRecord{};
    vector<int> matches;

    while (step <= 4) {
        if (step == 0) {
            printRecordCard("ARTIFACT AGE ESTIMATION", {"1. Registered Artifact", "2. Unregistered Artifact", "0. Back"});
            choice = readBackInteger("Choose estimation type:");
            if (choice == 0) return;
            if (choice != 1 && choice != 2) {
                printErrorCard("INVALID SELECTION", "Please select either 1 or 2.");
                continue;
            }
            newRecord = AgeEstimation{};
            newRecord.isRegistered = (choice == 1);
            newRecord.artifactID = 0;
            artifactIndex = -1;
            registeredArtifactID = 0;
            step++;
        }
        else if (step == 1) {
            if (choice == 1) {
                if (artifactCount == 0) {
                    printErrorCard("NO REGISTERED ARTIFACTS", "Register an artifact before estimating its age.");
                    step = 0;
                    continue;
                }
                viewArtifacts();
                registeredArtifactID = readBackRecordID("Enter Registered Artifact ID (e.g., ART001):", "ART");
                if (registeredArtifactID == 0) { step--; continue; }
                artifactIndex = findArtifact(registeredArtifactID);
                if (artifactIndex == -1) {
                    printErrorCard("ARTIFACT NOT FOUND", "No artifact matched the entered Artifact ID.");
                    continue;
                }
                if (findAgeEstimateByArtifact(registeredArtifactID) != -1) {
                    printErrorCard("AGE ESTIMATION ALREADY EXISTS", "This artifact already has an age estimation record. Use Update Age Estimate to modify it.");
                    continue;
                }
                newRecord.isRegistered = true;
                newRecord.artifactID = registeredArtifactID;
                newRecord.artifactName = artifacts[artifactIndex].artifactName;
            } else {
                newRecord.isRegistered = false;
                newRecord.artifactID = 0;
                newRecord.artifactName = readBackText("Enter Artifact Name:");
                if (newRecord.artifactName == "0") { step--; continue; }
            }
            step++;
        }
        else if (step == 2) {
            newRecord.artifactDescription = readBackText(choice == 1 ? "Enter or Confirm Artifact Description:" : "Enter Artifact Description:");
            if (newRecord.artifactDescription == "0") { step--; continue; }
            matches.clear();
            if (!validateArtifactDescription(newRecord.artifactDescription, matches)) {
                printErrorCard("INVALID ARTIFACT DESCRIPTION", "The description does not contain enough information for age estimation. Please provide a clearer description.");
                continue;
            }
            applyPeriodMatches(newRecord, matches);
            step++;
        }
        else if (step == 3) {
            newRecord.referenceBasis = readBackText("Enter Historical Reference or Evidence Basis:");
            if (newRecord.referenceBasis == "0") { step--; continue; }
            step++;
        }
        else if (step == 4) {
            newRecord.estimationNotes = readBackText("Enter Additional Estimation Notes:");
            if (newRecord.estimationNotes == "0") { step--; continue; }
            if (newRecord.isRegistered) {
                newRecord.recordID = formatAgeRecordID(true, nextRegisteredAgeID++);
                if (artifactIndex != -1) {
                    artifacts[artifactIndex].discoveryDescription = newRecord.artifactDescription;
                    saveArtifacts();
                }
            } else {
                newRecord.recordID = formatAgeRecordID(false, nextUnregisteredArtifactID++);
            }
            ageRecords[ageCount++] = newRecord;
            saveAgeEstimates();
            printSuccessCard("AGE ESTIMATION SAVED", "The age estimation record has been successfully saved.");
            displayAgeEstimate(ageCount - 1);
            return;
        }
    }
}

// VIEW ALL AGE ESTIMATES

void viewAgeEstimates() {
    if (ageCount == 0) {
        printInfoCard("AGE ESTIMATION RECORDS", "No age estimation records are available.");
        return;
    }

    vector<string> details;
    for (int i = 0; i < ageCount; ++i) {
        if (i > 0) details.push_back("----------------------------------------");
        const AgeEstimation& record = ageRecords[i];
        details.push_back("AGE ESTIMATION " + to_string(i + 1));
        details.push_back("Artifact Record ID: " + record.recordID);
        details.push_back(string("Estimation Type: ") + (record.isRegistered ? "Registered Artifact" : "Unregistered Artifact"));
        details.push_back("Artifact Name: " + record.artifactName);
        details.push_back("Artifact Description: " + record.artifactDescription);
        for (int j = 0; j < record.periodCount; ++j) {
            int periodIndex = record.periodEstimates[j].periodIndex - 1;
            if (periodIndex < 0 || periodIndex >= 5) continue;
            details.push_back("Historical Period: " + historicalPeriods[periodIndex].periodName);
            if (historicalPeriods[periodIndex].startingYear == 0)
                details.push_back("Reference Years: Before " + to_string(historicalPeriods[periodIndex].endingYear));
            else
                details.push_back("Reference Years: " + to_string(historicalPeriods[periodIndex].startingYear) + " - " + to_string(historicalPeriods[periodIndex].endingYear));
            if (record.periodEstimates[j].maximumAge == 0)
                details.push_back("Estimated Age: At least " + to_string(record.periodEstimates[j].minimumAge) + " years old");
            else
                details.push_back("Estimated Age: " + to_string(record.periodEstimates[j].minimumAge) + " - " + to_string(record.periodEstimates[j].maximumAge) + " years old");
        }
        details.push_back("Historical Reference or Evidence Basis: " + record.referenceBasis);
        details.push_back("Additional Estimation Notes: " + record.estimationNotes);
    }
    printDynamicSection("ARTIFACT AGE ESTIMATES (" + to_string(ageCount) + ")", details);
}

// SEARCH AGE ESTIMATE

void searchAgeEstimate() {

    string id = readBackText("Enter Artifact Record ID to Search:");

    if (id == "0") {
        return;
    }

    int index = findAgeEstimateByID(id);

    if (index == -1) {
        printErrorCard(
            "AGE ESTIMATION NOT FOUND",
            "No age estimation record matched the entered Artifact Record ID."
        );
        return;
    }

    pendingRecordNotice = "The age estimation record has been successfully found.";
    displayAgeEstimate(index);
}


// UPDATE AGE ESTIMATION

void updateAgeEstimate() {
    clearRememberedInputs();
    int step = 0;
    string id;
    int index = -1;
    AgeEstimation updatedRecord{};
    vector<int> matches;

    while (step <= 3) {
        if (step == 0) {
            id = readBackText("Enter Artifact Record ID to Update:");
            if (id == "0") return;
            index = findAgeEstimateByID(id);
            if (index == -1) {
                printErrorCard("AGE ESTIMATION NOT FOUND", "No age estimation record matched the entered Artifact Record ID.");
                continue;
            }
            updatedRecord = ageRecords[index];
            printInfoCard("CURRENT ARTIFACT DESCRIPTION", updatedRecord.artifactDescription);
            step++;
        }
        else if (step == 1) {
            updatedRecord.artifactDescription = readBackText("Enter Updated Artifact Description:");
            if (updatedRecord.artifactDescription == "0") { step--; continue; }
            matches.clear();
            if (!validateArtifactDescription(updatedRecord.artifactDescription, matches)) {
                printErrorCard("INVALID ARTIFACT DESCRIPTION", "Please provide a valid artifact description.");
                continue;
            }
            applyPeriodMatches(updatedRecord, matches);
            step++;
        }
        else if (step == 2) {
            updatedRecord.referenceBasis = readBackText("Enter Updated Historical Reference or Evidence Basis:");
            if (updatedRecord.referenceBasis == "0") { step--; continue; }
            step++;
        }
        else if (step == 3) {
            updatedRecord.estimationNotes = readBackText("Enter Updated Additional Estimation Notes:");
            if (updatedRecord.estimationNotes == "0") { step--; continue; }
            if (updatedRecord.isRegistered) {
                int artifactIndex = findArtifact(updatedRecord.artifactID);
                if (artifactIndex != -1) {
                    artifacts[artifactIndex].discoveryDescription = updatedRecord.artifactDescription;
                    saveArtifacts();
                }
            }
            ageRecords[index] = updatedRecord;
            saveAgeEstimates();
            printSuccessCard("AGE ESTIMATION UPDATED", "The age estimation record has been successfully updated.");
            displayAgeEstimate(index);
            return;
        }
    }
}


// DELETE AGE ESTIMATION RECORD

void deleteAgeEstimate() {
    clearRememberedInputs();
    while (true) {
        string id = readBackText("Enter Artifact Record ID to Delete:");
        if (id == "0") return;

        int index = findAgeEstimateByID(id);
        if (index == -1) {
            printErrorCard("AGE ESTIMATION NOT FOUND", "No age estimation record matched the entered Artifact Record ID.");
            continue;
        }

        displayAgeEstimate(index);
        char confirmation = readBackConfirmation(
            "Are you sure you want to delete this entire age estimation record? (Y/N): ");
        if (confirmation == 'B') continue;
        if (confirmation == 'N') {
            printInfoCard("DELETION CANCELLED", "The age estimation record was not deleted.");
            return;
        }

        for (int i = index; i < ageCount - 1; ++i) ageRecords[i] = ageRecords[i + 1];
        --ageCount;
        saveAgeEstimates();
        printSuccessCard("AGE ESTIMATION DELETED", "The age estimation record has been successfully deleted.");
        return;
    }
}


// SAVE AGE ESTIMATION RECORDS
void saveAgeEstimates() {
  ofstream file("age_estimates.txt");

  if (!file.is_open()) {
    cout << "\nError: Unable to save age estimation records." << endl;
    return;
  }

  file << nextRegisteredAgeID << "|" << nextUnregisteredArtifactID << "\n";

  for (int i = 0; i < ageCount; i++) {
    AgeEstimation record = ageRecords[i];

    file << record.recordID << "|"
         << record.isRegistered << "|"
         << record.artifactID << "|"
         << record.artifactName << "|"
         << record.artifactDescription << "|"
         << record.periodCount;

    for (int j = 0; j < record.periodCount; j++) {
      file << "|" << record.periodEstimates[j].periodIndex
           << "|" << record.periodEstimates[j].minimumAge
           << "|" << record.periodEstimates[j].maximumAge;
    }

    file << "|" << record.referenceBasis
         << "|" << record.estimationNotes << "\n";
  }

  file.close();
}

// LOAD AGE ESTIMATION RECORDS
void loadAgeEstimates() {
  ifstream file("age_estimates.txt");

  if (!file.is_open()) {
    return;
  }

  string line;
  ageCount = 0;
  nextRegisteredAgeID = 1;
  nextUnregisteredArtifactID = 1;

  // Read both counters in the new format; retain compatibility with the old
  // file, which stored only the unregistered counter.
  if (getline(file, line)) {
    size_t separator = line.find('|');
    if (separator != string::npos) {
      try { nextRegisteredAgeID = max(1, stoi(line.substr(0, separator))); } catch (...) {}
      try { nextUnregisteredArtifactID = max(1, stoi(line.substr(separator + 1))); } catch (...) {}
    } else {
      try { nextUnregisteredArtifactID = max(1, stoi(line)); } catch (...) {}
    }
  }

  while (getline(file, line) && ageCount < MAX_AGE_RECORDS) {
    stringstream ss(line);
    AgeEstimation record{};

    string registeredText;
    string artifactIDText;
    string periodCountText;

    getline(ss, record.recordID, '|');
    getline(ss, registeredText, '|');
    getline(ss, artifactIDText, '|');
    getline(ss, record.artifactName, '|');
    getline(ss, record.artifactDescription, '|');
    getline(ss, periodCountText, '|');

    try {
      record.isRegistered = (stoi(registeredText) != 0);
      record.artifactID = stoi(artifactIDText);
      record.periodCount = stoi(periodCountText);
    } catch (...) {
      continue;
    }

    if (record.periodCount < 1 || record.periodCount > 5) {
      continue;
    }

    bool validRecord = true;

    for (int j = 0; j < record.periodCount; j++) {
      string periodText;
      string minimumText;
      string maximumText;

      getline(ss, periodText, '|');
      getline(ss, minimumText, '|');
      getline(ss, maximumText, '|');

      try {
        record.periodEstimates[j].periodIndex = stoi(periodText);
        record.periodEstimates[j].minimumAge = stoi(minimumText);
        record.periodEstimates[j].maximumAge = stoi(maximumText);

        if (record.periodEstimates[j].periodIndex < 1 ||
            record.periodEstimates[j].periodIndex > 5) {
          validRecord = false;
        }
      } catch (...) {
        validRecord = false;
      }
    }

    if (!validRecord) {
      continue;
    }

    getline(ss, record.referenceBasis, '|');
    getline(ss, record.estimationNotes);

    ageRecords[ageCount] = record;
    ageCount++;

    // Recover counters from existing IDs so deleted IDs are not reused.
    if (record.recordID.rfind("AGE", 0) == 0) {
      try {
        int savedID = stoi(record.recordID.substr(3));
        nextRegisteredAgeID = max(nextRegisteredAgeID, savedID + 1);
      } catch (...) {}
    } else if (record.recordID.rfind("UNAGE", 0) == 0) {
      try {
        int savedID = stoi(record.recordID.substr(5));
        nextUnregisteredArtifactID = max(nextUnregisteredArtifactID, savedID + 1);
      } catch (...) {}
    } else if (record.recordID.rfind("UNR-", 0) == 0) {
      // Migrate legacy unregistered IDs without changing the existing record.
      try {
        int savedID = stoi(record.recordID.substr(4));
        nextUnregisteredArtifactID = max(nextUnregisteredArtifactID, savedID + 1);
      } catch (...) {}
    }
  }

  file.close();
}

// EXCAVATION TEAM MENU

void ExcavationTeamManagement() {

    int choice;

    do {

        printDynamicSection(
            "EXCAVATION TEAM MANAGEMENT",
            {
                "[1] Register Team Member",
                "[2] View Team Members",
                "[3] Search Team Member",
                "[4] Update Team Member",
                "[5] Delete Team Member",
                "[6] Return to User Menu"
            }
        );

        choice = readValidatedInteger("Enter your choice: ", 1, 6);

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
                printInfoCard(
                    "RETURNING TO USER MENU",
                    "You are being returned to the User Menu."
                );
                break;

            default:
                printErrorCard(
                    "INVALID MENU SELECTION",
                    "Please select a valid option from 1 to 6."
                );
        }

    } while (choice != 6);
}


void registerTeamMember() {
    clearRememberedInputs();

    ExcavationTeam member{};

    printDynamicSection(
        "REGISTER TEAM MEMBER",
        {
            "Enter the required information below.",
            "Complete all fields to register a team member."
        }
    );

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

            printInfoCard(
                "AVAILABLE EXCAVATION SITES",
                "Select the excavation site where this member will be assigned."
            );

            viewSites();

            member.siteID =
                readBackText("Enter Excavation Site ID:");

            if (member.siteID == "0") {
                step--;
                continue;
            }

            if (findSite(member.siteID) == -1) {

                printErrorCard(
                    "INVALID EXCAVATION SITE",
                    "The entered Site ID does not exist. Please try again."
                );

                continue;
            }

            member.teamMemberID = string("TEM") +
                (nextTeamID < 10 ? "00" :
                 nextTeamID < 100 ? "0" : "") +
                to_string(nextTeamID);

            nextTeamID++;

            excavationTeam.push_back(member);
            saveTeamMembers();

            printSuccessCard(
                "TEAM MEMBER REGISTERED",
                "The team member has been successfully registered."
            );

            printRecordCard(
                "REGISTERED TEAM MEMBER DETAILS",
                {
                    "Team Member ID: " + member.teamMemberID,
                    "Member Name: " + member.memberName,
                    "Contact Information: " + member.contactInformation,
                    "Assigned Role: " + member.assignedRole,
                    "Excavation Site ID: " + member.siteID
                }
            );

            return;
        }
    }
}


void viewTeamMembers() {
    if (excavationTeam.empty()) {
        printInfoCard("EXCAVATION TEAM RECORDS", "No team members have been recorded yet.");
        return;
    }

    vector<string> details;
    for (size_t i = 0; i < excavationTeam.size(); ++i) {
        if (i > 0) details.push_back("----------------------------------------");
        details.push_back("TEAM MEMBER " + to_string(i + 1));
        details.push_back("Team Member ID: " + excavationTeam[i].teamMemberID);
        details.push_back("Member Name: " + excavationTeam[i].memberName);
        details.push_back("Contact Information: " + excavationTeam[i].contactInformation);
        details.push_back("Assigned Role: " + excavationTeam[i].assignedRole);
        details.push_back("Excavation Site ID: " + excavationTeam[i].siteID);
    }
    printDynamicSection("EXCAVATION TEAM MEMBERS (" + to_string(excavationTeam.size()) + ")", details);
}

int findExcavationTeamMember(string id) {

  for (size_t i = 0; i < excavationTeam.size(); i++) {

    if (excavationTeam[i].teamMemberID == id) {
      return i;
    }
  }

  return -1;
}

void searchTeamMember() {

    string id = readBackText("Enter Team Member ID to Search:");

    if (id == "0") {
        return;
    }

    int index = findExcavationTeamMember(id);

    if (index == -1) {

        printErrorCard(
            "TEAM MEMBER NOT FOUND",
            "No team member matched the entered Team Member ID."
        );

        return;
    }

    pendingRecordNotice = "The team member has been successfully found.";
    printRecordCard(
        "TEAM MEMBER DETAILS",
        {
            "Team Member ID: " + excavationTeam[index].teamMemberID,
            "Member Name: " + excavationTeam[index].memberName,
            "Contact Information: " + excavationTeam[index].contactInformation,
            "Assigned Role: " + excavationTeam[index].assignedRole,
            "Excavation Site ID: " + excavationTeam[index].siteID
        }
    );
}

// UPDATE TEAM MEMBERS
void updateTeamMember() {
    clearRememberedInputs();

    printDynamicSection(
        "UPDATE TEAM MEMBER",
        {
            "Enter the Team Member ID you want to update.",
            "You may go back to the previous input."
        }
    );

    int step = 0;
    int index = -1;

    string id;
    ExcavationTeam updatedMember{};

    while (step <= 4) {

        if (step == 0) {

            id = readBackText("Enter Team Member ID to Update:");

            if (id == "0") {
                return;
            }

            index = findExcavationTeamMember(id);

            if (index == -1) {

                printErrorCard(
                    "TEAM MEMBER NOT FOUND",
                    "No team member matched the entered Team Member ID."
                );

                continue;
            }

            updatedMember = excavationTeam[index];

            printRecordCard(
                "CURRENT TEAM MEMBER DETAILS",
                {
                    "Team Member ID: " + updatedMember.teamMemberID,
                    "Member Name: " + updatedMember.memberName,
                    "Contact Information: " + updatedMember.contactInformation,
                    "Assigned Role: " + updatedMember.assignedRole,
                    "Excavation Site ID: " + updatedMember.siteID
                }
            );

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

            printInfoCard(
                "AVAILABLE EXCAVATION SITES",
                "Select the updated excavation site assignment."
            );

            viewSites();

            updatedMember.siteID =
                readBackText("Enter New Excavation Site ID:");

            if (updatedMember.siteID == "0") {
                step--;
                continue;
            }

            if (findSite(updatedMember.siteID) == -1) {

                printErrorCard(
                    "INVALID EXCAVATION SITE",
                    "The entered Site ID does not exist. Please try again."
                );

                continue;
            }

            excavationTeam[index] = updatedMember;
            saveTeamMembers();

            printSuccessCard(
                "TEAM MEMBER UPDATED",
                "The team member record has been successfully updated."
            );

            printRecordCard(
                "UPDATED TEAM MEMBER DETAILS",
                {
                    "Team Member ID: " + updatedMember.teamMemberID,
                    "Member Name: " + updatedMember.memberName,
                    "Contact Information: " + updatedMember.contactInformation,
                    "Assigned Role: " + updatedMember.assignedRole,
                    "Excavation Site ID: " + updatedMember.siteID
                }
            );

            return;
        }
    }
}

// DELETE TEAM MEMBERS
void deleteTeamMember() {
    clearRememberedInputs();

    while (true) {

        string id = readBackText("Enter Team Member ID to Delete:");

        if (id == "0") {
            return;
        }

        int index = findExcavationTeamMember(id);

        if (index == -1) {

            printErrorCard(
                "TEAM MEMBER NOT FOUND",
                "No team member matched the entered Team Member ID."
            );

            continue;
        }

        printRecordCard(
            "TEAM MEMBER SELECTED FOR DELETION",
            {
                "Team Member ID: " + excavationTeam[index].teamMemberID,
                "Member Name: " + excavationTeam[index].memberName,
                "Contact Information: " + excavationTeam[index].contactInformation,
                "Assigned Role: " + excavationTeam[index].assignedRole,
                "Excavation Site ID: " + excavationTeam[index].siteID
            }
        );

        char confirmation = readBackConfirmation(
            "Are you sure you want to delete this team member? (Y/N): "
        );

        if (confirmation == 'B') {
            continue;
        }

        if (confirmation == 'N') {

            printInfoCard(
                "DELETION CANCELLED",
                "The team member record was not deleted."
            );

            return;
        }

        excavationTeam.erase(excavationTeam.begin() + index);
        saveTeamMembers();

        printSuccessCard(
            "TEAM MEMBER DELETED",
            "The team member record has been successfully deleted."
        );

        return;
    }
}

// PRESERVATION MANAGEMENT MENU

void preservationMenu() {

    int choice;

    do {

        printDynamicSection(
            "PRESERVATION MANAGEMENT",
            {
                "[1] Add Preservation Record",
                "[2] View All Preservation Records",
                "[3] Search Preservation Record",
                "[4] Update Preservation Record",
                "[5] Delete Preservation Record",
                "[6] Return to Main Menu"
            }
        );

        choice = readValidatedInteger("Enter your choice: ", 1, 6);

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
                printInfoCard(
                    "RETURNING TO MAIN MENU",
                    "You are being returned to the Main Menu."
                );
                break;

            default:
                printErrorCard(
                    "INVALID MENU SELECTION",
                    "Please select a valid option from 1 to 6."
                );
        }

    } while (choice != 6);
}

// ADD PRESERVATION RECORD

void addPreservationRecord() {
    clearRememberedInputs();

    if (artifactCount == 0) {

        printErrorCard(
            "NO REGISTERED ARTIFACTS",
            "Please register an artifact before adding a preservation record."
        );

        return;
    }

    if (preservationCount >= MAX_PRESERVATION) {

        printErrorCard(
            "PRESERVATION RECORD LIMIT REACHED",
            "The maximum number of preservation records has been reached."
        );

        return;
    }

    PreservationRecord newRecord{};

    printDynamicSection(
        "ADD PRESERVATION RECORD",
        {
            "Enter the required preservation information.",
            "Complete all fields to create a record."
        }
    );

    int step = 0;

    while (step <= 6) {

        if (step == 0) {

            printInfoCard(
                "REGISTERED ARTIFACTS",
                "Select the artifact that requires preservation."
            );

            viewArtifacts();

            int artifactID = readBackRecordID("Enter Artifact ID (e.g., ART001):", "ART");

            if (artifactID == 0) {
                return;
            }

            int artifactIndex = findArtifact(artifactID);

            if (artifactIndex == -1) {

                printErrorCard(
                    "ARTIFACT NOT FOUND",
                    "The entered Artifact ID does not exist. Please try again."
                );

                continue;
            }

            newRecord.artifactID = artifactID;
            newRecord.preservationID = nextPreservationID;

            printInfoCard(
                "SELECTED ARTIFACT",
                "Artifact Name: " + artifacts[artifactIndex].artifactName
            );

            step++;
        }

        else if (step == 1) {

            newRecord.preservationActivity =
                readBackText("Enter Preservation Activity:");

            if (newRecord.preservationActivity == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            newRecord.preservationMethod =
                readBackText("Enter Preservation Method:");

            if (newRecord.preservationMethod == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            newRecord.responsiblePerson =
                readValidatedName("Enter Responsible Person:");

            if (newRecord.responsiblePerson == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            newRecord.preservationDate =
                readBackDate("Enter Preservation Date:");

            if (newRecord.preservationDate == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 5) {

            newRecord.nextMonitoringDate =
                readBackDate("Enter Next Monitoring Date:", true);

            if (newRecord.nextMonitoringDate == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 6) {

            printRecordCard(
                "PRESERVATION STATUS OPTIONS",
                {
                    "1. Planned",
                    "2. Ongoing",
                    "3. Completed"
                }
            );

            int statusChoice =
                readBackInteger("Select Preservation Status:");

            if (statusChoice == 0) {
                step--;
                continue;
            }

            if (statusChoice < 1 || statusChoice > 3) {

                printErrorCard(
                    "INVALID PRESERVATION STATUS",
                    "Please select a status from 1 to 3."
                );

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
            savePreservationRecords();

            printSuccessCard(
                "PRESERVATION RECORD ADDED",
                "The preservation record has been successfully created."
            );

            displayPreservationRecord(preservationCount - 1);

            return;
        }
    }
}
    

// DISPLAY PRESERVATION RECORD

void displayPreservationRecord(int index) {

    if (index < 0 || index >= preservationCount) {

        printErrorCard(
            "INVALID PRESERVATION RECORD",
            "The requested preservation record is invalid."
        );

        return;
    }

    int artifactIndex =
        findArtifact(preservationRecords[index].artifactID);

    string artifactName = "Unknown or unavailable";

    if (artifactIndex != -1) {
        artifactName = artifacts[artifactIndex].artifactName;
    }

    printRecordCard(
        "PRESERVATION RECORD DETAILS",
        {
            "Preservation ID: " +
                formatRecordID("PRS", preservationRecords[index].preservationID),

            "Artifact ID: " +
                formatRecordID("ART", preservationRecords[index].artifactID),

            "Artifact Name: " + artifactName,

            "Preservation Activity: " +
                preservationRecords[index].preservationActivity,

            "Preservation Method: " +
                preservationRecords[index].preservationMethod,

            "Responsible Person: " +
                preservationRecords[index].responsiblePerson,

            "Preservation Date: " +
                preservationRecords[index].preservationDate,

            "Next Monitoring Date: " +
                preservationRecords[index].nextMonitoringDate,

            "Preservation Status: " +
                preservationRecords[index].preservationStatus
        }
    );
}

// VIEW ALL PRESERVATION RECORDS

void viewPreservationRecords() {
    if (preservationCount == 0) {
        printInfoCard("PRESERVATION RECORDS", "No preservation records are currently available.");
        return;
    }

    vector<string> details;
    for (int i = 0; i < preservationCount; ++i) {
        if (i > 0) details.push_back("----------------------------------------");
        int artifactIndex = findArtifact(preservationRecords[i].artifactID);
        string artifactName = artifactIndex == -1 ? "Unknown or unavailable" : artifacts[artifactIndex].artifactName;
        details.push_back("PRESERVATION RECORD " + to_string(i + 1));
        details.push_back("Preservation ID: " + formatRecordID("PRS", preservationRecords[i].preservationID));
        details.push_back("Artifact ID: " + formatRecordID("ART", preservationRecords[i].artifactID));
        details.push_back("Artifact Name: " + artifactName);
        details.push_back("Preservation Activity: " + preservationRecords[i].preservationActivity);
        details.push_back("Preservation Method: " + preservationRecords[i].preservationMethod);
        details.push_back("Responsible Person: " + preservationRecords[i].responsiblePerson);
        details.push_back("Preservation Date: " + preservationRecords[i].preservationDate);
        details.push_back("Next Monitoring Date: " + preservationRecords[i].nextMonitoringDate);
        details.push_back("Preservation Status: " + preservationRecords[i].preservationStatus);
    }
    printDynamicSection("PRESERVATION RECORDS (" + to_string(preservationCount) + ")", details);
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

    int id = readBackRecordID("Enter Preservation ID to Search (e.g., PRS001):", "PRS");

    if (id == 0) {
        return;
    }

    int index = findPreservationRecord(id);

    if (index == -1) {

        printErrorCard(
            "PRESERVATION RECORD NOT FOUND",
            "No preservation record matched the entered Preservation ID."
        );

        return;
    }

    pendingRecordNotice = "The preservation record has been successfully found.";
    displayPreservationRecord(index);
}

// UPDATE PRESERVATION RECORD

void updatePreservationRecord() {
    clearRememberedInputs();

    printDynamicSection(
        "UPDATE PRESERVATION RECORD",
        {
            "Enter the Preservation ID you want to update.",
            "You may return to the previous input."
        }
    );

    int step = 0;
    int index = -1;

    int id;
    PreservationRecord updatedRecord{};

    while (step <= 6) {

        if (step == 0) {

            id = readBackRecordID("Enter Preservation ID to Update (e.g., PRS001):", "PRS");

            if (id == 0) {
                return;
            }

            index = findPreservationRecord(id);

            if (index == -1) {

                printErrorCard(
                    "PRESERVATION RECORD NOT FOUND",
                    "No preservation record matched the entered Preservation ID."
                );

                continue;
            }

            updatedRecord = preservationRecords[index];

            printInfoCard(
                "CURRENT PRESERVATION RECORD",
                "The selected preservation record is ready to be updated."
            );

            displayPreservationRecord(index);

            step++;
        }

        else if (step == 1) {

            updatedRecord.preservationActivity =
                readBackText("Enter New Preservation Activity:");

            if (updatedRecord.preservationActivity == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            updatedRecord.preservationMethod =
                readBackText("Enter New Preservation Method:");

            if (updatedRecord.preservationMethod == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            updatedRecord.responsiblePerson =
                readValidatedName("Enter New Responsible Person:");

            if (updatedRecord.responsiblePerson == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            updatedRecord.preservationDate =
                readBackDate("Enter New Preservation Date:");

            if (updatedRecord.preservationDate == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 5) {

            updatedRecord.nextMonitoringDate =
                readBackDate("Enter New Monitoring Date:", true);

            if (updatedRecord.nextMonitoringDate == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 6) {

            printRecordCard(
                "PRESERVATION STATUS OPTIONS",
                {
                    "1. Planned",
                    "2. Ongoing",
                    "3. Completed"
                }
            );

            int statusChoice = readBackInteger("Select New Status:");

            if (statusChoice == 0) {
                step--;
                continue;
            }

            if (statusChoice < 1 || statusChoice > 3) {

                printErrorCard(
                    "INVALID PRESERVATION STATUS",
                    "Please select a status from 1 to 3."
                );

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
            savePreservationRecords();

            printSuccessCard(
                "PRESERVATION RECORD UPDATED",
                "The preservation record has been successfully updated."
            );

            displayPreservationRecord(index);

            return;
        }
    }
}
  
// DELETE PRESERVATION RECORD

void deletePreservationRecord() {
    clearRememberedInputs();

    while (true) {

        int id = readBackRecordID("Enter Preservation ID to Delete (e.g., PRS001):", "PRS");

        if (id == 0) {
            return;
        }

        int index = findPreservationRecord(id);

        if (index == -1) {

            printErrorCard(
                "PRESERVATION RECORD NOT FOUND",
                "No preservation record matched the entered Preservation ID."
            );

            continue;
        }

        printRecordCard(
            "PRESERVATION RECORD SELECTED FOR DELETION",
            {
                "Preservation ID: " +
                    formatRecordID("PRS", preservationRecords[index].preservationID),

                "Artifact ID: " +
                    formatRecordID("ART", preservationRecords[index].artifactID),

                "Preservation Activity: " +
                    preservationRecords[index].preservationActivity,

                "Preservation Method: " +
                    preservationRecords[index].preservationMethod,

                "Responsible Person: " +
                    preservationRecords[index].responsiblePerson,

                "Preservation Status: " +
                    preservationRecords[index].preservationStatus
            }
        );

        char confirmation = readBackConfirmation(
            "Are you sure you want to delete this record? (Y/N): "
        );

        if (confirmation == 'B') {
            continue;
        }

        if (confirmation == 'N') {

            printInfoCard(
                "DELETION CANCELLED",
                "The preservation record was not deleted."
            );

            return;
        }

        for (int i = index; i < preservationCount - 1; i++) {
            preservationRecords[i] = preservationRecords[i + 1];
        }

        preservationCount--;
        savePreservationRecords();

        printSuccessCard(
            "PRESERVATION RECORD DELETED",
            "The preservation record has been successfully deleted."
        );

        return;
    }
}

// RESTORATION AND MUSEUM MANAGEMENT MENU

void restorationMuseumMenu() {

    int choice;

    do {

        printDynamicSection(
            "RESTORATION AND MUSEUM MANAGEMENT",
            {
                "FACILITY AND MUSEUM RECORDS",
                "[1] Register Facility or Museum",
                "[2] View All Facilities and Museums",
                "[3] Search Facility or Museum",
                "[4] Update Facility Information",
                "[5] Delete Facility Record",
                "",
                "ARTIFACT TRANSFERS",
                "[6] Record Artifact Transfer",
                "[7] View All Artifact Transfers",
                "[8] Search Artifact Transfer",
                "[9] Return to Admin Menu"
            }
        );

        choice = readValidatedInteger("Enter your choice: ", 1, 9);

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
                printInfoCard(
                    "RETURNING TO ADMIN MENU",
                    "You are being returned to the Admin Menu."
                );
                break;

            default:
                printErrorCard(
                    "INVALID MENU SELECTION",
                    "Please select a valid option from 1 to 9."
                );
        }

    } while (choice != 9);
}

// REGISTER FACILITY OR MUSEUM

void registerFacility() {
    clearRememberedInputs();

    if (facilityCount >= MAX_FACILITIES) {

        printErrorCard(
            "FACILITY LIMIT REACHED",
            "The maximum number of facility records has been reached."
        );

        return;
    }

    HeritageFacility newFacility{};

    printDynamicSection(
        "REGISTER FACILITY OR MUSEUM",
        {
            "Enter the required institution information.",
            "Complete all fields to register the institution."
        }
    );

    int step = 0;

    while (step <= 5) {

        if (step == 0) {

            printRecordCard(
                "INSTITUTION TYPE OPTIONS",
                {
                    "1. Restoration Facility",
                    "2. Museum"
                }
            );

            int typeChoice =
                readBackInteger("Select Institution Type:");

            if (typeChoice == 0) {
                return;
            }

            if (typeChoice < 1 || typeChoice > 2) {

                printErrorCard(
                    "INVALID INSTITUTION TYPE",
                    "Please select either 1 or 2."
                );

                continue;
            }

            if (typeChoice == 1) {
                newFacility.facilityType = "Restoration Facility";
            } else {
                newFacility.facilityType = "Museum";
            }

            step++;
        }

        else if (step == 1) {

            newFacility.facilityName =
                readBackText("Enter Institution Name:");

            if (newFacility.facilityName == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            newFacility.location =
                readBackText("Enter Location:");

            if (newFacility.location == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            newFacility.contactPerson =
                readValidatedName("Enter Contact Person:");

            if (newFacility.contactPerson == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            newFacility.contactNumber =
                readBackDigits("Enter Contact Number:");

            if (newFacility.contactNumber == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 5) {

            newFacility.services =
                readBackText("Enter Services or Facilities Offered:");

            if (newFacility.services == "0") {
                step--;
                continue;
            }

            newFacility.facilityID = nextFacilityID;

            facilities[facilityCount] = newFacility;

            facilityCount++;
            nextFacilityID++;
            saveFacilities();

            printSuccessCard(
                "INSTITUTION REGISTERED",
                "The facility or museum has been successfully registered."
            );

            displayFacility(facilityCount - 1);

            return;
        }
    }
}

// DISPLAY FACILITY OR MUSEUM

void displayFacility(int index) {

    if (index < 0 || index >= facilityCount) {

        printErrorCard(
            "INVALID FACILITY RECORD",
            "The requested facility record is invalid."
        );

        return;
    }

    printRecordCard(
        "FACILITY AND MUSEUM DETAILS",
        {
            "Facility ID: " +
                formatRecordID("FAC", facilities[index].facilityID),

            "Institution Name: " +
                facilities[index].facilityName,

            "Institution Type: " +
                facilities[index].facilityType,

            "Location: " +
                facilities[index].location,

            "Contact Person: " +
                facilities[index].contactPerson,

            "Contact Number: " +
                facilities[index].contactNumber,

            "Services Offered: " +
                facilities[index].services
        }
    );
}

// VIEW ALL FACILITIES AND MUSEUMS

void viewFacilities() {
    if (facilityCount == 0) {
        printInfoCard("FACILITY AND MUSEUM RECORDS", "No registered facilities or museums are currently available.");
        return;
    }

    vector<string> details;
    for (int i = 0; i < facilityCount; ++i) {
        if (i > 0) details.push_back("----------------------------------------");
        details.push_back("FACILITY " + to_string(i + 1));
        details.push_back("Facility ID: " + formatRecordID("FAC", facilities[i].facilityID));
        details.push_back("Institution Name: " + facilities[i].facilityName);
        details.push_back("Institution Type: " + facilities[i].facilityType);
        details.push_back("Location: " + facilities[i].location);
        details.push_back("Contact Person: " + facilities[i].contactPerson);
        details.push_back("Contact Number: " + facilities[i].contactNumber);
        details.push_back("Services Offered: " + facilities[i].services);
    }
    printDynamicSection("FACILITIES AND MUSEUMS (" + to_string(facilityCount) + ")", details);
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

    int id = readBackRecordID("Enter Facility ID to Search (e.g., FAC001):", "FAC");

    if (id == 0) {
        return;
    }

    int index = findFacility(id);

    if (index == -1) {

        printErrorCard(
            "FACILITY NOT FOUND",
            "No facility or museum matched the entered Facility ID."
        );

        return;
    }

    pendingRecordNotice = "The facility or museum has been successfully found.";
    displayFacility(index);
}

// UPDATE FACILITY INFORMATION

void updateFacility() {
    clearRememberedInputs();

    printDynamicSection(
        "UPDATE FACILITY INFORMATION",
        {
            "Enter the Facility ID you want to update.",
            "You may return to the previous input."
        }
    );

    int step = 0;
    int index = -1;
    int id;

    HeritageFacility updatedFacility{};

    while (step <= 5) {

        if (step == 0) {

            id = readBackRecordID("Enter Facility ID to Update (e.g., FAC001):", "FAC");

            if (id == 0) {
                return;
            }

            index = findFacility(id);

            if (index == -1) {

                printErrorCard(
                    "FACILITY NOT FOUND",
                    "No facility record matched the entered ID. Please try again."
                );

                continue;
            }

            updatedFacility = facilities[index];

            printInfoCard(
                "CURRENT FACILITY RECORD",
                "The selected institution is ready to be updated."
            );

            displayFacility(index);

            step++;
        }

        else if (step == 1) {

            updatedFacility.facilityName =
                readBackText("Enter New Institution Name:");

            if (updatedFacility.facilityName == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 2) {

            updatedFacility.location =
                readBackText("Enter New Location:");

            if (updatedFacility.location == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            updatedFacility.contactPerson =
                readValidatedName("Enter New Contact Person:");

            if (updatedFacility.contactPerson == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            updatedFacility.contactNumber =
                readBackDigits("Enter New Contact Number:");

            if (updatedFacility.contactNumber == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 5) {

            updatedFacility.services =
                readBackText("Enter New Services Offered:");

            if (updatedFacility.services == "0") {
                step--;
                continue;
            }

            facilities[index] = updatedFacility;
            saveFacilities();

            printSuccessCard(
                "FACILITY INFORMATION UPDATED",
                "The institution information has been successfully updated."
            );

            displayFacility(index);

            return;
        }
    }
}

// DELETE FACILITY RECORD

void deleteFacility() {
    clearRememberedInputs();

    while (true) {

        int id = readBackRecordID("Enter Facility ID to Delete (e.g., FAC001):", "FAC");

        if (id == 0) {
            return;
        }

        int index = findFacility(id);

        if (index == -1) {

            printErrorCard(
                "FACILITY NOT FOUND",
                "No facility record matched the entered ID. Please try again."
            );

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

            printErrorCard(
                "FACILITY DELETION BLOCKED",
                "This facility is linked to an artifact transfer record. "
                "It cannot be deleted."
            );

            return;
        }

        printRecordCard(
            "FACILITY SELECTED FOR DELETION",
            {
                "Facility ID: " +
                    formatRecordID("FAC", facilities[index].facilityID),

                "Institution Name: " +
                    facilities[index].facilityName,

                "Institution Type: " +
                    facilities[index].facilityType,

                "Location: " +
                    facilities[index].location,

                "Contact Person: " +
                    facilities[index].contactPerson
            }
        );

        char confirmation = readBackConfirmation(
            "Are you sure you want to delete this facility? (Y/N): "
        );

        if (confirmation == 'B') {
            continue;
        }

        if (confirmation == 'N') {

            printInfoCard(
                "DELETION CANCELLED",
                "The facility record was not deleted."
            );

            return;
        }

        for (int i = index; i < facilityCount - 1; i++) {
            facilities[i] = facilities[i + 1];
        }

        facilityCount--;
        saveFacilities();

        printSuccessCard(
            "FACILITY RECORD DELETED",
            "The facility record has been successfully deleted."
        );

        return;
    }
}

// RECORD ARTIFACT TRANSFER

void recordArtifactTransfer() {
    clearRememberedInputs();

    if (artifactCount == 0) {

        printErrorCard(
            "NO REGISTERED ARTIFACTS",
            "Please register an artifact before recording a transfer."
        );

        return;
    }

    if (facilityCount == 0) {

        printErrorCard(
            "NO REGISTERED FACILITIES",
            "Please register a restoration facility or museum first."
        );

        return;
    }

    if (transferCount >= MAX_TRANSFERS) {

        printErrorCard(
            "TRANSFER RECORD LIMIT REACHED",
            "The maximum number of transfer records has been reached."
        );

        return;
    }

    ArtifactTransfer newTransfer{};

    printDynamicSection(
        "RECORD ARTIFACT TRANSFER",
        {
            "Enter the required transfer information.",
            "Complete all fields to record the transfer."
        }
    );

    int step = 0;
    int artifactIndex = -1;
    int facilityIndex = -1;

    while (step <= 4) {

        if (step == 0) {

            printInfoCard(
                "REGISTERED ARTIFACTS",
                "Select the artifact to be transferred."
            );

            viewArtifacts();

            newTransfer.artifactID =
                readBackRecordID("Enter Artifact ID (e.g., ART001):", "ART");

            if (newTransfer.artifactID == 0) {
                return;
            }

            artifactIndex = findArtifact(newTransfer.artifactID);

            if (artifactIndex == -1) {

                printErrorCard(
                    "ARTIFACT NOT FOUND",
                    "Please enter a valid registered Artifact ID."
                );

                continue;
            }

            printInfoCard(
                "ARTIFACT SELECTED",
                "Artifact Name: " +
                    artifacts[artifactIndex].artifactName
            );

            step++;
        }

        else if (step == 1) {

            printInfoCard(
                "REGISTERED FACILITIES AND MUSEUMS",
                "Select the destination institution."
            );

            viewFacilities();

            newTransfer.facilityID =
                readBackRecordID("Enter Destination Facility ID (e.g., FAC001):", "FAC");

            if (newTransfer.facilityID == 0) {
                step--;
                continue;
            }

            facilityIndex = findFacility(newTransfer.facilityID);

            if (facilityIndex == -1) {

                printErrorCard(
                    "FACILITY NOT FOUND",
                    "Please enter a valid destination Facility ID."
                );

                continue;
            }

            printInfoCard(
                "DESTINATION SELECTED",
                "Institution: " +
                    facilities[facilityIndex].facilityName
            );

            step++;
        }

        else if (step == 2) {

            newTransfer.transferDate =
                readBackDate("Enter Transfer Date:", true);

            if (newTransfer.transferDate == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 3) {

            newTransfer.transferPurpose =
                readBackText("Enter Transfer Purpose:");

            if (newTransfer.transferPurpose == "0") {
                step--;
                continue;
            }

            step++;
        }

        else if (step == 4) {

            printRecordCard(
                "TRANSFER STATUS OPTIONS",
                {
                    "1. Scheduled",
                    "2. In Transit",
                    "3. Received"
                }
            );

            int statusChoice =
                readBackInteger("Select Transfer Status:");

            if (statusChoice == 0) {
                step--;
                continue;
            }

            if (statusChoice < 1 || statusChoice > 3) {

                printErrorCard(
                    "INVALID TRANSFER STATUS",
                    "Please select a status from 1 to 3."
                );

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
            saveArtifactTransfers();

            printSuccessCard(
                "ARTIFACT TRANSFER RECORDED",
                "The artifact transfer has been successfully recorded."
            );

            displayArtifactTransfer(transferCount - 1);

            return;
        }
    }
}


// DISPLAY ARTIFACT TRANSFER

void displayArtifactTransfer(int index) {

    if (index < 0 || index >= transferCount) {

        printErrorCard(
            "INVALID TRANSFER RECORD",
            "The requested artifact transfer record is invalid."
        );

        return;
    }

    int artifactIndex =
        findArtifact(transfers[index].artifactID);

    int facilityIndex =
        findFacility(transfers[index].facilityID);

    string artifactName = "Unknown or unavailable";
    string institutionName = "Unknown or unavailable";
    string institutionType = "Unknown or unavailable";

    if (artifactIndex != -1) {
        artifactName = artifacts[artifactIndex].artifactName;
    }

    if (facilityIndex != -1) {
        institutionName = facilities[facilityIndex].facilityName;
        institutionType = facilities[facilityIndex].facilityType;
    }

    printRecordCard(
        "ARTIFACT TRANSFER DETAILS",
        {
            "Transfer ID: " +
                formatRecordID("TRF", transfers[index].transferID),

            "Artifact ID: " +
                formatRecordID("ART", transfers[index].artifactID),

            "Artifact Name: " + artifactName,

            "Destination Facility ID: " +
                formatRecordID("FAC", transfers[index].facilityID),

            "Destination Institution: " + institutionName,

            "Institution Type: " + institutionType,

            "Transfer Date: " +
                transfers[index].transferDate,

            "Transfer Purpose: " +
                transfers[index].transferPurpose,

            "Transfer Status: " +
                transfers[index].transferStatus
        }
    );
}

// VIEW ALL ARTIFACT TRANSFERS

void viewArtifactTransfers() {
    if (transferCount == 0) {
        printInfoCard("ARTIFACT TRANSFER RECORDS", "No artifact transfer records are currently available.");
        return;
    }

    vector<string> details;
    for (int i = 0; i < transferCount; ++i) {
        if (i > 0) details.push_back("----------------------------------------");
        int artifactIndex = findArtifact(transfers[i].artifactID);
        int facilityIndex = findFacility(transfers[i].facilityID);
        string artifactName = artifactIndex == -1 ? "Unknown or unavailable" : artifacts[artifactIndex].artifactName;
        string institutionName = facilityIndex == -1 ? "Unknown or unavailable" : facilities[facilityIndex].facilityName;
        string institutionType = facilityIndex == -1 ? "Unknown or unavailable" : facilities[facilityIndex].facilityType;
        details.push_back("TRANSFER " + to_string(i + 1));
        details.push_back("Transfer ID: " + formatRecordID("TRF", transfers[i].transferID));
        details.push_back("Artifact ID: " + formatRecordID("ART", transfers[i].artifactID));
        details.push_back("Artifact Name: " + artifactName);
        details.push_back("Destination Facility ID: " + formatRecordID("FAC", transfers[i].facilityID));
        details.push_back("Destination Institution: " + institutionName);
        details.push_back("Institution Type: " + institutionType);
        details.push_back("Transfer Date: " + transfers[i].transferDate);
        details.push_back("Transfer Purpose: " + transfers[i].transferPurpose);
        details.push_back("Transfer Status: " + transfers[i].transferStatus);
    }
    printDynamicSection("ARTIFACT TRANSFERS (" + to_string(transferCount) + ")", details);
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

    int id = readBackRecordID("Enter Transfer ID to Search (e.g., TRF001):", "TRF");

    if (id == 0) {
        return;
    }

    int index = findArtifactTransfer(id);

    if (index == -1) {

        printErrorCard(
            "ARTIFACT TRANSFER NOT FOUND",
            "No transfer record matched the entered Transfer ID."
        );

        return;
    }

    pendingRecordNotice = "The artifact transfer record has been successfully found.";
    displayArtifactTransfer(index);
}

// REPORTS AND RECORDS MENU

// REPORTS MENU

void reportsMenu() {

    int choice;

    do {

        printDynamicSection(
            "REPORTS",
            {
                "1. System Summary Report",
                "2. Excavation Site Report",
                "3. Artifact Inventory Report",
                "4. Activity Report",
                "5. Return to Admin Menu"
            }
        );

        choice = readValidatedInteger("Enter your choice: ", 1, 5);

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
                printInfoCard(
                    "REPORTS",
                    "Returning to Admin Menu..."
                );
                break;

            default:
                printErrorCard(
                    "INVALID OPTION",
                    "Please select a valid option from the Reports Menu."
                );
        }

    } while (choice != 5);
}

// GENERATE SYSTEM SUMMARY REPORT

void generateSystemSummary() {

    printRecordCard(
        "SYSTEM SUMMARY REPORT",
        {
            "Registered Excavation Sites: " + to_string(siteCount),
            "Registered Artifacts: " + to_string(artifactCount),
            "Age Estimation Records: " + to_string(ageCount),
            "Excavation Team Members: " + to_string(excavationTeam.size()),
            "Preservation Records: " + to_string(preservationCount),
            "Registered Facilities and Museums: " + to_string(facilityCount),
            "Artifact Transfer Records: " + to_string(transferCount)
        }
    );
}

// GENERATE EXCAVATION SITE REPORT

void generateSiteReport() {
    viewSites();
}

// GENERATE ARTIFACT INVENTORY REPORT

void generateArtifactReport() {
    viewArtifacts();
}

// GENERATE ACTIVITY REPORT

void generateActivityReport() {
    vector<string> details;
    details.push_back("PRESERVATION ACTIVITIES: " + to_string(preservationCount));
    for (int i = 0; i < preservationCount; ++i) {
        int artifactIndex = findArtifact(preservationRecords[i].artifactID);
        string artifactName = artifactIndex == -1 ? "Unknown or unavailable" : artifacts[artifactIndex].artifactName;
        details.push_back("----------------------------------------");
        details.push_back("Preservation ID: " + formatRecordID("PRS", preservationRecords[i].preservationID));
        details.push_back("Artifact: " + artifactName + " (ID " + formatRecordID("ART", preservationRecords[i].artifactID) + ")");
        details.push_back("Activity: " + preservationRecords[i].preservationActivity);
        details.push_back("Method: " + preservationRecords[i].preservationMethod);
        details.push_back("Responsible Person: " + preservationRecords[i].responsiblePerson);
        details.push_back("Date: " + preservationRecords[i].preservationDate);
        details.push_back("Status: " + preservationRecords[i].preservationStatus);
    }
    details.push_back("========================================");
    details.push_back("ARTIFACT TRANSFERS: " + to_string(transferCount));
    for (int i = 0; i < transferCount; ++i) {
        int artifactIndex = findArtifact(transfers[i].artifactID);
        int facilityIndex = findFacility(transfers[i].facilityID);
        string artifactName = artifactIndex == -1 ? "Unknown or unavailable" : artifacts[artifactIndex].artifactName;
        string facilityName = facilityIndex == -1 ? "Unknown or unavailable" : facilities[facilityIndex].facilityName;
        details.push_back("----------------------------------------");
        details.push_back("Transfer ID: " + formatRecordID("TRF", transfers[i].transferID));
        details.push_back("Artifact: " + artifactName + " (ID " + formatRecordID("ART", transfers[i].artifactID) + ")");
        details.push_back("Destination: " + facilityName + " (ID " + formatRecordID("FAC", transfers[i].facilityID) + ")");
        details.push_back("Transfer Date: " + transfers[i].transferDate);
        details.push_back("Purpose: " + transfers[i].transferPurpose);
        details.push_back("Status: " + transfers[i].transferStatus);
    }
    if (preservationCount == 0 && transferCount == 0)
        details.push_back("No preservation activities or artifact transfers have been recorded.");
    printDynamicSection("ACTIVITY REPORT", details);
}

// =====================================
// MENU FUNCTION DEFINITIONS
// =====================================

void agePeriodMenu() { ageEstimationMenu(); }

void restorationMenu() { restorationMuseumMenu(); }
