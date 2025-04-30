/*
* Author: <Caleb Brace>
* Description: <This program simulates a wizarding login portal system
* where a user can enter their information and then search for spells in provided spell
* books. It must prevent from accessing certain types of spells. Varying attributes of the user
* are displayed as well as spell information.>
*/

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Structure representing a spell
struct spell {
    string name;
    float success_rate;
    string effect;
};

// Structure representing a spellbook, containing spells
struct spellbook {
    string title;
    string author;
    int num_pages;
    int edition;
    int num_spells;
    float avg_success_rate;
    spell* spells;
};

// Structure representing a wizard
struct wizard {
    string name;
    int id;
    string password;
    string position_title;
    float beard_length;
};

/*
* Function: create_spells
* Description: Allocates a dynamic array of spells of the requested size.
* Parameters: size - number of spell objects to allocate
* Returns: Pointer to dynamically allocated array of spells
* Side effects: Allocates memory on the heap
*/

spell* create_spells(int size) {
    return new spell[size];
}

/*
* Function: read_spell_data
* Description: Reads a single spell from the input file.
* Parameters: file - reference to an open ifstream pointing at the spellbook data
* Returns: A spell structure with populated data
* Side effects: Reads from file stream
*/

spell read_spell_data(ifstream& file) {
    spell s;
    file >> s.name >> s.success_rate >> s.effect;
    return s;
}

/*
* Function: create_spellbooks
* Description: Allocates a dynamic array of spellbooks.
* Parameters: size - number of spellbook objects to allocate
* Returns: Pointer to dynamically allocated array of spellbooks
* Side effects: Allocates memory on the heap
*/

spellbook* create_spellbooks(int size) {
    return new spellbook[size];
}

/*
* Function: read_spellbook_data
* Description: Reads spellbook information and all its spells from file.
* Parameters: file - reference to an open ifstream pointing at the spellbook data
* Returns: A spellbook structure with populated data
* Side effects: Reads from file, allocates memory for spells
*/

spellbook read_spellbook_data(ifstream& file) {
    spellbook sb;
    file >> sb.title >> sb.author >> sb.num_pages >> sb.edition >> sb.num_spells;
    sb.spells = create_spells(sb.num_spells);

    float total_success_rate = 0.0;
    for (int i = 0; i < sb.num_spells; ++i) {
        sb.spells[i] = read_spell_data(file);
        total_success_rate += sb.spells[i].success_rate;
    }
    sb.avg_success_rate = total_success_rate / sb.num_spells;

    return sb;
}

/*
* Function: delete_spells
* Description: Frees memory of a spell array and nullifies pointer.
* Parameters: spells - reference to pointer of spell array
* Returns: None
* Side effects: Deallocates memory, sets pointer to nullptr
*/

void delete_spells(spell*& spells) {
    delete[] spells;
    spells = nullptr;
}

/*
* Function: delete_spellbooks
* Description: Frees memory of spellbooks and their nested spell arrays.
* Parameters: spellbooks - reference to pointer of spellbook array, size
* - number of spellbooks
* Returns: None
* Side effects: Deallocates memory, sets pointer to nullptr
*/
void delete_spellbooks(spellbook*& spellbooks, int size) {
    for (int i = 0; i < size; ++i) {
        delete_spells(spellbooks[i].spells);
    }
    delete[] spellbooks;
    spellbooks = nullptr;
}

/*
* Function: create_wizards
* Description: Allocates a dynamic array of wizards.
* Parameters: size - number of wizard objects to allocate
* Returns: Pointer to dynamically allocated array of wizards
* Side effects: Allocates memory on the heap
*/
wizard* create_wizards(int size) {
    return new wizard[size];
}

/*
* Function: read_wizard_data
* Description: Reads wizard data from file and populates an array.
* Parameters: file - open ifstream, size - reference to store number of wizards read
* Returns: Pointer to dynamically allocated array of wizard structs
* Side effects: Reads from file, allocates memory
*/
wizard* read_wizard_data(ifstream& file, int& size) {
    file >> size;
    wizard* wizards = create_wizards(size);
    for (int i = 0; i < size; ++i) {
        file >> wizards[i].name >> wizards[i].id >> wizards[i].password >> wizards[i].position_title >> wizards[i].beard_length;
    }
    return wizards;
}

/*
* Function: wizard_login
* Description: Prompts user for login and validates against wizard credentials.
* Parameters: wizards - pointer to wizard array, wizard_count - number of wizards
* Returns: Index of logged-in wizard, or -1 if login failed
* Side effects: Interacts with user, reads input
*/

int wizard_login(wizard* wizards, int wizard_count) {
    int id_attempt;
    string password_attempt;
    for (int attempts = 0; attempts < 3; ++attempts) {
        cout << "Enter your id: ";
        cin >> id_attempt;
        cout << "Enter your password: ";
        cin >> password_attempt;
        for (int i = 0; i < wizard_count; ++i) {
            if (wizards[i].id == id_attempt && wizards[i].password == password_attempt) {
                return i; // Return index of logged-in wizard
            }
        }
        cout << "Incorrect id or password\n";
    }
    return -1; // Failed login
}


/*
* Function: main
* Description: Driver function that orchestrates file reading, login, and menu interaction.
* Parameters: None
* Returns: int - exit code
* Side effects: File I/O, memory allocation, user interaction
*/

int main() {
    string wizard_filename, spellbook_filename;
    ifstream wizard_file, spellbook_file;

    cout << "Enter the wizard info file: ";
    cin >> wizard_filename;
    wizard_file.open(wizard_filename);
    if (!wizard_file.is_open()) {
        cerr << "Error: Failed to open wizard file.\n";
        return 1;
    }

    cout << "Enter the spellbook info file name: ";
    cin >> spellbook_filename;
    spellbook_file.open(spellbook_filename);
    if (!spellbook_file.is_open()) {
        cerr << "Error: Failed to open spellbook file.\n";
        return 1;
    }

    // Read wizard data
    int wizard_count;
    wizard* wizards = read_wizard_data(wizard_file, wizard_count);

    // Read spellbook data
    int spellbook_count;
    spellbook_file >> spellbook_count;
    spellbook* spellbooks = create_spellbooks(spellbook_count);
    for (int i = 0; i < spellbook_count; ++i) {
        spellbooks[i] = read_spellbook_data(spellbook_file);
    }

    // Login
    int logged_in_index = wizard_login(wizards, wizard_count);
    if (logged_in_index == -1) {
        cout << "Failed to login after 3 attempts. Exiting program.\n";
        delete[] wizards;
        delete_spellbooks(spellbooks, spellbook_count);
        return 1;
    }

    // Successful login
    wizard logged_in_wizard = wizards[logged_in_index];
    cout << "\nWelcome, " << logged_in_wizard.name << endl;
    cout << "ID: " << logged_in_wizard.id << endl;
    cout << "Status: " << logged_in_wizard.position_title << endl;
    cout << "Beard Length: " << logged_in_wizard.beard_length << endl;
    cout << "Welcome to Pogwarts, land of the Pog and home of the warts!\n";

    int choice;
    do {
        cout << "Which option would you like to choose?\n";
        cout << "1. Display all\n";
        cout << "2. Search spellbook by its name\n";
        cout << "3. Search spells by their effect\n";
        cout << "4. Quit\n";
        cout << "Your Choice: ";
        cin >> choice;

        if (choice == 1) {
            for (int i = 0; i < spellbook_count; ++i) {
                cout << "\nSpellbook: " << spellbooks[i].title << " by " << spellbooks[i].author << endl;
                for (int j = 0; j < spellbooks[i].num_spells; ++j) {
                    if (logged_in_wizard.position_title == "Student" &&
                        (spellbooks[i].spells[j].effect == "death" || spellbooks[i].spells[j].effect == "poison")) {
                        continue;
                    }
                    cout << spellbooks[i].spells[j].name << " " << spellbooks[i].spells[j].success_rate << " " << spellbooks[i].spells[j].effect << endl;
                }
            }
        }
        // You would continue with case 2 and case 3
        else if (choice == 2) {
            cout << "Enter the spellbook name: ";
            string search_title;
            cin >> search_title;
            bool found = false;
            for (int i = 0; i < spellbook_count; ++i) {
                if (spellbooks[i].title == search_title) {
                    cout << "\nSpellbook: " << spellbooks[i].title << " by " << spellbooks[i].author << endl;
                    for (int j = 0; j < spellbooks[i].num_spells; ++j) {
                        if (logged_in_wizard.position_title == "Student" &&
                            (spellbooks[i].spells[j].effect == "death" || spellbooks[i].spells[j].effect == "poison")) {
                            continue;
                        }
                        cout << spellbooks[i].spells[j].name << " " << spellbooks[i].spells[j].success_rate << " " << spellbooks[i].spells[j].effect << endl;
                    }
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "No spellbook found with that name.\n";
            }
        }
        else if (choice == 3) {
            cout << "Enter the spell effect: ";
            string effect;
            cin >> effect;

            bool valid_effect = false;
            if (logged_in_wizard.position_title == "Student") {
                valid_effect = (effect == "fire" || effect == "bubble" || effect == "memory_loss");
            } else {
                valid_effect = (effect == "fire" || effect == "bubble" || effect == "memory_loss" || effect == "death" || effect == "poison");
            }

            while (!valid_effect) {
                cout << "Error: Invalid spell effect\n";
                cout << "Enter the spell effect: ";
                cin >> effect;
                if (logged_in_wizard.position_title == "Student") {
                    valid_effect = (effect == "fire" || effect == "bubble" || effect == "memory_loss");
                } else {
                    valid_effect = (effect == "fire" || effect == "bubble" || effect == "memory_loss" || effect == "death" || effect == "poison");
                }
            }

            cout << "How would you like the information displayed?\n";
            cout << "1. Print to screen (Press 1)\n";
            cout << "2. Print to file (Press 2)\n";
            int output_choice;
            cin >> output_choice;
            while (output_choice != 1 && output_choice != 2) {
                cout << "Invalid choice. Please enter 1 or 2: ";
                cin >> output_choice;
            }

            if (output_choice == 1) {
                for (int i = 0; i < spellbook_count; ++i) {
                    for (int j = 0; j < spellbooks[i].num_spells; ++j) {
                        if (spellbooks[i].spells[j].effect == effect) {
                            cout << spellbooks[i].spells[j].name << " " << spellbooks[i].spells[j].success_rate << " " << spellbooks[i].spells[j].effect << endl;
                        }
                    }
                }
            }
            else {
                cout << "Please provide desired filename: ";
                string filename;
                cin >> filename;
                ofstream outfile(filename, ios::app);
                for (int i = 0; i < spellbook_count; ++i) {
                    for (int j = 0; j < spellbooks[i].num_spells; ++j) {
                        if (spellbooks[i].spells[j].effect == effect) {
                            outfile << spellbooks[i].spells[j].name << " " << spellbooks[i].spells[j].success_rate << " " << spellbooks[i].spells[j].effect << endl;
                        }
                    }
                }
                outfile.close();
                cout << "Requested information appended to file.\n";
            }
        }
    } while (choice != 4);

    cout << "Bye!\n";

    // Cleanup
    delete[] wizards;
    delete_spellbooks(spellbooks, spellbook_count);
    return 0;
}

