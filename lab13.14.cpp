#include <iostream>
#include <string>
using namespace std;

struct Book {
    string title;
    string author;
    int year;
};

int main() {

    Book catalog[3];

    // Input book details
    for (int i = 0; i < 3; i++) {

        cout << "Enter Book " << i + 1 << " Details:" << endl;

        cout << "Title: ";
        getline(cin, catalog[i].title);

        cout << "Author's Name: ";
        getline(cin, catalog[i].author);

        cout << "Year: ";
        cin >> catalog[i].year;
        cin.ignore();
    }

    // Search keyword
    string keyword;

    cout << "Search keyword: ";
    getline(cin, keyword);

    bool found = false;

    cout << "\nMatches Found:" << endl;

    // Search in catalog
    for (int i = 0; i < 3; i++) {

        if (catalog[i].title.find(keyword) != string::npos ||
            catalog[i].author.find(keyword) != string::npos) {

            cout << catalog[i].author << " ("
                 << catalog[i].year << ") - "
                 << catalog[i].title;

            cout << " [Title Length: "
                 << catalog[i].title.length() << "]"
                 << endl;

            found = true;
        }
    }

    if (found == false) {
        cout << "No matching books found." << endl;
    }

    return 0;
}
