#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>

using namespace std;

// Function to clear the screen (platform-dependent)
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else  // For Unix-based systems (Linux/macOS)
        system("clear");
    #endif
}

// Function to ask user if they want to return to the main menu or exit
bool askToPlayAgain() {
    clearScreen();
    cout<<"\033[34m";
    cout<<"+------------------------------------------+"<<endl;
    cout<<"|    Do you want to play again or exit?    |" << endl;
    cout<<"+------------------------------------------+"<<endl;
    cout<<"+--------------------------+"<<endl;
    cout<<"|  1:Return to Main Menu   |" << endl;
    cout<<"+--------------------------+"<<endl;
    cout<<"+--------------------------+"<<endl;
    cout<<"|       2:Exit Game        |" << endl;
    cout<<"+--------------------------+"<<endl;
    int choice;
    cout<<"\nEnter your choice: ";
    cin >> choice;

    if (choice == 1) {
        clearScreen();
        return true;  // Return to the main menu
    } else if (choice == 2) {
        return false;  // Exit the game
    } else {
        cout<< "Invalid choice. Exiting game." <<"\033[0m"<< endl;
        return false;  // Exit the game if the input is invalid
    }
}

void waitForKeyPress() {
    cout <<"\033[31m"<< "\nPress any key to continue..."<<"\033[0m";
    cin.ignore();  // To clear the buffer if needed
    cin.get();  // Wait for any key press
    clearScreen();
}

// Function to read words from a file
vector<string> getWordsFromFile(const string &filename) {
    vector<string> words;
    string word;

    // cout << "Attempting to open file: " << filename << endl;
    ifstream file(filename);

    if (!file.is_open()) {
        cout <<"\033[31m"<< "Error: Could not open file " << filename <<"\033[0m"<< endl;
        exit(1);  // Exit if the file cannot be opened
    }

    while (getline(file, word)) {
        words.push_back(word);
    }
    file.close();

    return words;
}

string getRandomWord(const string &category, const string &difficulty) {
    vector<string> words;
    string filePath;

    // Setting the correct file path based on the category and difficulty
    if (category == "movies") {
        if (difficulty == "easy") {
            // File path for easy level
            filePath = "movies.easy.txt";
        }
        else if (difficulty == "medium") {
            // File path for medium level
            filePath = "movies.medium.txt";
        }
        else if (difficulty == "hard") {
            // File path for hard level
            filePath = "movies.hard.txt";
        }
    }

    // Setting the correct file path based on the category and difficulty
    if (category == "Games") {
        if (difficulty == "easy") {
            // File path for easy level
            filePath = "games.easy.txt";
        }
        else if (difficulty == "medium") {
            // File path for medium level
            filePath = "games.medium.txt";
        }
        else if (difficulty == "hard") {
            // File path for hard level
            filePath = "games.hard.txt";
        }
    }


    // Setting the correct file path based on the category and difficulty
    if (category == "Books") {
        if (difficulty == "easy") {
            // File path for easy level
            filePath = "books.easy.txt";
        }
        else if (difficulty == "medium") {
            // File path for medium level
            filePath = "books.medium.txt";
        }
        else if (difficulty == "hard") {
            // File path for hard level
            filePath = "books.hard.txt";
        }
    }
    // Now that we have the correct filePath, we can directly call getWordsFromFile.
    words = getWordsFromFile(filePath);  // Get words from the specific file

    srand(time(0));  // Seed random number generator
    int randomIndex = rand() % words.size();  // Get random index for the word
    return words[randomIndex];  // Return the random word
}

// Function to display the current state of the guessed word with spaces
void displayWord(const string &word, const vector<bool> &guessed) {
    cout<<"\033[36m";
    for (int i = 0; i < word.length(); ++i) {
        if (word[i] == ' ') {  // If the character is a space, just display it
            cout << "  ";  // Print two spaces to separate the words
        } else if (guessed[i]) {  // If the letter is guessed, display it
            cout << word[i] << " ";
        } else {  // If the letter is not guessed, display an underscore
            cout << "_ ";
        }
    }
    cout << endl<<"\033[0m";
}

// Function to display the current hangman figure based on incorrect guesses
void displayHangman(int incorrectGuesses) {
    cout << "\033[33m";  // Set color to yellow

    cout << "\nHangman: " << endl;
    switch (incorrectGuesses) {
        case 0:
            cout << "  _______ " << endl;
            cout << " |       |" << endl;
            cout << " |       " << endl;
            cout << " |      " << endl;
            cout << " |       " << endl;
            cout << " |       " << endl;
            cout << " |_______ " << endl;
            break;
        case 1:
            cout << "  _______ " << endl;
            cout << " |       |" << endl;
            cout << " |       O" << endl;
            cout << " |      " << endl;
            cout << " |       " << endl;
            cout << " |       " << endl;
            cout << " |_______ " << endl;
            break;
        case 2:
            cout << "  _______ " << endl;
            cout << " |       |" << endl;
            cout << " |       O" << endl;
            cout << " |       |" << endl;
            cout << " |       " << endl;
            cout << " |       " << endl;
            cout << " |_______ " << endl;
            break;
        case 3:
            cout << "  _______ " << endl;
            cout << " |       |" << endl;
            cout << " |       O" << endl;
            cout << " |      /|" << endl;
            cout << " |       " << endl;
            cout << " |       " << endl;
            cout << " |_______ " << endl;
            break;
        case 4:
            cout << "  _______ " << endl;
            cout << " |       |" << endl;
            cout << " |       O" << endl;
            cout << " |      /|\\" << endl;
            cout << " |       " << endl;
            cout << " |       " << endl;
            cout << " |_______ " << endl;
            break;
        case 5:
            cout << "  _______ " << endl;
            cout << " |       |" << endl;
            cout << " |       O" << endl;
            cout << " |      /|\\" << endl;
            cout << " |      / " << endl;
            cout << " |       " << endl;
            cout << " |_______ " << endl;
            break;
        case 6:
            cout << "  _______ " << endl;
            cout << " |       |" << endl;
            cout << " |       O" << endl;
            cout << " |      /|\\" << endl;
            cout << " |      / \\" << endl;
            cout << " |       " << endl;
            cout << " |_______ " << endl;
            break;
    }

    cout << "\033[0m";  // Reset color to default
}

// Function to check if the user has won
bool hasWon(const vector<bool> &guessed, const string &word) {
    for (int i = 0; i < word.length(); ++i) {
        if (word[i] != ' ' && !guessed[i]) {  // Ignore spaces, they don't need to be guessed
            return false;
        }
    }
    return true;
}
void instructions() {
    clearScreen();
    cout << "\033[92m";
    cout << "                                            +----------------+"<<endl;
    cout << "                                            |                |"<<endl;
    cout << "                                            |  INSTRUCTIONS  |"<<endl;
    cout << "                                            |                |"<<endl;
    cout << "                                            +----------------+"<<endl;
    cout<<"\033[0m";
    cout<<"\033[38;5;50m";
    cout << "\n1. Start the Game: A word will be randomly chosen from your selected genre, and it will be represented by blank spaces (e.g. _ _ _ _, for a four lettered word)." << endl<<endl;
    cout << "2. Chances: You'll have 6 chances to guess the word successfully, else you'll lose the game." << endl<<endl;
    cout << "3. If Playing Timed Mode, must guess the word within time limit." << endl<<endl;
    cout << "4. Guessing a Letter: If the guessed word is correct, it will be revealed in the correct position and your chances will be retained." << endl<<endl;
    cout << "5. Track of Game:\n   ->Correct guesses fill the blanks\n   ->Incorrect Guesses reduce the number of chances." << endl<<endl;
    cout << "6. Winning: Guessing all the words correctly will result in VICTORY." << endl<<endl;
    cout << "7. Losing: If you use up all 6 chances before completing the word, you LOSE the game." << endl<<endl;;
    cout << "\033[0m";

    // Prompt user to press any key to return to the Main Menu
    cout << "\033[92m" << "\nPress any key to return to the Main Menu." << "\033[0m";

    // Wait for any key press
    waitForKeyPress();
    clearScreen();  // Clear the screen
}

void twoplayer() {
    clearScreen();

    string player1, player2;
    cout << "Enter name of Player 1: ";
    cin >> player1;
    cout << "Enter name of Player 2: ";
    cin >> player2;

    clearScreen();

    int score1 = 0, score2 = 0;
    const int TIME_LIMIT = 100; // 1m 40s in seconds

    // Load words from file
    vector<string> words;
    ifstream file("2players.txt");
    if (!file.is_open()) {
        cout << "Error: Could not open the file with words.\n";
        return;
    }

    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            words.push_back(line);
        }
    }
    file.close();

    if (words.empty()) {
        cout << "Error: No words found in the file.\n";
        return;
    }

     // Seed random generator
    srand(time(nullptr));

    auto playTurn = [&](const string& playerName, int& score) {
        cout << playerName << "'s turn\n";
        auto startTime = chrono::steady_clock::now();

        while (true) {
            auto currentTime = chrono::steady_clock::now();
            auto elapsedSeconds = chrono::duration_cast<chrono::seconds>(currentTime - startTime).count();

            if (elapsedSeconds >= TIME_LIMIT) break;

            // Select a random word
            string word = words[rand() % words.size()];
            vector<bool> guessed(word.length(), false);
            int wrong = 0;

            while (wrong < 6 && !hasWon(guessed, word)) {
                clearScreen();
                cout << "\n" << playerName;
                cout << "\nTime remaining: " << TIME_LIMIT - elapsedSeconds << " seconds\n";
                displayWord(word, guessed); // Display current word state
                displayHangman(wrong);      // Display hangman graphic
                cout << "Wrong guesses: " << wrong << "/6\n";
                cout << "Guess a letter: ";

                char guess;
                cin >> guess;
                guess = tolower(guess);

                bool found = false;
                for (int i = 0; i < word.length(); i++) {
                    if (word[i] == guess) {
                        guessed[i] = true;
                        found = true;
                    }
                }

                if (!found)wrong++;
                if(wrong == 6){
            clearScreen();
            cout << "\033[31m";
            cout << "\033[33m \nYOU HAVE BEEN HANGED\n \033[31m";
            cout << "  _______ " << endl;
            cout << " |       |" << endl;
            cout << " |       O" << endl;
            cout << " |      /|\\" << endl;
            cout << " |      / \\" << endl;
            cout << " |       " << endl;
            cout << " |_______ " << endl;
                }
            }

            if (hasWon(guessed, word)) {
                cout << "\nCorrect! The word was: " << word << endl;
                score++;
            } else {
                cout << "\nOut of guesses! The word was: " << word << endl;
            }

            waitForKeyPress();
        }
    };

    // Player 1's turn
    playTurn(player1, score1);

    // Player 2's turn
    playTurn(player2, score2);

    // Display final results
    cout << "\nGame Over!\n";
    cout << player1 << "'s score: " << score1 << " words\n";
    cout << player2 << "'s score: " << score2 << " words\n";

    if (score1 > score2){
        cout << player1 << " wins!\n";
        waitForKeyPress();
}
    else if (score2 > score1){
        cout << player2 << " wins!\n";
        waitForKeyPress();
    }
    else {
        cout << "It's a tie!\n";
        waitForKeyPress();
    }
}

void tutorialplay() {
    clearScreen();
    string tutorialWord = "cat";
    vector<bool> guessed(tutorialWord.length(), false);
    int incorrectGuesses = 0;
    vector<char> incorrectGuessesList;

    clearScreen();
    cout <<"\033[34m";
    cout <<"+-----------------------------------+"<<endl;
    cout <<"|   WELCOME TO THE TUTORIAL MODE!   |"<<endl;
    cout <<"+-----------------------------------+"<<endl;
    cout <<"\033[0m\n";
    cout <<"\033[34m"<< "Try to guess the word!"<<"\033[0m"<<endl<<endl;
    cout <<"\033[36m" << "(Hint: It's a common household pet)\n"<<"\033[0m";

    cout <<"\033[36m"<< "Try guessing the letter \"a\" (correct guess) and then an incorrect letter, like \"z\".\n"<<"\033[0m";
    while (incorrectGuesses < 6) {
        cout <<"\033[34m"<< "\nCurrent Word: ";
        displayWord(tutorialWord, guessed);
        displayHangman(incorrectGuesses);

        cout <<"\033[34m"<< "\nIncorrect guesses: ";
        for (char ch : incorrectGuessesList) {
            cout << ch << " ";
        }

        cout << "\n\nEnter a letter: ";
        char guess;
        cin >> guess;
        guess = tolower(guess);
        cout<<"\033[0m";

        bool found = false;
        for (int i = 0; i < tutorialWord.length(); ++i) {
            if (tutorialWord[i] == guess) {
                    clearScreen();
                guessed[i] = true;
                found = true;
            }
        }

        if (!found) {
            incorrectGuesses++;
            incorrectGuessesList.push_back(guess);
        }

        if (hasWon(guessed, tutorialWord)) {
            clearScreen();
            cout << "\033[32mCongratulations! You've guessed the word!\n"<<"\033[0m";
            cout <<"\033[34m"<< "The word was: "<<"\033[0m";
            cout <<"\033[36m";
            displayWord(tutorialWord, guessed);
            cout<<"\033[0m"<<endl;;
            waitForKeyPress();
            return;
        }

        if (guess != 'c' && guess != 'a' && guess != 't') {
                clearScreen();
            cout <<"\033[33m"<< "Oops! That's incorrect. Try guessing the correct letters to complete the word.\n"<<"\033[0m";
        }
    }

    if (incorrectGuesses == 6) {
        cout <<"\033[34m"<< "\nThe correct word was: "<<"\033[0m"<<"\033[36m" << tutorialWord <<"\033[36m"<< endl<<endl;;
        waitForKeyPress();
            return;
    }
}

int Main_menu()
{
        cout <<"\033[32m";
        cout<<"+------------------------------+"<<endl;
        cout<<"|           MAIN MENU          |"<<endl;
        cout<<"+------------------------------+"<<endl;
        cout<<"\n    WELCOME TO "<<"HANGMAN"<<" GAME!\n"<<"\033[0m" << endl;
        cout<<"\033[36m";
        cout<<"+-------------------------------+"<<endl;
        cout<<"| Please Select an Option Below |"<<endl;
        cout<<"+-------------------------------+"<<endl;
        cout<<"+------------------------+"<<endl;
        cout<<"|   1:Show Instructions  |"<<endl;
        cout<<"+------------------------+"<<endl;
        cout<<"+------------------------+"<<endl;
        cout<<"|   2:Play Tutorial      |"<<endl;
        cout<<"+------------------------+"<<endl;
        cout<<"+------------------------+"<<endl;
        cout<<"|   3:Play Game          |"<<endl;
        cout<<"+------------------------+"<<endl;
        cout<<"+------------------------+"<<endl;
        cout<<"|   4:2-Players timed    |"<<endl;
        cout<<"+------------------------+"<<endl;
        cout<<"+------------------------+"<<endl;
        cout<<"|   5:Exit               |"<<endl;
        cout<<"+------------------------+"<<endl;
        int choicetoplay;
        cout<<"\nEnter Your Choice (1-5): ";
        cin>>choicetoplay;
        cout<<"\033[0m";
        return choicetoplay;
}
int main() {
    string category, word, difficulty;
    int incorrectGuesses = 0, choice2;
    vector<char> incorrectGuessesList;
    bool playAgain = true;

    while (playAgain) {
        // Main Menu Prompt
        int choicetoplay = Main_menu();

        // Show Instructions
        if (choicetoplay == 1) {
            instructions();
            continue;  // After instructions, go back to the Main Menu
        }

        // Play Tutorial
        else if (choicetoplay == 2) {
            tutorialplay();
        }

        else if (choicetoplay == 4) {
            twoplayer();
        }

        else if (choicetoplay == 5) {
            cout << "\nThank you for playing! Goodbye!\n";
                exit(0); // Terminates the program
                break;
        }

        // Play the Game
        else if (choicetoplay == 3) {
            clearScreen();

            // Category Selection
            cout << "\033[31m";
            cout << "+------------------------------+" << endl;
            cout << "|      SELECT A CATEGORY:      |" << endl;
            cout << "+------------------------------+" << endl;
            cout << "+------------+" << endl;
            cout << "|  1:MOVIES  |" << endl;
            cout << "+------------+" << endl;
            cout << "+------------+" << endl;
            cout << "|  2:GAMES   |" << endl;
            cout << "+------------+" << endl;
            cout << "+------------+" << endl;
            cout << "|  3:BOOKS   |" << endl;
            cout << "+------------+" << endl;
            cout << "\nENTER YOUR CHOICE (1-3): ";
            int choice;
            cin >> choice;
            cout << "\033[0m" << endl;

            if (choice == 1) category = "movies";

            else if (choice == 2) category = "Games";
            else if (choice == 3) category = "Books";
            else {
                cout << "Invalid choice. Exiting game." << "\033[0m" << endl;
                return 0;
            }

                cout << "\033[33m";
                cout << "+------------------------------+" << endl;
                cout << "| SELECT THE DIFFICULTY LEVEL: |" << endl;
                cout << "+------------------------------+" << endl;
                cout << "+------------+" << endl;
                cout << "|   1:EASY   |" << endl;
                cout << "+------------+" << endl;
                cout << "+------------+" << endl;
                cout << "|  2:MEDIUM  |" << endl;
                cout << "+------------+" << endl;
                cout << "+------------+" << endl;
                cout << "|   3:HARD   |" << endl;
                cout << "+------------+" << endl;
                cout << "\nSELECT THE LEVEL (1-3): ";
                cin >> choice2;

               if (choice2 == 1) difficulty = "easy";
                else if (choice2 == 2) difficulty = "medium";
                else if (choice2 == 3) difficulty = "hard";

            word = getRandomWord(category, difficulty);
            vector<bool> guessed(word.length(), false);

            // Game Loop
            int hintCount = word.length() / 6;  // Number of hints based on word length.

            while (incorrectGuesses < 6) {
                clearScreen();  // Update the screen instead of clearing it every time
                cout << "\033[36m" << "\nCurrent word: " << "\033[0m";
                displayWord(word, guessed);  // Display current word state
                displayHangman(incorrectGuesses);  // Display hangman state

                cout << "\033[35m" << "\nIncorrect guesses: " << "\033[0m";
                for (char ch : incorrectGuessesList) {
                    cout << "\033[35m" << ch << " " << "\033[0m";
                }

                cout <<"\033[35m"<< "\nHints remaining: " << hintCount;
                cout << "\nEnter a letter (or '*' for a hint): "<<"\033[35m";
                char guess;
                cin >> guess;
                guess = tolower(guess);

                // Hint logic
                if (guess == '*') {
                    if (hintCount > 0) {
                        bool hintProvided = false;

                        for (int i = 0; i < word.length(); ++i) {
                            if (!guessed[i] && word[i] != ' ') {
                                guessed[i] = true;
                                cout << "\nHint: Letter '" << word[i] << "' has been revealed!\n";
                                hintCount--;
                                hintProvided = true;
                                break;
                            }
                        }

                        if (!hintProvided) {
                            cout << "\nNo more unguessed letters available for hints!";
                        }
                    } else {
                        cout << "\nNo hints left!";
                    }

                    // Check win condition immediately after revealing a hint
                    if (hasWon(guessed, word)) {
                        clearScreen();
                        displayWord(word, guessed);
                        cout << "\033[32m\nCongratulations! You've guessed the word: " << word << "\033[0m\n";
                        break;
                    }

                    waitForKeyPress();
                    continue;  // Skip the rest of the loop
                }

                // Check if the guess is correct
                bool found = false;
                for (int i = 0; i < word.length(); ++i) {
                    if (word[i] == guess && !guessed[i]) {
                        guessed[i] = true;
                        found = true;
                    }
                }

                if (!found) {
                    incorrectGuesses++;
                    incorrectGuessesList.push_back(guess);
                }

                // Check win condition after regular guess
                if (hasWon(guessed, word)) {
                    clearScreen();
                    displayWord(word, guessed);
                    cout << "\033[32m" << "\nCongratulations! You've guessed the word: " << word << "\033[0m" << endl;
                    break;
                }
            }

            // If the player runs out of attempts
            if (incorrectGuesses == 6) {
                clearScreen();
                cout << "\033[31m";
                cout << "\033[33m \nYOU HAVE BEEN HANGED\n \033[31m";
            cout << "  _______ " << endl;
            cout << " |       |" << endl;
            cout << " |       O" << endl;
            cout << " |      /|\\" << endl;
            cout << " |      / \\" << endl;
            cout << " |       " << endl;
            cout << " |_______ " << endl;
                cout << "\nSorry, you lost! The word was: " << word << endl;
                cout << "\033[0m";
            }

            // Ask to play again
            waitForKeyPress();
            playAgain = askToPlayAgain();
            if (!playAgain) {
                cout << "Thanks for playing! Goodbye!" << endl;
                return 0;
            }

            incorrectGuesses = 0;
            incorrectGuessesList.clear();
        }

        else {
            cout << "Invalid Choice, Exiting Game" << endl;
            return 0;
        }

        // Reset state for next loop
        incorrectGuesses = 0;
        incorrectGuessesList.clear();
    }

    return 0;
}
