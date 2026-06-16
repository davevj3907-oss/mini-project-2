#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>

using namespace std;

class Content {
public:
    string title, platform, status;
    int views;

    // Display content details
    void display() {
        cout << "Title    : " << title << endl;
        cout << "Platform : " << platform << endl;
        cout << "Views    : " << views << endl;
        cout << "Status   : " << status << endl;
    }
};

// Add new content and save to file
void addContent() {
    Content c;

    cin.ignore();

    cout << "Enter Title: ";
    getline(cin, c.title);

    cout << "Enter Platform: ";
    getline(cin, c.platform);

    cout << "Enter Views: ";
    cin >> c.views;
    cin.ignore();

    cout << "Enter Status: ";
    getline(cin, c.status);

    ofstream file("content_list.txt", ios::app);

    file << c.title << "|"
         << c.platform << "|"
         << c.views << "|"
         << c.status << endl;

    file.close();

    cout << "Content added successfully!\n";
}

// Read all content from file
vector<Content> readContents() {
    vector<Content> list;
    ifstream file("content_list.txt");

    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        Content c;
        string temp;

        getline(ss, c.title, '|');
        getline(ss, c.platform, '|');
        getline(ss, temp, '|');
        c.views = stoi(temp);
        getline(ss, c.status, '|');

        list.push_back(c);
    }

    file.close();
    return list;
}

// Display numbered list
void displayList(vector<Content>& list) {
    if (list.empty()) {
        cout << "No content found.\n";
        return;
    }

    cout << "\n----- Content List -----\n";
    for (int i = 0; i < list.size(); i++) {
        cout << i + 1 << ". "
             << list[i].title
             << " (" << list[i].platform << ")\n";
    }
}

// Save updated list to file
void saveContents(vector<Content>& list) {
    ofstream file("content_list.txt");

    for (Content c : list) {
        file << c.title << "|"
             << c.platform << "|"
             << c.views << "|"
             << c.status << endl;
    }

    file.close();
}

// Update status
void updateStatus() {
    vector<Content> list = readContents();

    displayList(list);

    int num;
    cout << "\nEnter content number to update: ";
    cin >> num;

    if (num < 1 || num > list.size()) {
        cout << "Invalid number!\n";
        return;
    }

    cin.ignore();
    cout << "Enter new status: ";
    getline(cin, list[num - 1].status);

    saveContents(list);

    cout << "Status updated successfully!\n";
}

// Delete content
void deleteContent() {
    vector<Content> list = readContents();

    displayList(list);

    int num;
    cout << "\nEnter content number to delete: ";
    cin >> num;

    if (num < 1 || num > list.size()) {
        cout << "Invalid number!\n";
        return;
    }

    list.erase(list.begin() + num - 1);

    saveContents(list);

    cout << "Content deleted successfully!\n";

    displayList(list);
}

int main() {
    int choice;

    do {
        cout << "\n===== Content Management System =====\n";
        cout << "1. Add Content\n";
        cout << "2. View Content List\n";
        cout << "3. Update Status\n";
        cout << "4. Delete Content\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addContent();
                break;

            case 2: {
                vector<Content> list = readContents();
                displayList(list);
                break;
            }

            case 3:
                updateStatus();
                break;

            case 4:
                deleteContent();
                break;

            case 5:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
