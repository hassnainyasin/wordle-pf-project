#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX_WORDS = 15000;
const int STAT_SIZE = 10;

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
    cout << "Mode? (R = random, T = test mode): ";
    cin >> choice;

    if (!cin)
    {
        return "";
    }

    choice = toUpperWord(choice);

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
bool allLetters(string s) {
    int n = s.length();
    for (int i = 0; i < n; i++) {
        bool isSmall= (s[i] >= 'a' && s[i] <= 'z');
        bool isCapital=(s[i] >= 'A' && s[i] <= 'Z');
        if (!isSmall && !isCapital) {
            return false;
        }
    }
    return true;
}

string getGuess(string words[],int n)
{
    string guess;
    bool ok = false;
    while (!ok) {
        cout<<"enter a guess: ";
        cin>>guess;
        guess =toUpperWord(guess);
        if (guess.length()!=5) {
            cout<<"your guess is must five letters word:";
        }
        else if (!allLetters(guess)) {
            cout<<"your guess is must contain letters";

        }
        else if (!isValidWord(words,n, guess)){
            cout<<"your guess is not in the word list"<<endl;
        }
        else {
            ok = true;
        }
    }
    return guess;
}

string getFeedback(string answer,string guess) {
    string feedback="-----";
    bool used[5];
    for (int i = 0; i < 5; i++) {
        used[i] = false;
    }
    for (int i = 0; i < 5; i++) {
        if (answer[i] == guess[i]) {
            feedback[i]= 'G';
            used[i] = true;
        }
    }
    int counts[26];
    for (int i = 0; i < 26; i++) {
        counts[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        if (!used[i]) {
            counts[answer[i]-'A']++;
        }
    }
    for (int i = 0; i < 5; i++) {
        if (feedback[i]!='G') {
            int slot = guess[i]-'A';
            if (counts[slot]>0) {
                feedback[i]='Y';
                counts[slot]--;
            }
        }
    }
return feedback;
}
int playGame(string words[], int count, bool hardMode)
{
    string answer = chooseAnswer(words, count);

    string guesses[6];
    string feedbacks[6];

    int turn = 0;
    bool won = false;

    while (turn < 6 && !won)
    {
        string guess = getGuess(words, count);

        guesses[turn] = guess;
        feedbacks[turn] = getFeedback(answer, guess);
        turn++;

        cout << endl;
        for (int i = 0; i < turn; i++)
        {
            cout << guesses[i] << "  " << feedbacks[i] << endl;
        }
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
void loadStats(int stats[])
{
    for (int i = 0; i < STAT_SIZE; i++)
    {
        stats[i] = 0;
    }

    ifstream file("stats.txt");

    if (!file)
    {
        return;
    }

    int temp[STAT_SIZE];

    for (int i = 0; i < STAT_SIZE; i++)
    {
        if (!(file >> temp[i]) || temp[i] < 0)
        {
            cout << "Warning: stats.txt is damaged. Starting fresh." << endl;
            return;
        }
    }

    for (int i = 0; i < STAT_SIZE; i++)
    {
        stats[i] = temp[i];
    }
}

void saveStats(int stats[])
{
    ofstream file("stats.txt");

    for (int i = 0; i < STAT_SIZE; i++)
    {
        file << stats[i] << endl;
    }
}

void recordResult(int stats[], int result)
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
    cout << endl;
    cout << "===== STATISTICS =====" << endl;

    if (stats[0] == 0)
    {
        cout << "No games played yet." << endl;
        return;
    }

    cout << "Games played:   " << stats[0] << endl;
    cout << "Win rate:       " << stats[1] * 100 / stats[0] << "%" << endl;
    cout << "Current streak: " << stats[2] << endl;
    cout << "Best streak:    " << stats[3] << endl;
    cout << "Wins by number of guesses:" << endl;

    for (int g = 1; g <= 6; g++)
    {
        cout << g << ": " << stats[3 + g] << endl;
    }
}
int main()
{
    srand(time(0));

    string words[MAX_WORDS];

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

    playGame(words, count, false);

    return 0;
}