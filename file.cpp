#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <string>
#include <vector>
#include <algorithm> // for transform
using namespace std;

// ============================
// Player Class
// ============================
class Player {
private:
    int guessesArray[10];
    string username;
    unsigned int difficultyLevel;
    static const unsigned int MAX_DIFFICULTY_LEVEL = 3;

public:
    Player(string username, unsigned int level = 1) {
        setUsername(username);
        setDifficultyLevel(level);
        resetGuessesArray();
    }

    void setDifficultyLevel(unsigned int level) {
        if (level >= 1 && level <= MAX_DIFFICULTY_LEVEL) {
            difficultyLevel = level;
        } else {
            difficultyLevel = 1;
        }
    }

    int getDifficultyLevel() {
        return difficultyLevel;
    }

    string getUsername() {
        return username;
    }

    void setUsername(string name) {
        username = name;
    }

    void setGuesses(unsigned int numGuesses) {
        bool inserted = false;
        for (int i = 0; i < 10; ++i) {
            if (guessesArray[i] == 0 && !inserted) {
                guessesArray[i] = numGuesses;
                inserted = true;
            }
        }
        if (!inserted) {
            for (int i = 1; i < 10; ++i) {
                guessesArray[i - 1] = guessesArray[i];
            }
            guessesArray[9] = numGuesses;
        }
    }

    string generateStatistics() {
        string temp = "Guesses: ";
        double totalGuesses = 0;
        int count = 0;
        for (int i = 0; i < 10; ++i) {
            if (guessesArray[i] != 0) {
                temp += to_string(guessesArray[i]);
                if (i < 9 && guessesArray[i + 1] != 0) {
                    temp += " ";
                }
                totalGuesses += guessesArray[i];
                count++;
            }
        }
        if (count > 0) {
            double averageGuesses = totalGuesses / count;
            temp += "\nAverage Guesses: " + to_string(averageGuesses);
        } else {
            temp += "\nAverage Guesses: 0";
        }
        return temp;
    }

    void resetGuessesArray() {
        for (int i = 0; i < 10; ++i) {
            guessesArray[i] = 0;
        }
    }
};

// ============================
// Hangman Class
// ============================
class Hangman {
public:
    static const int ALPHABET_SIZE = 26;
    static const int ASCII_ROWS = 7;
    static const int ASCII_COLS = 8;

    Hangman(string filename, string username);
    int selectGameLevel();
    int generateRandomNumber();
    string selectRandomWord(int random_number);
    void loadWordList(string fileName);
    void startGame();
    void printMessage(string message, bool printTop = true, bool printBottom = true);
    void drawHangman(int guessCount = 0);
    void resetAvailableLetters();
    void printAsciiMessage(string message);
    void printAvailableLetters(string taken);
    bool checkWin(string wordToGuess, string guessesSoFar);
    bool processResults(string wordToGuess, int guessAttempts, bool hasWon);
    void setDifficultyLevel(unsigned diffLevel);
    unsigned getDifficultyLevel();
    void setMaxAllowedAttempts(unsigned allowedAttempts);
    unsigned getMaxAllowedAttempts();
    unsigned attemptsMadeSoFar(string wordToGuess, string guessesSoFar);

private:
    Player player;
    vector<string> wordVector;
    unsigned difficultyLevel;
    unsigned maxAllowedAttempts;
    char alphabetArray[ALPHABET_SIZE + 1]; // +1 for null terminator
};

// ============================
// ASCII Definitions
// ============================
constexpr char G[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    " ##### ",
    "#     #",
    "#      ",
    "#  ####",
    "#     #",
    "#     #",
    " ##### "
};

constexpr char A[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    " ##### ",
    "#     #",
    "#     #",
    "#######",
    "#     #",
    "#     #",
    "#     #"
};

constexpr char M[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    "#     #",
    "##   ##",
    "# # # #",
    "#  #  #",
    "#     #",
    "#     #",
    "#     #"
};

constexpr char E[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    "#######",
    "#      ",
    "#      ",
    "#####  ",
    "#      ",
    "#      ",
    "#######"
};

constexpr char O[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    " ##### ",
    "#     #",
    "#     #",
    "#     #",
    "#     #",
    "#     #",
    " ##### "
};

constexpr char V[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    "#     #",
    "#     #",
    "#     #",
    " #   # ",
    "  # #  ",
    "   #   ",
    "       "
};

constexpr char R[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    "###### ",
    "#     #",
    "#     #",
    "###### ",
    "#    # ",
    "#     #",
    "#     #"
};

constexpr char Y[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    "#     #",
    "#     #",
    "#     #",
    " ##### ",
    "      #",
    "#     #",
    " ##### "
};

constexpr char U[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    "#     #",
    "#     #",
    "#     #",
    "#     #",
    "#     #",
    "#     #",
    " ##### "
};

constexpr char W[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    "#     #",
    "#     #",
    "#     #",
    "#  #  #",
    "#  #  #",
    "#  #  #",
    " ## ## "
};

constexpr char N[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    "#     #",
    "##    #",
    "# #   #",
    "#  #  #",
    "#   # #",
    "#    ##",
    "#     #"
};

constexpr char EXCLAMATION[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    "  #",
    "  #",
    "  #",
    "   ",
    "  #",
    "  #",
    "   "
};

constexpr char SPACE[Hangman::ASCII_ROWS][Hangman::ASCII_COLS] = {
    " ",
    " ",
    " ",
    " ",
    " ",
    " ",
    " "
};

// ============================
// Hangman Implementation
// ============================
Hangman::Hangman(string filename, string username) : player(username) {
    loadWordList(filename);
    difficultyLevel = selectGameLevel();
    player.setDifficultyLevel(difficultyLevel);
}

void Hangman::loadWordList(string filename) {
    string word;
    ifstream infile(filename);
    if (infile.is_open()) {
        while (getline(infile, word)) {
            if (!word.empty())
                wordVector.push_back(word);
        }
        infile.close();
    } else {
        cout << "Unable to open file, " << filename << endl;
        cout << "Hangman game will now terminate." << endl;
        exit(-1);
    }
}

int Hangman::selectGameLevel() {
    int level;
    do {
        system("cls"); // Use "clear" for Linux/Mac
        cout << "Choose A Difficulty Level:" << endl;
        cout << "1: Easy" << endl;
        cout << "2: Medium" << endl;
        cout << "3: Hard" << endl;
        cin >> level;
    } while (level < 1 || level > 3);
    return level;
}

int Hangman::generateRandomNumber() {
    static bool srand_called = false;
    if (!srand_called) {
        srand(time(0));
        srand_called = true;
    }

    int random_number;
    switch (player.getDifficultyLevel()) {
    case 1:
        random_number = rand() % 64;
        break;
    case 2:
        random_number = 64 + rand() % 351;
        break;
    case 3:
        random_number = 352 + rand() % 485;
        break;
    default:
        random_number = 0;
    }
    return random_number % wordVector.size();
}

string Hangman::selectRandomWord(int random_number) {
    return wordVector[random_number % wordVector.size()];
}

void Hangman::resetAvailableLetters() {
    for (char value = 'A'; value <= 'Z'; ++value) {
        alphabetArray[value - 'A'] = value;
    }
    alphabetArray[ALPHABET_SIZE] = '\0'; // null terminator
}

void Hangman::printMessage(string message, bool printTop, bool printBottom) {
    if (printTop) {
        cout << "+---------------------------------+" << endl;
        cout << "|";
    }
    int range = (33 - message.length()) / 2;
    for (int i = 0; i < range; ++i) cout << " ";
    cout << message;
    for (int i = 0; i < range; ++i) cout << " ";
    cout << "|" << endl;
    if (printBottom) {
        cout << "+---------------------------------+" << endl;
    }
}

void Hangman::drawHangman(int guessCount) {
    if (guessCount >= 1) printMessage("|", false, false); else printMessage("", false, false);
    if (guessCount >= 2) printMessage("|", false, false); else printMessage("", false, false);
    if (guessCount >= 3) printMessage("O", false, false); else printMessage("", false, false);
    if (guessCount == 4) printMessage("/  ", false, false);
    if (guessCount == 5) printMessage("/| ", false, false);
    if (guessCount >= 6) printMessage("/|\\", false, false); else printMessage("", false, false);
    if (guessCount >= 7) printMessage("|", false, false); else printMessage("", false, false);
    if (guessCount == 8) printMessage("/", false, false);
    if (guessCount >= 9) printMessage("/ \\", false, false); else printMessage("", false, false);
}

void Hangman::setDifficultyLevel(unsigned diffLevel) {
    difficultyLevel = diffLevel;
    switch (difficultyLevel) {
    case 1: setMaxAllowedAttempts(10); break;
    case 2: setMaxAllowedAttempts(13); break;
    case 3: setMaxAllowedAttempts(10); break;
    default: setMaxAllowedAttempts(10);
    }
}

unsigned Hangman::getDifficultyLevel() {
    return difficultyLevel;
}

void Hangman::setMaxAllowedAttempts(unsigned allowedAttempts) {
    maxAllowedAttempts = allowedAttempts;
}

unsigned Hangman::getMaxAllowedAttempts() {
    return maxAllowedAttempts;
}

unsigned Hangman::attemptsMadeSoFar(string wordToGuess, string guessesSoFar) {
    unsigned attempts = 0;
    for (char letter : guessesSoFar) {
        if (wordToGuess.find(letter) == string::npos) {
            attempts++;
        }
    }
    return attempts;
}

void Hangman::printAvailableLetters(string guessesSoFar) {
    string availableLetters;
    for (char letter = 'A'; letter <= 'Z'; ++letter) {
        if (guessesSoFar.find(letter) == string::npos)
            availableLetters += letter;
        else
            availableLetters += ' ';
    }
    printMessage(availableLetters, true, true);
}

bool Hangman::checkWin(string wordToGuess, string guessesSoFar) {
    transform(wordToGuess.begin(), wordToGuess.end(), wordToGuess.begin(), ::toupper);
    string mixedLetters;
    for (char letter : wordToGuess) {
        if (guessesSoFar.find(letter) == string::npos) {
            mixedLetters += "_ ";
        } else {
            mixedLetters += letter;
            mixedLetters += " ";
        }
    }
    printMessage(mixedLetters);

    for (char letter : wordToGuess) {
        if (guessesSoFar.find(letter) == string::npos) {
            return false;
        }
    }
    return true;
}

bool Hangman::processResults(string wordToGuess, int guessAttempts, bool hasWon) {
    player.setGuesses(guessAttempts);
    cout << player.generateStatistics() << endl;

    if (hasWon) {
        printMessage("YOU WON!");
    } else {
        printMessage("GAME OVER!");
    }

    char playAgain;
    cout << "Do you want to play again? (y/n): ";
    cin >> playAgain;
    playAgain = tolower(playAgain);

    if (playAgain == 'y') {
        unsigned int newDifficulty = selectGameLevel();
        player.setDifficultyLevel(newDifficulty);
        return true;
    }
    return false;
}

void Hangman::startGame() {
    string wordToGuess;
    string guessesSoFar;
    int guessAttempts = 0;
    bool hasWon = false;
    bool playAgain = true;

    srand(time(0));

    do {
        wordToGuess = selectRandomWord(generateRandomNumber());
        resetAvailableLetters();
        guessesSoFar.clear();
        guessAttempts = 0;
        hasWon = false;

        do {
            system("cls"); // Windows only, use "clear" for Linux/Mac
            printMessage("HANGMAN", true, true);
            drawHangman(guessAttempts);

            cout << "Word to guess: ";
            for (char letter : wordToGuess) {
                if (guessesSoFar.find(toupper(letter)) != string::npos) {
                    cout << letter << " ";
                } else {
                    cout << "_ ";
                }
            }
            cout << endl;

            printAvailableLetters(guessesSoFar);

            char guess;
            cout << "Enter your guess: ";
            cin >> guess;
            guess = toupper(guess);

            if (guessesSoFar.find(guess) != string::npos) {
                cout << "You already guessed '" << guess << "'." << endl;
            } else {
                guessesSoFar += guess;
                guessAttempts++;
            }

            hasWon = checkWin(wordToGuess, guessesSoFar);
        } while (!hasWon && guessAttempts < getMaxAllowedAttempts());

        system("cls");
        printMessage(hasWon ? "YOU WON!" : "GAME OVER!", true, true);
        drawHangman(guessAttempts);
        cout << (hasWon ? "Congratulations! The word was \"" : "The word was \"")
             << wordToGuess << "\"" << endl;

        playAgain = processResults(wordToGuess, guessAttempts, hasWon);
    } while (playAgain);

    system("pause");
}

// ============================
// Main
// ============================
int main() {
    Hangman hangman("wordlist.txt", "Player1");
    hangman.startGame();
    return 0;
}
