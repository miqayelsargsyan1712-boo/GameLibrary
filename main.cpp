
#include <cstring>
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <limits>
#include <mysql/mysql.h>

using namespace std;

unordered_map<string, string> loadConfig() {
    unordered_map<string, string> config;
    ifstream file(".env");
    string line;

    while (getline(file, line)) {
        size_t pos = line.find('=');
        if (pos != string::npos) {
            config[line.substr(0, pos)] = line.substr(pos + 1);
        }
    }

    return config;
}

// Ցուցադրում ենք բոլոր խաղերը
void showGames(MYSQL* conn) {
    if (mysql_query(conn, "SELECT * FROM games")) {
        cout << "Query failed: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);

    if (res == nullptr) {
        cout << "Result failed: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_ROW row;

    cout << "\n===== MY GAME LIBRARY =====\n";

    while ((row = mysql_fetch_row(res))) {
        cout << "ID: " << row[0]
             << " | Name: " << row[1]
             << " | Genre: " << (row[2] ? row[2] : "Unknown")
             << " | Year: " << (row[3] ? row[3] : "Unknown")
             << " | Rating: " << (row[4] ? row[4] : "Not rated")
             << " | Status: " << (row[5] ? row[5] : "Unknown")
             << endl;
    }

    mysql_free_result(res);
}

// Ավելացնում ենք նոր խաղ
void addGame(MYSQL* conn) {
    string name, genre, status;
    int year;
    double rating;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n===== ADD NEW GAME =====\n";

    cout << "Game name: ";
    getline(cin, name);

    if (name.empty()) {
        cout << "Game name cannot be empty!" << endl;
        return;
    }

    cout << "Genre: ";
    getline(cin, genre);

    cout << "Release year: ";
    if (!(cin >> year)) {
        cout << "Invalid year!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Rating (0-10): ";
    if (!(cin >> rating) || rating < 0 || rating > 10) {
        cout << "Invalid rating!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Status: ";
    getline(cin, status);

    if (mysql_query(conn,
        "SELECT COALESCE(MAX(id), 0) + 1 FROM games")) {
        cout << "ID query failed: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* idResult = mysql_store_result(conn);

    if (idResult == nullptr) {
        cout << "ID result failed: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_ROW idRow = mysql_fetch_row(idResult);
    int id = stoi(idRow[0]);

    mysql_free_result(idResult);

    MYSQL_STMT* stmt = mysql_stmt_init(conn);

    if (stmt == nullptr) {
        cout << "Statement initialization failed!" << endl;
        return;
    }

    const char* query =
        "INSERT INTO games "
        "(id, name, genre, release_year, rating, status) "
        "VALUES (?, ?, ?, ?, ?, ?)";

    if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0) {
        cout << "Prepare failed: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND bind[6] = {};

    unsigned long nameLength = name.length();
    unsigned long genreLength = genre.length();
    unsigned long statusLength = status.length();

    bind[0].buffer_type = MYSQL_TYPE_LONG;
    bind[0].buffer = &id;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = name.data();
    bind[1].buffer_length = nameLength;
    bind[1].length = &nameLength;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = genre.data();
    bind[2].buffer_length = genreLength;
    bind[2].length = &genreLength;

    bind[3].buffer_type = MYSQL_TYPE_LONG;
    bind[3].buffer = &year;

    bind[4].buffer_type = MYSQL_TYPE_DOUBLE;
    bind[4].buffer = &rating;

    bind[5].buffer_type = MYSQL_TYPE_STRING;
    bind[5].buffer = status.data();
    bind[5].buffer_length = statusLength;
    bind[5].length = &statusLength;

    if (mysql_stmt_bind_param(stmt, bind) != 0) {
        cout << "Bind failed: " << mysql_stmt_error(stmt) << endl;
    }
    else if (mysql_stmt_execute(stmt) != 0) {
        cout << "Insert failed: " << mysql_stmt_error(stmt) << endl;
    }
    else {
        cout << "\nGame added successfully!" << endl;
        cout << "New game ID: " << id << endl;
    }

    mysql_stmt_close(stmt);
}

// Փոփոխում ենք խաղի տվյալները
void updateGame(MYSQL* conn) {
    int id;
    double rating;
    string status;

    cout << "\n===== UPDATE GAME =====\n";

    cout << "Enter game ID: ";
    if (!(cin >> id)) {
        cout << "Invalid ID!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "New rating (0-10): ";
    if (!(cin >> rating) || rating < 0 || rating > 10) {
        cout << "Invalid rating!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "New status: ";
    getline(cin, status);

    MYSQL_STMT* stmt = mysql_stmt_init(conn);

    if (stmt == nullptr) {
        cout << "Statement initialization failed!" << endl;
        return;
    }

    const char* query =
        "UPDATE games SET rating = ?, status = ? WHERE id = ?";

    if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0) {
        cout << "Prepare failed: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND bind[3] = {};
    unsigned long statusLength = status.length();

    bind[0].buffer_type = MYSQL_TYPE_DOUBLE;
    bind[0].buffer = &rating;

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = status.data();
    bind[1].buffer_length = statusLength;
    bind[1].length = &statusLength;

    bind[2].buffer_type = MYSQL_TYPE_LONG;
    bind[2].buffer = &id;

    if (mysql_stmt_bind_param(stmt, bind) != 0) {
        cout << "Bind failed: " << mysql_stmt_error(stmt) << endl;
    }
    else if (mysql_stmt_execute(stmt) != 0) {
        cout << "Update failed: " << mysql_stmt_error(stmt) << endl;
    }
    else if (mysql_stmt_affected_rows(stmt) == 0) {
        cout << "No game found with this ID, or values are unchanged." << endl;
    }
    else {
        cout << "Game updated successfully!" << endl;
    }

    mysql_stmt_close(stmt);
}

// Ջնջում ենք խաղը
void deleteGame(MYSQL* conn) {
    int id;
    char confirm;

    cout << "\n===== DELETE GAME =====\n";
    cout << "Enter game ID: ";

    if (!(cin >> id)) {
        cout << "Invalid ID!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    MYSQL_STMT* stmt = mysql_stmt_init(conn);

    if (stmt == nullptr) {
        cout << "Statement initialization failed!" << endl;
        return;
    }

    const char* query = "DELETE FROM games WHERE id = ?";

    if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0) {
        cout << "Prepare failed: "
             << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    cout << "Are you sure you want to delete this game? (y/n): ";
    cin >> confirm;

    if (confirm != 'y' && confirm != 'Y') {
        cout << "Deletion cancelled." << endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND bind[1] = {};

    bind[0].buffer_type = MYSQL_TYPE_LONG;
    bind[0].buffer = &id;

    if (mysql_stmt_bind_param(stmt, bind) != 0) {
        cout << "Bind failed: " << mysql_stmt_error(stmt) << endl;
    }
    else if (mysql_stmt_execute(stmt) != 0) {
        cout << "Delete failed: " << mysql_stmt_error(stmt) << endl;
    }
    else if (mysql_stmt_affected_rows(stmt) == 0) {
        cout << "No game found with this ID!" << endl;
    }
    else {
        cout << "Game deleted successfully!" << endl;
    }

    mysql_stmt_close(stmt);
}

// Որոնում ենք խաղն ըստ անվան
void searchGame(MYSQL* conn) {
    string name;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n===== SEARCH GAME =====\n";
    cout << "Enter game name: ";
    getline(cin, name);

    if (name.empty()) {
        cout << "Game name cannot be empty!" << endl;
        return;
    }

    MYSQL_STMT* stmt = mysql_stmt_init(conn);

    if (stmt == nullptr) {
        cout << "Statement initialization failed!" << endl;
        return;
    }

    const char* query =
        "SELECT id, name, genre, release_year, rating, status "
        "FROM games WHERE name LIKE ?";

    if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0) {
        cout << "Prepare failed: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    string pattern = "%" + name + "%";
    unsigned long patternLength = pattern.length();

    MYSQL_BIND param[1] = {};

    param[0].buffer_type = MYSQL_TYPE_STRING;
    param[0].buffer = pattern.data();
    param[0].buffer_length = patternLength;
    param[0].length = &patternLength;

    if (mysql_stmt_bind_param(stmt, param) != 0) {
        cout << "Bind failed: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt) != 0) {
        cout << "Search failed: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_RES* metadata = mysql_stmt_result_metadata(stmt);

    if (metadata == nullptr) {
        cout << "Result metadata failed: "
             << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND result[6] = {};
    char buffers[6][512] = {};
    unsigned long lengths[6] = {};
    bool isNull[6] = {};

    for (int i = 0; i < 6; i++) {
        result[i].buffer_type = MYSQL_TYPE_STRING;
        result[i].buffer = buffers[i];
        result[i].buffer_length = sizeof(buffers[i]);
        result[i].length = &lengths[i];
        result[i].is_null = &isNull[i];
    }

    if (mysql_stmt_bind_result(stmt, result) != 0) {
        cout << "Result binding failed: "
             << mysql_stmt_error(stmt) << endl;
        mysql_free_result(metadata);
        mysql_stmt_close(stmt);
        return;
    }

    cout << "\n===== SEARCH RESULTS =====\n";

    int count = 0;
    int fetchStatus;

    while ((fetchStatus = mysql_stmt_fetch(stmt)) == 0 ||
           fetchStatus == MYSQL_DATA_TRUNCATED) {
        count++;

        cout << "\nID: " << buffers[0]
             << " | Name: " << buffers[1]
             << " | Genre: " << (isNull[2] ? "Unknown" : buffers[2])
             << " | Year: " << (isNull[3] ? "Unknown" : buffers[3])
             << " | Rating: " << (isNull[4] ? "Not rated" : buffers[4])
             << " | Status: " << (isNull[5] ? "Unknown" : buffers[5])
             << endl;
    }

    if (count == 0) {
        cout << "No games found!" << endl;
    }

    mysql_free_result(metadata);
    mysql_stmt_close(stmt);
}

int main() {
    auto config = loadConfig();

    MYSQL* conn = mysql_init(nullptr);

    if (!conn) {
        cout << "MySQL initialization failed!" << endl;
        return 1;
    }

    mysql_options(
        conn,
        MYSQL_OPT_SSL_CA,
        config["DB_CA"].c_str()
    );

    MYSQL* result = mysql_real_connect(
        conn,
        config["DB_HOST"].c_str(),
        config["DB_USER"].c_str(),
        config["DB_PASSWORD"].c_str(),
        config["DB_NAME"].c_str(),
        stoi(config["DB_PORT"]),
        nullptr,
        CLIENT_SSL
    );

    if (!result) {
        cout << "Connection failed: "
             << mysql_error(conn) << endl;
        mysql_close(conn);
        return 1;
    }

    cout << "\nConnected to TiDB successfully!" << endl;

    int choice;

    do {
        cout << "\n===== GAME LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Show all games" << endl;
        cout << "2. Add new game" << endl;
        cout << "3. Update game" << endl;
        cout << "4. Delete game" << endl;
        cout << "5. Search game" << endl;
        cout << "6. Exit" << endl;

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                showGames(conn);
                break;

            case 2:
                addGame(conn);
                break;

            case 3:
                updateGame(conn);
                break;

            case 4:
                deleteGame(conn);
                break;

            case 5:
                searchGame(conn);
                break;

            case 6:
                cout << "\nThank you for using Game Library!" << endl;
                cout << "Closing database connection..." << endl;
                break;

            default:
                cout << "Invalid choice! Try again." << endl;
        }

    } while (choice != 6);

    mysql_close(conn);

    cout << "Database connection closed." << endl;
    cout << "Goodbye!" << endl;

    return 0;
}
