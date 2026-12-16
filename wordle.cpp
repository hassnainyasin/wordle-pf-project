#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX_WORDS = 15000;
const int STATS_SIZE = 10;

void showHint(string words[], int n, string guesses[], string feedbacks[], int turns);
string checkHardMode(string guess, string guesses[], string feedbacks[], int turns);

int loadWords(string fileName, string words[])
{
    ifstream file(fileName);

    if (!file)
    {
        cout << "Error: could not open " << fileName << endl;
        return -1;
    }

    string line;
    int lineNumber = 0;
    int count = 0;
    while (getline(file, line))
    {
        lineNumber++;

        if (line.length() > 0 && line[line.length() - 1] == '\r')
        {
            line = line.substr(0, line.length() - 1);
        }

        int n = line.length();
        bool valid = (n == 5);

        for (int i = 0; i < n; i++)
        {
            bool isSmall = (line[i] >= 'a' && line[i] <= 'z');
            bool isCapital = (line[i] >= 'A' && line[i] <= 'Z');

            if (isSmall)
            {
                line[i] = line[i] - 32;
            }
            else if (!isCapital)
            {
                valid = false;
            }
        }

        if (valid)
        {
            if (count < MAX_WORDS)
            {
                words[count] = line;
                count++;
            }
        }
        else
        {
            cout << "Warning: line " << lineNumber << " skipped (\"" << line << "\" is not a 5-letter word)" << endl;
        }
    }

    file.close();
    return count;
}

void sortWords(string words[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int minIndex = i;

        for (int j = i + 1; j < n; j++)
        {
            if (words[j] < words[minIndex])
            {
                minIndex = j;
            }
        }

        string temp = words[i];
        words[i] = words[minIndex];
        words[minIndex] = temp;
    }
}

bool isValidWord(string words[], int n, string target)
{
    int first = 0;
    int last = n - 1;

    while (first <= last)
    {
        int middle = (first + last) / 2;

        if (words[middle] == target)
        {
            return true;
        }
        else if (words[middle] < target)
        {
            first = middle + 1;
        }
        else
        {
            last = middle - 1;
        }
    }

    return false;
}

string toUpperWord(string s)
{
    int n = s.length();

    for (int i = 0; i < n; i++)
    {
        if (s[i] >= 'a' && s[i] <= 'z')
        {
            s[i] = s[i] - 32;
        }
    }

    return s;
}

string pickRandomWord(string words[], int n)
{
    int position = rand() % n;
    return words[position];
}

string chooseAnswer(string words[], int n)
{
    string choice;

    while (choice != "R" && choice != "T" && choice != "TEST")
    {
        cout << "Mode? (R = random, T = test mode): ";
        cin >> choice;

        if (!cin)
        {
            return "";
        }
        cin.ignore(1000, '\n');

        choice = toUpperWord(choice);

        if (choice != "R" && choice != "T" && choice != "TEST")
        {
            cout << "Please type R or T." << endl;
        }
    }

    if (choice == "T" || choice == "TEST")
    {
        string testWord;
        bool ok = false;

        while (!ok)
        {
            cout << "Enter the answer word: ";
            cin >> testWord;

            if (!cin)
            {
                return "";
            }
            cin.ignore(1000, '\n');

            testWord = toUpperWord(testWord);

            if (testWord.length() == 5 && isValidWord(words, n, testWord))
            {
                ok = true;
            }
            else
            {
                cout << "Not in the word list. Try again." << endl;
            }
        }

        return testWord;
    }

    return pickRandomWord(words, n);
}

bool allLetters(string s)
{
    int n = s.length();
    for (int i = 0; i < n; i++)
    {
        bool isSmall = (s[i] >= 'a' && s[i] <= 'z');
        bool isCapital = (s[i] >= 'A' && s[i] <= 'Z');
        if (!isSmall && !isCapital)
        {
            return false;
        }
    }
    return true;
}

string getGuess(string words[], int n, string guesses[], string feedbacks[], int turns, bool hardMode)
{
    string guess;
    bool ok = false;

    while (!ok)
    {
        cout << "Enter a guess (or type HINT): ";
        cin >> guess;

        if (!cin)
        {
            return "";
        }
        cin.ignore(1000, '\n');

        guess = toUpperWord(guess);

        if (guess == "HINT")
        {
            showHint(words, n, guesses, feedbacks, turns);
        }
        else if (guess.length() != 5)
        {
            cout << "Your guess must be a 5-letter word." << endl;
        }
        else if (!allLetters(guess))
        {
            cout << "Your guess must contain only letters." << endl;
        }
        else if (!isValidWord(words, n, guess))
        {
            cout << "Your guess is not in the word list." << endl;
        }
        else
        {
            string problem = "";

            if (hardMode)
            {
                problem = checkHardMode(guess, guesses, feedbacks, turns);
            }

            if (problem != "")
            {
                cout << problem << endl;
            }
            else
            {
                ok = true;
            }
        }
    }
    return guess;
}

string getFeedback(string answer, string guess)
{
    string feedback = "-----";
    bool used[5];
    for (int i = 0; i < 5; i++)
    {
        used[i] = false;
    }
    for (int i = 0; i < 5; i++)
    {
        if (answer[i] == guess[i])
        {
            feedback[i] = 'G';
            used[i] = true;
        }
    }
    int counts[26];
    for (int i = 0; i < 26; i++)
    {
        counts[i] = 0;
    }
    for (int i = 0; i < 5; i++)
    {
        if (!used[i])
        {
            counts[answer[i] - 'A']++;
        }
    }
    for (int i = 0; i < 5; i++)
    {
        if (feedback[i] != 'G')
        {
            int slot = guess[i] - 'A';
            if (counts[slot] > 0)
            {
                feedback[i] = 'Y';
                counts[slot]--;
            }
        }
    }
    return feedback;
}

void updateKeyboard(char keyboard[], string guess, string feedback)
{
    for (int i = 0; i < 5; i++)
    {
        int slot = guess[i] - 'A';

        if (feedback[i] == 'G')
        {
            keyboard[slot] = 'G';
        }
        else if (feedback[i] == 'Y' && keyboard[slot] != 'G')
        {
            keyboard[slot] = 'Y';
        }
        else if (feedback[i] == '-' && keyboard[slot] == ' ')
        {
            keyboard[slot] = '-';
        }
    }
}

void showKeyboard(char keyboard[])
{
    string rows[3] = {"QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"};

    for (int r = 0; r < 3; r++)
    {
        for (int i = 0; i < (int)rows[r].length(); i++)
        {
            char letter = rows[r][i];
            char state = keyboard[letter - 'A'];

            if (state == ' ')
            {
                cout << letter << "  ";
            }
            else
            {
                cout << letter << state << " ";
            }
        }
        cout << endl;
    }
}

int playGame(string words[], int count, bool hardMode)
{
    string answer = chooseAnswer(words, count);

    if (answer == "")
    {
        return -1;
    }

    string guesses[6];
    string feedbacks[6];

    char keyboard[26];
    for (int i = 0; i < 26; i++)
    {
        keyboard[i] = ' ';
    }

    int turn = 0;
    bool won = false;

    while (turn < 6 && !won)
    {
        string guess = getGuess(words, count, guesses, feedbacks, turn, hardMode);

        if (guess == "")
        {
            return -1;
        }

        guesses[turn] = guess;
        feedbacks[turn] = getFeedback(answer, guess);
        updateKeyboard(keyboard, guess, feedbacks[turn]);
        turn++;

        cout << endl;
        for (int i = 0; i < turn; i++)
        {
            cout << guesses[i] << "  " << feedbacks[i] << endl;
        }
        cout << endl;
        showKeyboard(keyboard);
        cout << endl;

        if (guess == answer)
        {
            won = true;
        }
    }

    if (won)
    {
        if (turn == 1)
        {
            cout << "You win! You guessed it in 1 guess." << endl;
        }
        else
        {
            cout << "You win! You guessed it in " << turn << " guesses." << endl;
        }
        return turn;
    }

    cout << "Game over. The answer was " << answer << "." << endl;
    return 0;
}

void resetStats(int stats[])
{
    for (int i = 0; i < STATS_SIZE; i++)
    {
        stats[i] = 0;
    }
}

void loadStats(string fileName, int stats[])
{
    ifstream file(fileName);

    if (!file)
    {
        resetStats(stats);
        return;
    }

    bool ok = true;

    for (int i = 0; i < STATS_SIZE; i++)
    {
        if (!(file >> stats[i]) || stats[i] < 0)
        {
            ok = false;
        }
    }

    if (ok)
    {
        int distTotal = 0;
        for (int i = 4; i < STATS_SIZE; i++)
        {
            distTotal = distTotal + stats[i];
        }

        if (stats[1] > stats[0] || distTotal != stats[1] || stats[2] > stats[3])
        {
            ok = false;
        }
    }

    if (!ok)
    {
        cout << "Warning: " << fileName << " is empty or damaged. Starting statistics from zero." << endl;
        resetStats(stats);
    }

    file.close();
}

void saveStats(string fileName, int stats[])
{
    ofstream file(fileName);

    if (!file)
    {
        cout << "Warning: could not save " << fileName << endl;
        return;
    }

    for (int i = 0; i < STATS_SIZE; i++)
    {
        file << stats[i] << " ";
    }
    file << endl;

    int percent = 0;

    if (stats[0] > 0)
    {
        percent = (stats[1] * 100 + stats[0] / 2) / stats[0];
    }

    file << percent << endl;

    file.close();
}

void updateStats(int stats[], int result)
{
    stats[0]++;

    if (result > 0)
    {
        stats[1]++;
        stats[2]++;

        if (stats[2] > stats[3])
        {
            stats[3] = stats[2];
        }

        stats[3 + result]++;
    }
    else
    {
        stats[2] = 0;
    }
}

void showStats(int stats[])
{
    int percent = 0;

    if (stats[0] > 0)
    {
        percent = (stats[1] * 100 + stats[0] / 2) / stats[0];
    }

    cout << endl;
    cout << "===== STATISTICS =====" << endl;
    cout << "Games played   : " << stats[0] << endl;
    cout << "Win percentage : " << percent << "%" << endl;
    cout << "Current streak : " << stats[2] << endl;
    cout << "Best streak    : " << stats[3] << endl;
    cout << "Guess distribution (wins):" << endl;

    for (int i = 1; i <= 6; i++)
    {
        cout << i << " | ";

        for (int j = 0; j < stats[3 + i]; j++)
        {
            cout << "*";
        }

        cout << " (" << stats[3 + i] << ")" << endl;
    }
}

void recordGame(int stats[], int result)
{
    updateStats(stats, result);
    saveStats("stats.txt", stats);
    showStats(stats);
}

int countLetter(string word, char letter)
{
    int total = 0;
    for (int i = 0; i < 5; i++)
    {
        if (word[i] == letter)
        {
            total++;
        }
    }
    return total;
}

string checkHardMode(string guess, string guesses[], string feedbacks[], int turns)
{
    for (int t = 0; t < turns; t++)
    {
        for (int i = 0; i < 5; i++)
        {
            char letter = guesses[t][i];

            if (feedbacks[t][i] == 'G' && guess[i] != letter)
            {
                return string("Hard mode: position ") + to_string(i + 1) + " must be " + letter + ".";
            }

            if (feedbacks[t][i] != '-')
            {
                // how many copies of this letter were shown as G or Y
                int needed = 0;
                for (int j = 0; j < 5; j++)
                {
                    if (guesses[t][j] == letter && feedbacks[t][j] != '-')
                    {
                        needed++;
                    }
                }

                if (countLetter(guess, letter) < needed)
                {
                    return string("Hard mode: your guess must contain ") + to_string(needed) + " x " + letter + ".";
                }
            }
        }
    }
    return "";
}

bool matchesHistory(string word, string guesses[], string feedbacks[], int turns)
{
    for (int t = 0; t < turns; t++)
    {
        if (getFeedback(word, guesses[t]) != feedbacks[t])
        {
            return false;
        }
    }
    return true;
}

// turns a feedback like "GY--G" into a number from 0 to 242
int patternNumber(string feedback)
{
    int number = 0;
    for (int i = 0; i < 5; i++)
    {
        number = number * 3;
        if (feedback[i] == 'G')
        {
            number = number + 2;
        }
        else if (feedback[i] == 'Y')
        {
            number = number + 1;
        }
    }
    return number;
}

void showHint(string words[], int n, string guesses[], string feedbacks[], int turns)
{
    static int possible[MAX_WORDS];
    int candidates = 0;

    for (int w = 0; w < n; w++)
    {
        if (matchesHistory(words[w], guesses, feedbacks, turns))
        {
            possible[candidates] = w;
            candidates++;
        }
    }

    if (candidates == 0)
    {
        cout << "No word matches your guesses so far." << endl;
        return;
    }

    cout << "Possible answers (" << candidates << "):" << endl;
    for (int c = 0; c < candidates; c++)
    {
        cout << words[possible[c]] << " ";
        if ((c + 1) % 10 == 0)
        {
            cout << endl;
        }
    }
    cout << endl;

    cout << "Finding the best guess, please wait..." << endl;

    string best = "";
    int bestWorst = candidates + 1;
    bool bestIsPossible = false;

    for (int g = 0; g < n; g++)
    {
        int groups[243] = {0};
        int worst = 0;

        for (int c = 0; c < candidates && worst <= bestWorst; c++)
        {
            int p = patternNumber(getFeedback(words[possible[c]], words[g]));
            groups[p]++;

            if (groups[p] > worst)
            {
                worst = groups[p];
            }
        }

        bool isPossible = matchesHistory(words[g], guesses, feedbacks, turns);

        if (worst < bestWorst || (worst == bestWorst && isPossible && !bestIsPossible))
        {
            bestWorst = worst;
            best = words[g];
            bestIsPossible = isPossible;
        }
    }

    cout << "Suggested guess: " << best << " (at most " << bestWorst << " answers left after it)" << endl;
}

int main()
{
    srand(time(0));

    static string words[MAX_WORDS];
    int count = loadWords("words.txt", words);

    if (count == -1)
    {
        return 1;
    }
    if (count == 0)
    {
        cout << "Error: no valid words were loaded." << endl;
        return 1;
    }

    sortWords(words, count);

    int stats[STATS_SIZE];
    loadStats("stats.txt", stats);

    bool running = true;

    while (running)
    {
        cout << endl;
        cout << "===== WORDLE MENU =====" << endl;
        cout << "1. play" << endl;
        cout << "2. hard mode" << endl;
        cout << "3. statistics" << endl;
        cout << "4. quit" << endl;
        cout << "Choose (type the word or the number): ";

        string choice;
        cin >> choice;

        if (!cin)
        {
            running = false;
        }
        else
        {
            cin.ignore(1000, '\n');
            choice = toUpperWord(choice);

            if (choice == "PLAY" || choice == "1" || choice == "HARD" || choice == "2")
            {
                bool hard = (choice == "HARD" || choice == "2");
                int result = playGame(words, count, hard);

                if (result == -1)
                {
                    running = false;
                }
                else
                {
                    recordGame(stats, result);
                }
            }
            else if (choice == "STATISTICS" || choice == "STATS" || choice == "3")
            {
                showStats(stats);
            }
            else if (choice == "QUIT" || choice == "4")
            {
                running = false;
            }
            else
            {
                cout << "Invalid choice. Please try again." << endl;
            }
        }
    }

    cout << "Goodbye!" << endl;
    return 0;
}