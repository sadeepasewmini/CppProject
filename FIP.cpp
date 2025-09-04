#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Player {
    int registrationNumber;
    string firstName;
    string lastName;
    string dateOfBirth;
    int runsScored;
    string teams[2]; 
    int teamCount; 
};

Player players[100]; 
int playerCount = 0; 
string teams[100]; 
int teamCount = 0;

void savePlayersToFile() {
    ofstream file("players.txt");
    for (int i = 0; i < playerCount; ++i) {
        file << players[i].registrationNumber << ","
             << players[i].firstName << ","
             << players[i].lastName << ","
             << players[i].dateOfBirth << ","
             << players[i].runsScored << ","
             << players[i].teamCount;
        for (int j = 0; j < players[i].teamCount; ++j) {
            file << "," << players[i].teams[j];
        }
        file << "\n";
    }
    file.close();
}

void loadPlayersFromFile() {
    ifstream file("players.txt");
    if (file.is_open()) {
        playerCount = 0;
        string line;
        while (getline(file, line)) {
            Player player;
            size_t pos = 0;
            string token;
            int i = 0;
            while ((pos = line.find(",")) != string::npos) {
                token = line.substr(0, pos);
                switch (i) {
                    case 0: player.registrationNumber = stoi(token); break;
                    case 1: player.firstName = token; break;
                    case 2: player.lastName = token; break;
                    case 3: player.dateOfBirth = token; break;
                    case 4: player.runsScored = stoi(token); break;
                    case 5: player.teamCount = stoi(token); break;
                    default:
                        if (i - 6 < player.teamCount) {
                            player.teams[i - 6] = token;
                        }
                        break;
                }
                line.erase(0, pos + 1);
                i++;
            }
            players[playerCount++] = player;
        }
        file.close();
    }
}

void displayPlayers() {
    cout << "Player List:\n";
    for (int i = 0; i < playerCount; ++i) {
        cout << "Registration Number: " << players[i].registrationNumber << "\n"
             << "Name: " << players[i].firstName << " " << players[i].lastName << "\n"
             << "Date of Birth: " << players[i].dateOfBirth << "\n"
             << "Runs Scored: " << players[i].runsScored << "\n"
             << "Teams: ";
        for (int j = 0; j < players[i].teamCount; ++j) {
            cout << players[i].teams[j] << " ";
        }
        cout << "\n\n";
    }
}

void addPlayer() {
    Player newPlayer;
    cout << "Enter player details:\n";
    cout << "Registration Number: ";
    cin >> newPlayer.registrationNumber;
    cout << "First Name: ";
    cin >> newPlayer.firstName;
    cout << "Last Name: ";
    cin >> newPlayer.lastName;
    cout << "Date of Birth (DD/MM/YYYY): ";
    cin >> newPlayer.dateOfBirth;
    cout << "Runs Scored: ";
    cin >> newPlayer.runsScored;
    
    cout << "Number of teams (max 2): ";
    cin >> newPlayer.teamCount;
    newPlayer.teamCount = min(newPlayer.teamCount, 2);
    for (int i = 0; i < newPlayer.teamCount; i++) {
        cout << "Team " << i + 1 << ": ";
        cin >> newPlayer.teams[i];
    }
    
    players[playerCount++] = newPlayer;
    savePlayersToFile();
    cout << "Player added successfully.\n";
}

void searchPlayers() {
    string searchTerm;
    cout << "Enter player name or registration number to search: ";
    cin >> searchTerm;
    
    bool found = false;
    for (int i = 0; i < playerCount; ++i) {
        if (to_string(players[i].registrationNumber) == searchTerm ||
            players[i].firstName == searchTerm ||
            players[i].lastName == searchTerm) {
            cout << "Player found:\n"
                 << "Registration Number: " << players[i].registrationNumber << "\n"
                 << "Name: " << players[i].firstName << " " << players[i].lastName << "\n"
                 << "Date of Birth: " << players[i].dateOfBirth << "\n"
                 << "Runs Scored: " << players[i].runsScored << "\n"
                 << "Teams: ";
            for (int j = 0; j < players[i].teamCount; ++j) {
                cout << players[i].teams[j] << " ";
            }
            cout << "\n\n";
            found = true;
        }
    }
    
    if (!found) {
        cout << "No player found with the given search term.\n";
    }
}

void removePlayer() {
    int regNumber;
    cout << "Enter the registration number of the player to remove: ";
    cin >> regNumber;

    int index = -1;
    for (int i = 0; i < playerCount; ++i) {
        if (players[i].registrationNumber == regNumber) {
            index = i;
            break;
        }
    }

    if (index != -1) {
        for (int i = index; i < playerCount - 1; ++i) {
            players[i] = players[i + 1];
        }
        --playerCount;
        savePlayersToFile();
        cout << "Player removed successfully.\n";
    } else {
        cout << "Player not found.\n";
    }
}

bool login() {
    string username, password;
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;
    
    return (username == "admin" && password == "password");
}

void addTeam(const string& teamName) {
    bool exists = false;
    for (int i = 0; i < teamCount; ++i) {
        if (teams[i] == teamName) {
            exists = true;
            break;
        }
    }

    if (!exists) {
        teams[teamCount++] = teamName;
        cout << "Team '" << teamName << "' added successfully.\n";
    } else {
        cout << "Team '" << teamName << "' already exists.\n";
    }
}

void removeTeam(const string& teamName) {
    int index = -1;
    for (int i = 0; i < teamCount; ++i) {
        if (teams[i] == teamName) {
            index = i;
            break;
        }
    }

    if (index != -1) {
        for (int i = index; i < teamCount - 1; ++i) {
            teams[i] = teams[i + 1];
        }
        --teamCount;
        cout << "Team '" << teamName << "' removed successfully.\n";
    } else {
        cout << "Team '" << teamName << "' not found.\n";
    }
}

void listTeams() {
    if (teamCount == 0) {
        cout << "No teams available.\n";
    } else {
        cout << "Current teams:\n";
        for (int i = 0; i < teamCount; ++i) {
            cout << "- " << teams[i] << "\n";
        }
    }
}

void manageTeams() {
    while (true) {
        cout << "\nTeam Management\n";
        cout << "1. Add Team\n";
        cout << "2. Remove Team\n";
        cout << "3. List Teams\n";
        cout << "4. Return to Main Menu\n";
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;
        cin.ignore(); 

        string teamName;

        switch (choice) {
            case 1:
                cout << "Enter team name to add: ";
                getline(cin, teamName);
                addTeam(teamName);
                break;
            case 2:
                cout << "Enter team name to remove: ";
                getline(cin, teamName);
                removeTeam(teamName);
                break;
            case 3:
                listTeams();
                break;
            case 4:
                return;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }
}

int main() {
    loadPlayersFromFile();
    
    while (true) {
        if (!login()) {
            cout << "Invalid credentials. Please try again.\n";
            continue;
        }
        
        bool loggedIn = true;
        while (loggedIn) {
            cout << "\nUpcountry Warriors Player Management System\n"
                 << "1. Display Players\n"
                 << "2. Add New Player\n"
                 << "3. Search Players\n"
                 << "4. Remove Player\n"
                 << "5. Manage Teams\n"
                 << "6. Logout\n"
                 << "7. Exit\n"
                 << "Enter your choice: ";
            
            int choice;
            cin >> choice;
            
            switch (choice) {
                case 1:
                    displayPlayers();
                    break;
                case 2:
                    addPlayer();
                    break;
                case 3:
                    searchPlayers();
                    break;
                case 4:
                    removePlayer();
                    break;
                case 5:
                    manageTeams();
                    break;
                case 6:
                    loggedIn = false;
                    cout << "Logged out successfully.\n";
                    break;
                case 7:
                    cout << "Thank you for using the system. Goodbye!\n";
                    return 0;
                default:
                    cout << "Invalid choice. Please try again.\n";
            }
        }
    }
    
    return 0;
}