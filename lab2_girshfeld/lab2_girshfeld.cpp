#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <set>
#include <limits>

using namespace std;

// Logging class
class Logger {
private:
    ofstream logFile;
public:
    Logger(const string& filename = "log.txt") {
        logFile.open(filename, ios::app);
    }

    ~Logger() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }

    void log(const string& message) {
        if (logFile.is_open()) {
            logFile << message << endl;
        }
        cout << message << endl;
    }
};

Logger logger;

// Protected input utilities
class InputUtils {
public:
    static int getInt(const string& prompt, int min = numeric_limits<int>::min(), int max = numeric_limits<int>::max()) {
        int value;
        while (true) {
            cout << prompt;
            cin >> value;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                logger.log("Input error: expected integer number");
                cout << "Error! Please enter an integer: ";
            }
            else if (value < min || value > max) {
                logger.log("Input error: number out of valid range");
                cout << "Error! Number must be between " << min << " and " << max << ": ";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
    }

    static double getDouble(const string& prompt, double min = -numeric_limits<double>::max(), double max = numeric_limits<double>::max()) {
        double value;
        while (true) {
            cout << prompt;
            cin >> value;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                logger.log("Input error: expected number");
                cout << "Error! Please enter a number: ";
            }
            else if (value < min || value > max) {
                logger.log("Input error: number out of valid range");
                cout << "Error! Number must be between " << min << " and " << max << ": ";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
    }

    static string getString(const string& prompt) {
        string value;
        cout << prompt;
        getline(cin, value);
        return value;
    }

    static bool getBool(const string& prompt) {
        while (true) {
            string input = getString(prompt);
            if (input == "1" || input == "y" || input == "Y" || input == "yes" || input == "Yes") {
                return true;
            }
            else if (input == "0" || input == "n" || input == "N" || input == "no" || input == "No") {
                return false;
            }
            cout << "Error! Please enter 1/0 or y/n: ";
        }
    }
};

class Pipe {
private:
    static int next_id;
    int id;
public:
    string name;
    double length;
    double diameter;
    bool under_repair;

    Pipe() : id(next_id++), name(""), length(0), diameter(0), under_repair(false) {}

    int getId() const { return id; }

    void input() {
        name = InputUtils::getString("Enter pipe name (kilometer marker): ");
        length = InputUtils::getDouble("Enter pipe length (km): ", 0.001);
        diameter = InputUtils::getDouble("Enter pipe diameter (mm): ", 0.001);
        under_repair = InputUtils::getBool("Is pipe under repair? (1 - yes, 0 - no): ");

        logger.log("Pipe added: ID=" + to_string(id) + ", name=" + name);
    }

    void display() const {
        cout << "ID: " << id << ", Name: " << name
            << ", Length: " << length << " km, Diameter: " << diameter
            << " mm, Under repair: " << (under_repair ? "Yes" : "No") << endl;
    }

    void edit() {
        cout << "Current repair status: " << (under_repair ? "Under repair" : "Working") << endl;
        under_repair = InputUtils::getBool("Change repair status (1 - under repair, 0 - working): ");
        logger.log("Pipe edited: ID=" + to_string(id));
    }

    friend ofstream& operator<<(ofstream& out, const Pipe& pipe);
    friend ifstream& operator>>(ifstream& in, Pipe& pipe);
};

int Pipe::next_id = 1;

class CompressionStation {
private:
    static int next_id;
    int id;
public:
    string name;
    int number_of_workshops;
    int number_of_workshops_in_operation;
    string station_class;

    CompressionStation() : id(next_id++), name(""), number_of_workshops(0),
        number_of_workshops_in_operation(0), station_class("") {
    }

    int getId() const { return id; }

    void input() {
        name = InputUtils::getString("Enter station name: ");
        number_of_workshops = InputUtils::getInt("Enter total number of workshops: ", 1);
        number_of_workshops_in_operation = InputUtils::getInt(
            "Enter number of workshops in operation: ", 0, number_of_workshops);
        station_class = InputUtils::getString("Enter station class: ");

        logger.log("Compression station added: ID=" + to_string(id) + ", name=" + name);
    }

    void display() const {
        double percentage = (number_of_workshops - number_of_workshops_in_operation) * 100.0 / number_of_workshops;
        cout << "ID: " << id << ", Name: " << name
            << ", Workshops: " << number_of_workshops_in_operation << "/" << number_of_workshops
            << ", Unused: " << percentage << "%, Class: " << station_class << endl;
    }

    void edit() {
        cout << "Current status: " << number_of_workshops_in_operation
            << "/" << number_of_workshops << " workshops operating" << endl;

        int choice = InputUtils::getInt("1 - Start workshop\n2 - Stop workshop\nChoose action: ", 1, 2);

        if (choice == 1) {
            if (number_of_workshops_in_operation < number_of_workshops) {
                number_of_workshops_in_operation++;
                logger.log("Workshop started at station: ID=" + to_string(id));
            }
            else {
                cout << "All workshops are already operating!" << endl;
            }
        }
        else {
            if (number_of_workshops_in_operation > 0) {
                number_of_workshops_in_operation--;
                logger.log("Workshop stopped at station: ID=" + to_string(id));
            }
            else {
                cout << "No workshops are operating!" << endl;
            }
        }
    }

    double getUnusedPercentage() const {
        return (number_of_workshops - number_of_workshops_in_operation) * 100.0 / number_of_workshops;
    }

    friend ofstream& operator<<(ofstream& out, const CompressionStation& station);
    friend ifstream& operator>>(ifstream& in, CompressionStation& station);
};

int CompressionStation::next_id = 1;

class PipelineNetwork {
private:
    vector<Pipe> pipes;
    vector<CompressionStation> stations;

public:
    void addPipe() {
        Pipe pipe;
        pipe.input();
        pipes.push_back(pipe);
    }

    void addStation() {
        CompressionStation station;
        station.input();
        stations.push_back(station);
    }

    void displayAll() const {
        cout << "\n=== PIPES ===" << endl;
        if (pipes.empty()) {
            cout << "No pipe data available." << endl;
        }
        else {
            for (const auto& pipe : pipes) {
                pipe.display();
            }
        }

        cout << "\n=== COMPRESSION STATIONS ===" << endl;
        if (stations.empty()) {
            cout << "No compression station data available." << endl;
        }
        else {
            for (const auto& station : stations) {
                station.display();
            }
        }
    }

    Pipe* findPipeById(int id) {
        for (auto& pipe : pipes) {
            if (pipe.getId() == id) return &pipe;
        }
        return nullptr;
    }

    CompressionStation* findStationById(int id) {
        for (auto& station : stations) {
            if (station.getId() == id) return &station;
        }
        return nullptr;
    }

    void editPipe() {
        if (pipes.empty()) {
            cout << "No pipes available for editing." << endl;
            return;
        }

        displayPipes();
        int id = InputUtils::getInt("Enter pipe ID to edit: ");

        Pipe* pipe = findPipeById(id);
        if (pipe) {
            pipe->edit();
        }
        else {
            cout << "Pipe with ID " << id << " not found." << endl;
        }
    }

    void editStation() {
        if (stations.empty()) {
            cout << "No stations available for editing." << endl;
            return;
        }

        displayStations();
        int id = InputUtils::getInt("Enter station ID to edit: ");

        CompressionStation* station = findStationById(id);
        if (station) {
            station->edit();
        }
        else {
            cout << "Station with ID " << id << " not found." << endl;
        }
    }

    void deletePipe() {
        if (pipes.empty()) {
            cout << "No pipes available for deletion." << endl;
            return;
        }

        displayPipes();
        int id = InputUtils::getInt("Enter pipe ID to delete: ");

        auto it = remove_if(pipes.begin(), pipes.end(),
            [id](const Pipe& pipe) { return pipe.getId() == id; });

        if (it != pipes.end()) {
            pipes.erase(it, pipes.end());
            cout << "Pipe deleted successfully." << endl;
            logger.log("Pipe deleted: ID=" + to_string(id));
        }
        else {
            cout << "Pipe with ID " << id << " not found." << endl;
        }
    }

    void deleteStation() {
        if (stations.empty()) {
            cout << "No stations available for deletion." << endl;
            return;
        }

        displayStations();
        int id = InputUtils::getInt("Enter station ID to delete: ");

        auto it = remove_if(stations.begin(), stations.end(),
            [id](const CompressionStation& station) { return station.getId() == id; });

        if (it != stations.end()) {
            stations.erase(it, stations.end());
            cout << "Station deleted successfully." << endl;
            logger.log("Station deleted: ID=" + to_string(id));
        }
        else {
            cout << "Station with ID " << id << " not found." << endl;
        }
    }

    vector<Pipe*> findPipesByName(const string& name) {
        vector<Pipe*> result;
        for (auto& pipe : pipes) {
            if (pipe.name.find(name) != string::npos) {
                result.push_back(&pipe);
            }
        }
        return result;
    }

    vector<Pipe*> findPipesByRepairStatus(bool under_repair) {
        vector<Pipe*> result;
        for (auto& pipe : pipes) {
            if (pipe.under_repair == under_repair) {
                result.push_back(&pipe);
            }
        }
        return result;
    }

    vector<CompressionStation*> findStationsByName(const string& name) {
        vector<CompressionStation*> result;
        for (auto& station : stations) {
            if (station.name.find(name) != string::npos) {
                result.push_back(&station);
            }
        }
        return result;
    }

    vector<CompressionStation*> findStationsByUnusedPercentage(double min_percentage) {
        vector<CompressionStation*> result;
        for (auto& station : stations) {
            if (station.getUnusedPercentage() >= min_percentage) {
                result.push_back(&station);
            }
        }
        return result;
    }

    void batchEditPipes() {
        if (pipes.empty()) {
            cout << "No pipes available for editing." << endl;
            return;
        }

        cout << "\n=== BATCH PIPE EDITING ===" << endl;
        cout << "1. Search by name" << endl;
        cout << "2. Search by repair status" << endl;
        cout << "3. All pipes" << endl;

        int choice = InputUtils::getInt("Choose search criteria: ", 1, 3);
        vector<Pipe*> foundPipes;

        switch (choice) {
        case 1: {
            string name = InputUtils::getString("Enter name fragment to search: ");
            foundPipes = findPipesByName(name);
            break;
        }
        case 2: {
            bool status = InputUtils::getBool("Search pipes under repair? (1 - yes, 0 - no): ");
            foundPipes = findPipesByRepairStatus(status);
            break;
        }
        case 3: {
            for (auto& pipe : pipes) {
                foundPipes.push_back(&pipe);
            }
            break;
        }
        }

        if (foundPipes.empty()) {
            cout << "No pipes found." << endl;
            return;
        }

        cout << "\nFound pipes: " << foundPipes.size() << endl;
        for (const auto& pipe : foundPipes) {
            pipe->display();
        }

        cout << "\n1. Edit all found pipes" << endl;
        cout << "2. Select specific pipes" << endl;
        int editChoice = InputUtils::getInt("Choose action: ", 1, 2);

        if (editChoice == 1) {
            for (auto& pipe : foundPipes) {
                pipe->edit();
            }
            logger.log("Batch editing: " + to_string(foundPipes.size()) + " pipes modified");
        }
        else {
            set<int> selectedIds;
            cout << "Enter pipe IDs to edit (0 to finish):" << endl;

            while (true) {
                int id = InputUtils::getInt("Pipe ID: ");
                if (id == 0) break;

                bool found = false;
                for (const auto& pipe : foundPipes) {
                    if (pipe->getId() == id) {
                        selectedIds.insert(id);
                        found = true;
                        break;
                    }
                }

                if (!found) {
                    cout << "Pipe with ID " << id << " not found in search results." << endl;
                }
            }

            for (auto& pipe : foundPipes) {
                if (selectedIds.count(pipe->getId())) {
                    pipe->edit();
                }
            }
            logger.log("Batch editing: " + to_string(selectedIds.size()) + " pipes modified");
        }
    }

    void displayPipes() const {
        cout << "\n=== PIPES ===" << endl;
        if (pipes.empty()) {
            cout << "No pipe data available." << endl;
        }
        else {
            for (const auto& pipe : pipes) {
                pipe.display();
            }
        }
    }

    void displayStations() const {
        cout << "\n=== COMPRESSION STATIONS ===" << endl;
        if (stations.empty()) {
            cout << "No compression station data available." << endl;
        }
        else {
            for (const auto& station : stations) {
                station.display();
            }
        }
    }

    void searchPipes() {
        cout << "\n=== PIPE SEARCH ===" << endl;
        cout << "1. By name" << endl;
        cout << "2. By repair status" << endl;

        int choice = InputUtils::getInt("Choose search criteria: ", 1, 2);
        vector<Pipe*> foundPipes;

        switch (choice) {
        case 1: {
            string name = InputUtils::getString("Enter name fragment to search: ");
            foundPipes = findPipesByName(name);
            break;
        }
        case 2: {
            bool status = InputUtils::getBool("Search pipes under repair? (1 - yes, 0 - no): ");
            foundPipes = findPipesByRepairStatus(status);
            break;
        }
        }

        cout << "\nSearch results (" << foundPipes.size() << " found):" << endl;
        for (const auto& pipe : foundPipes) {
            pipe->display();
        }
    }

    void searchStations() {
        cout << "\n=== STATION SEARCH ===" << endl;
        cout << "1. By name" << endl;
        cout << "2. By percentage of unused workshops" << endl;

        int choice = InputUtils::getInt("Choose search criteria: ", 1, 2);
        vector<CompressionStation*> foundStations;

        switch (choice) {
        case 1: {
            string name = InputUtils::getString("Enter name fragment to search: ");
            foundStations = findStationsByName(name);
            break;
        }
        case 2: {
            double percentage = InputUtils::getDouble("Enter minimum percentage of unused workshops: ", 0, 100);
            foundStations = findStationsByUnusedPercentage(percentage);
            break;
        }
        }

        cout << "\nSearch results (" << foundStations.size() << " found):" << endl;
        for (const auto& station : foundStations) {
            station->display();
        }
    }

    void saveData() {
        string filename = InputUtils::getString("Enter filename to save: ");
        ofstream file(filename);

        if (!file.is_open()) {
            cout << "Error opening file!" << endl;
            return;
        }

        // Save pipes
        file << "PIPES " << pipes.size() << endl;
        for (const auto& pipe : pipes) {
            file << pipe;
        }

        // Save stations
        file << "STATIONS " << stations.size() << endl;
        for (const auto& station : stations) {
            file << station;
        }

        file.close();
        cout << "Data saved to file: " << filename << endl;
        logger.log("Data saved to file: " + filename);
    }

    void loadData() {
        string filename = InputUtils::getString("Enter filename to load: ");
        ifstream file(filename);

        if (!file.is_open()) {
            cout << "Error opening file!" << endl;
            return;
        }

        pipes.clear();
        stations.clear();

        string marker;
        int count;

        // Load pipes
        file >> marker >> count;
        for (int i = 0; i < count; i++) {
            Pipe pipe;
            file >> pipe;
            pipes.push_back(pipe);
        }

        // Load stations
        file >> marker >> count;
        for (int i = 0; i < count; i++) {
            CompressionStation station;
            file >> station;
            stations.push_back(station);
        }

        file.close();
        cout << "Data loaded from file: " << filename << endl;
        logger.log("Data loaded from file: " + filename);
    }
};

// File operators
ofstream& operator<<(ofstream& out, const Pipe& pipe) {
    out << pipe.id << endl;
    out << pipe.name << endl;
    out << pipe.length << endl;
    out << pipe.diameter << endl;
    out << pipe.under_repair << endl;
    return out;
}

ifstream& operator>>(ifstream& in, Pipe& pipe) {
    in >> pipe.id;
    in.ignore();
    getline(in, pipe.name);
    in >> pipe.length;
    in >> pipe.diameter;
    in >> pipe.under_repair;
    return in;
}

ofstream& operator<<(ofstream& out, const CompressionStation& station) {
    out << station.id << endl;
    out << station.name << endl;
    out << station.number_of_workshops << endl;
    out << station.number_of_workshops_in_operation << endl;
    out << station.station_class << endl;
    return out;
}

ifstream& operator>>(ifstream& in, CompressionStation& station) {
    in >> station.id;
    in.ignore();
    getline(in, station.name);
    in >> station.number_of_workshops;
    in >> station.number_of_workshops_in_operation;
    in.ignore();
    getline(in, station.station_class);
    return in;
}

void showMenu() {
    PipelineNetwork network;
    int option;

    while (true) {
        cout << "\n=== MAIN MENU ===" << endl;
        cout << "1. Add pipe" << endl;
        cout << "2. Add compression station" << endl;
        cout << "3. View all objects" << endl;
        cout << "4. Edit pipe" << endl;
        cout << "5. Edit compression station" << endl;
        cout << "6. Delete pipe" << endl;
        cout << "7. Delete compression station" << endl;
        cout << "8. Search pipes" << endl;
        cout << "9. Search compression stations" << endl;
        cout << "10. Batch pipe editing" << endl;
        cout << "11. Save" << endl;
        cout << "12. Load" << endl;
        cout << "0. Exit" << endl;

        option = InputUtils::getInt("Choose option: ");

        switch (option) {
        case 1:
            network.addPipe();
            break;
        case 2:
            network.addStation();
            break;
        case 3:
            network.displayAll();
            break;
        case 4:
            network.editPipe();
            break;
        case 5:
            network.editStation();
            break;
        case 6:
            network.deletePipe();
            break;
        case 7:
            network.deleteStation();
            break;
        case 8:
            network.searchPipes();
            break;
        case 9:
            network.searchStations();
            break;
        case 10:
            network.batchEditPipes();
            break;
        case 11:
            network.saveData();
            break;
        case 12:
            network.loadData();
            break;
        case 0:
            cout << "Goodbye!" << endl;
            logger.log("Program terminated");
            return;
        default:
            cout << "Invalid option. Please try again." << endl;
            break;
        }
    }
}

int main() {
    logger.log("Program started");
    showMenu();
    return 0;
}